#include <iostream>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cerrno>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include "commandhandling.h"
#include <unordered_map>
#include <algorithm>
#include <chrono>

#define PORT 8080
#define MAX_CLIENTS 30
#define BUFFER_SIZE 1024

using namespace std;

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int server_socket, new_socket, activity, valread;
    int addrlen, sd;
    int client_socket[MAX_CLIENTS] = {0};
    int max_sd;
    bool logged_in[MAX_CLIENTS]={false};

    addrlen=sizeof(sockaddr_in);

    unordered_map<int,int> socketToUserID; //pentru alerte
    unordered_map<int,int> userToFamilyID; //alerte

    struct sockaddr_in address;
    char buffer[BUFFER_SIZE];
    fd_set master_set;
    fd_set read_set, write_set;
    DatabaseManager dbManager;

    AlertManager alertManager(&dbManager);
    ZoneManager zoneManager(&dbManager,&alertManager);
    LocationManager locationManager(&dbManager, &zoneManager);
    UserManager userManager(&dbManager);
    CommandHandling handler(&locationManager, &zoneManager, &userManager, &alertManager, &dbManager);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_exit("socket failed");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_exit("bind failed");
    }

    if (listen(server_socket, 3) < 0) {
        error_exit("listen");
    }

    std::cout << "Listening on port: " << PORT << "\n";

    
    time_t lastRTime=time(nullptr);

    FD_ZERO(&master_set);
    FD_SET(server_socket, &master_set);
    max_sd=server_socket;
    while (true) 
    {
        read_set = master_set;
        struct timeval timer;
        timer.tv_sec=1;
        timer.tv_usec=0;

        activity = select(max_sd + 1, &read_set, NULL, NULL, &timer);

        if (activity < 0) {
            perror("Select error");
            continue;
        }

        time_t now=time(nullptr);
        if(now-lastRTime>=60)
        {
            for(int i=0;i<MAX_CLIENTS;i++)
            {
                int sd=client_socket[i];
                if(sd>0 && logged_in[i])
                {
                    string msg="INTRODUCETI NOILE COORDONATE ALE LOCATIEI DVS\n";
                    send(sd, msg.c_str(), msg.size(), 0);
                }
            }
            lastRTime=now;
        }
        if (FD_ISSET(server_socket, &read_set)) {
            if ((new_socket = accept(server_socket, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
                error_exit("accept");
            }
            
            std::cout << "New connection. SD: " << new_socket << ", IP: " << inet_ntoa(address.sin_addr) << "\n";

            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_socket[i] == 0) {
                    client_socket[i] = new_socket;
                    logged_in[i]=false;
                    break;
                }
            }

            FD_SET(new_socket, &master_set);
            if(new_socket>max_sd) max_sd=new_socket;
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            sd = client_socket[i];

            if (sd > 0 && FD_ISSET(sd, &read_set)) {
                
                memset(buffer, 0, BUFFER_SIZE);
                valread = read(sd, buffer, BUFFER_SIZE - 1);

                if (valread == 0) {
                    std::cout << "Host disconnected. IP: " << inet_ntoa(address.sin_addr) << "\n";
                    
                    close(sd);
                    FD_CLR(sd, &master_set);
                    client_socket[i] = 0;
                    logged_in[i]=false;
                    socketToUserID.erase(sd);


                }
                 else {
                    buffer[valread]='\0';
                    buffer[strcspn(buffer,"\n")]='\0';
                    string msg(buffer);
                    msg.erase(std::remove(msg.begin(), msg.end(), '\n'), msg.end());
                    msg.erase(std::remove(msg.begin(), msg.end(), '\r'), msg.end());
                    std::cout << "Received from SD " << sd << ": " << buffer<< "\n";
                    int userID=socketToUserID.count(sd)>0 ? socketToUserID[sd] : -1;
                    CommandResult raspuns=handler.parseCommand(buffer ,userID);
                    //raspuns+= "\n";
                    //send(sd, raspuns.response.c_str(), raspuns.response.size(), 0);
                    if(strncmp(raspuns.response.c_str(),"LOGIN_OK",8)==0)
                    { 
                        logged_in[i]=true;
                        int userID=handler.getCurrentUserID();
                        socketToUserID[sd]=userID;
                        int familyID=userManager.getUserFamilyID(userID);
                        userToFamilyID[userID]=familyID;
                    }
                    if(strncmp(raspuns.response.c_str(),"LOGOUT_OK",9)==0)
                        {
                            logged_in[i]=false;
                            socketToUserID.erase(sd);
                            userToFamilyID.erase(handler.getCurrentUserID());
                        }
                    send(sd, raspuns.response.c_str(), raspuns.response.size(), 0);
                    if(raspuns.isAlert)
                    {
                        int userID=socketToUserID[sd];
                        int familyID=userToFamilyID[userID];
                        vector<int> memberIDs;
                        if(userManager.getFamilyMembers(familyID,memberIDs))
                        {
                            for(int memberID : memberIDs)
                            {
                                for(const auto& pair : socketToUserID)
                                {
                                    if(pair.second==memberID && pair.first!=sd)
                                    {
                                        string username=userManager.getUsername(userID);
                                        string alertMsg="ALERTA DE LA USER " + username + "\n";
                                        send(pair.first, alertMsg.c_str(), alertMsg.size(), 0);
                                    }
                                }
                            }
                        }
                    }
                    if(raspuns.response.find("LOCATIE ACTUALIZATA")!=string::npos)
                    {
                    
                        int userID=socketToUserID[sd];
                        int familyID=userToFamilyID[userID];

                        auto events=locationManager.checkLocationEvents(userID);
                        
                        for (const auto& ev : events)
                        {
                            string username=userManager.getUsername(userID);
                            string msg;
                            if(ev.type.find("enter")!=string::npos)
                            {
                                msg="NOTIFICARE: UTILIZATORUL " + username + " ESTE IN LOCATIA DE COORDONATE " + to_string(ev.lat)  +" "+ to_string(ev.lon) + " "+ "DIN ZONA SIGURA "+ to_string(ev.zoneID)+"\n";
                            }
                            else if(ev.type.find("exit")!=string::npos)
                            {
                                msg="NOTIFICARE: UTILIZATORUL " + username + " A PARASIT LOCATIA DE COORDONATE " + to_string(ev.lat)  +" "+ to_string(ev.lon) +" DIN ZONA SIGURA "+to_string(ev.zoneID)+ "\n";
                            }
                            else if(ev.type.find("NOTIFICARE")!=string::npos)
                            {
                                msg=ev.type + "\n";
                            }
                            else
                            {
                                continue;
                            }
                            int familyID=dbManager.getUserFamilyID(userID);
                            for(auto &pair : socketToUserID)
                            {
                                int otherSocket=pair.first;
                                int otherUserID=pair.second;
                                if(otherUserID== userID)
                                    continue;
                                if(dbManager.getUserFamilyID(otherUserID)!=familyID)
                                    continue;
                                send(otherSocket, msg.c_str(), msg.size(), 0);
                            }
            
                        }
                        lastRTime=time(nullptr);
                    }
                    if(raspuns.response.find("ZONA ADAUGATA")!=string::npos)
                    {
                        int userID=socketToUserID[sd];
                        int familyID=userToFamilyID[userID];
                        vector<int> memberIDs;
                        if(userManager.getFamilyMembers(familyID,memberIDs))
                        {
                            for(int memberID : memberIDs)
                            {
                                for(const auto& pair : socketToUserID)
                                {
                                    if(pair.second==memberID && pair.first!=sd)
                                    {
                                        string username=userManager.getUsername(userID);
                                        string alertMsg="NOTIFICARE: UTILIZATORUL " + username + " A ADAUGAT O NOUA ZONA SIGURA IN FAMILIA DVS\n";
                                        send(pair.first, alertMsg.c_str(), alertMsg.size(), 0);
                                    }
                                }
                            }
                        }
                    }
                } 
            }
        }
    }  
    close(server_socket);
    return 0;
    
}