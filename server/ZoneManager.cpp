#include "ZoneManager.h"
#include <cmath>
#include <iostream>
float haversine_distance(float lat1, float lon1, float lat2, float lon2)
{
    float R = 6371000; // raza Pământului în metri
    float dLat = (lat2 - lat1) * M_PI / 180.0f;
    float dLon = (lon2 - lon1) * M_PI / 180.0f;
    float a = sin(dLat/2)*sin(dLat/2) +
              cos(lat1*M_PI/180.0f) * cos(lat2*M_PI/180.0f) *
              sin(dLon/2)*sin(dLon/2);
    float c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c; // în metri
}
void ZoneManager::addZone(int userID, float latitude, float longitude, float radius)
{
    int familyID = dbManager->getUserFamilyID(userID);
    
    dbManager->addZone(familyID,latitude,longitude,radius);

    auto zones=dbManager->getZones(familyID);
    const Zone& newZone=zones.back();
    int zoneID=newZone.zoneID;

    string username=dbManager->getUsername(userID);
    string msg="\nNOTIFICARE: UTILIZATORUL " + username + " A ADAUGAT O NOUA ZONA SIGURA CU ID-UL "+to_string(zoneID)+ "DE COORDONATE " + to_string(latitude)  +" "+ to_string(longitude) + " CU RAZA "+ to_string(radius)+"\n";
    vector<int> memberIDs;
    dbManager->getFamilyMembers(familyID,memberIDs);
    for(int memberID : memberIDs)
    {
        if(memberID != userID)
        {
            dbManager->addAlert(memberID, msg);
        }
    }
    alertManager->saveAlert(userID, msg);
    cout<<"[DEBUG]Notificare zona trimisa familiei "<<msg<<endl;
}

vector<ZoneEV> ZoneManager::checkZonesEV(int userID)
{
    vector<ZoneEV> zoneEvents;
    Location lastLocation = dbManager->getLastLocation(userID);
    int familyID = dbManager->getUserFamilyID(userID);
    vector<Zone> zones = dbManager->getZones(familyID);

    for(const auto& zone : zones)
    {
        float radius_in_degrees= zone.radius/111000.0f;
        float distance = haversine_distance(lastLocation.lat, lastLocation.lon, zone.centerLat, zone.centerLon);
        //float distance = sqrt(pow(lastLocation.lat - zone.centerLat, 2) + pow(lastLocation.lon - zone.centerLon, 2));
        bool isInZone = distance <= zone.radius;

        bool wasInZone = false;
        if(userZoneStatus[userID].count(zone.zoneID) > 0)
        {
            wasInZone = userZoneStatus[userID][zone.zoneID];
        }
        if(!wasInZone && isInZone)
        {
            zoneEvents.push_back(ZoneEV{zone.zoneID,lastLocation.lat,lastLocation.lon ,"enter"});
        }
        else if(wasInZone && !isInZone)
        {
            zoneEvents.push_back(ZoneEV{zone.zoneID, lastLocation.lat,lastLocation.lon, 
                "exit"});
        }
        userZoneStatus[userID][zone.zoneID] = isInZone;
        cout << "User " << userID << " is in zone " << zone.zoneID << ": " << isInZone << endl;

    }
    
    return zoneEvents;
}

void ZoneManager::SendZoneNotifications(int userID, int zoneID, const string& type)
{
    int familyID = dbManager->getUserFamilyID(userID);
    std::vector<int> memberIDs;
    dbManager->getFamilyMembers(familyID, memberIDs);
    for(int memberID : memberIDs)
    {
        if(memberID != userID)
        {
            dbManager->addAlert(memberID, type + " zone " + std::to_string(zoneID));
        }
    }
    alertManager->saveAlert(userID, type + " zone " + std::to_string(zoneID));
    cout << "User " << userID << " has " << type << "ed zone " << zoneID << std::endl;
}