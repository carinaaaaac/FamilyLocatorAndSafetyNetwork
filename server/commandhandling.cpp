#include "commandhandling.h"
#include<cstring>
using namespace std;
CommandResult CommandHandling::parseCommand(const string& command,int userID)
{
    char comanda[256];
    strncpy(comanda,command.c_str(),255);
    comanda[255]='\0';
    comanda[strcspn(comanda,"\n")]='\0';
    CommandResult result;
    result.isAlert=false;
    //string raspuns;

    //LOGIN
    if(strncmp(comanda,"LOGIN",5)==0)
    {
        char username[100];
        if(sscanf(comanda+6,"%s",username)!=1)
        {
           result.response="EROARE: LOGIN INVALID \n";
           return result;
        }
        if(!userManager->login(username))
        {
            result.response="EROARE: UTILIZATOR INEXISTENT \n";
            return result;
        }
        currentUserID=userManager->getUserID(username);
        loggedIn=true;
        result.response="LOGIN_OK: " + string(username) + "\n";
        return result;
    }

    if(!loggedIn)
    {
        result.response="EROARE: NOT_LOGGED_IN\n";
        return result;
    }

    //UPDATE LOCATION
    else if(strncmp(comanda,"UPDATE_LOCATION",15)==0)
    {
        float lat,lon;
        if(sscanf(comanda+16,"%f %f",&lat,&lon)!=2)
        {
            result.response="EROARE LA UPDATE_LOCATION \n";
        }
        locationManager->updateLocation(userID,lat,lon);
        //auto events=locationManager->checkLocationEvents(currentUserID);
        result.response="LOCATIE ACTUALIZATA " + to_string(lat) + " " + to_string(lon) + "\n";
        /*for(const auto& ev : events)
        {
            result.response+="EVENT: " + ev.type  + "\n";
        }*/
        return result;
    }

    //ADD ZONE
    else if(strncmp(comanda,"ADD_ZONE",8)==0)
    {
        float lat,lon,raza;
        if(sscanf(comanda+9,"%f %f %f",&lat,&lon,&raza)!=3)
        {
            result.response="EROARE LA ADAUGAREA ZONEI \n";
        }
        zoneManager->addZone(currentUserID,lat,lon,raza);
        result.response="ZONA ADAUGATA CU SUCCES " + to_string(lat) + " " + to_string(lon) + " " + to_string(raza) + "\n";
        auto zones= dbManager->getZones(userManager->getUserFamilyID(currentUserID));
        fprintf(stderr, "Zones count after add: %d\n", (int)zones.size());
for(auto& z : zones) {
    fprintf(stderr, "Zone: %f %f %f\n", z.centerLat, z.centerLon, z.radius);
}
fflush(stderr); 
        return result;
    }
    else if (strncmp(comanda,"GET_ZONES",10)==0)
    {
        auto zones= dbManager->getZones(userManager->getUserFamilyID(currentUserID));
        result.response+="ZONE_BEGIN\n";
        for( auto& zone: zones){
            result.response+="ZONE "+ to_string(zone.centerLat)+" "+ to_string(zone.centerLon)+" "+ to_string(zone.radius)+"\n";
        }
        result.response+="ZONE_END\n";
        return result;
    }
    //ALERT
    else if(strncmp(comanda,"ALERT",5)==0)
    {
        alertManager->saveAlert(currentUserID,"SOS");
        result.response="ALERTA!!!\n";
        result.isAlert=true;
        return result;
    }
    
    //LOGOUT
    else if(strncmp(comanda,"LOGOUT",6)==0)
    {
        loggedIn=false;
        currentUserID=-1;
        result.response="LOGOUT_OK \n";
        return result;
    }
    else
    {
        result.response="EROARE: COMANDA INVALIDA\n";
        return result;
    }

}
