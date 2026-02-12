#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include<iostream>
#define PORT 8080
using namespace std;
int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};
    char command[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    //serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_addr.s_addr = inet_addr("10.102.96.63");


    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    cout<<"Connected to server.\n";
   

    while (1) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(sock, &readfds);

        int max_sd = sock > STDIN_FILENO ? sock : STDIN_FILENO;
        int activity = select(max_sd + 1, &readfds, NULL, NULL,NULL);
        if (activity < 0) {
            perror("select");
            break;
        }
        if(FD_ISSET(STDIN_FILENO, &readfds)) 
        { 
            cin.getline(command,1024);
             if (strcmp(command, "EXIT") == 0)
                break;
            send(sock, command, strlen(command), 0);
        }
        if(FD_ISSET(sock, &readfds)) 
        { 
            memset(buffer, 0, sizeof(buffer));
            int bytes = read(sock, buffer, sizeof(buffer) - 1);
            if (bytes <= 0) {
                printf("Server disconnected.\n");
                break;
            }
            buffer[bytes] = '\0';
            printf("Server replied: %s\n", buffer);
        }
    }
    close(sock);
    return 0;
}