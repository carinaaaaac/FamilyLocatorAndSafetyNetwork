
#include "LocationManager.h"
#include <iostream>
using namespace std;
void LocationManager::updateLocation(int userID, float latitude, float longitude)
{
    cout << "[DEBUG] Saving location for user "
    << userID << " lat=" << latitude
    << " lon=" << longitude << endl;
    dbManager->addLocation(userID,latitude,longitude);
}   
vector<Location> LocationManager::getLocations(int userID)
{
    return dbManager->getLocations(userID);
}
Location LocationManager::getLastLocation(int userID)
{
    return dbManager->getLastLocation(userID);
}
vector<LocationEv> LocationManager::checkLocationEvents(int userID)
{
    vector<LocationEv> locationEvents;
    if(!dbManager)
        return locationEvents;
    vector<ZoneEV> zoneEvents = zoneManager->checkZonesEV(userID);
    //vector<Location> userlastlocation=dbManager->getLocations(userID);
    auto locations=dbManager->getLocations(userID);
    cout << "[DEBUG] Locations size=" << locations.size() << endl;
for(auto& loc : locations)
    cout << loc.lat << " " << loc.lon << endl;
    if(locations.empty())
        return locationEvents; //adica nimic

    Location lastlocation=locations.back();

    bool isInAnyZone=false;
    for(const auto& ze : zoneEvents)
    {
        if(ze.type.empty())
            continue;
        LocationEv le;
        le.locationID = lastlocation.locationID;
        le.lat=lastlocation.lat;
        le.lon=lastlocation.lon;
        le.type = ze.type + " zone " + std::to_string(ze.zoneID);
        le.zoneID = ze.zoneID;
        locationEvents.push_back(le);

        if(ze.type == "enter" || ze.type == "exit")
        {
            isInAnyZone=true;
        }   
    }
    if(!isInAnyZone)
    {
        //userul nu e in nicio zona
        LocationEv le;
        le.locationID = lastlocation.locationID;
        le.lat=lastlocation.lat;
        le.lon=lastlocation.lon;
        string username=dbManager->getUsername(userID);
        le.type = string("NOTIFICARE: UTILIZATORUL ")+ username + " NU ESTE IN NICIO ZONA SIGURA DEFINITA";
        locationEvents.push_back(le);
    }
    return locationEvents;
}