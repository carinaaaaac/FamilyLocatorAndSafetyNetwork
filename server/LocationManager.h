#pragma once
#include<vector>
#include "DatabaseManager.h"
#include "ZoneManager.h"

using namespace std;
struct LocationEv{
    int locationID;
    string type;
    float lat,lon;
    int zoneID;
};
class LocationManager {
private:
    DatabaseManager* dbManager;
    ZoneManager* zoneManager;
public:
    LocationManager(DatabaseManager* dbm, ZoneManager* zm) : dbManager(dbm), zoneManager(zm) {}
    void updateLocation(int userID, float latitude, float longitude);
    vector<Location> getLocations(int userID);
    Location getLastLocation(int userID);
    vector<LocationEv> checkLocationEvents(int userID);
    
};
