#pragma once
#include <vector>
#include "DatabaseManager.h"
#include <string>
#include <unordered_map>
#include "AlertManager.h"

using namespace std;
struct ZoneEV{
    int zoneID;
    float lat,lon;
    string type;
};

class ZoneManager {
private:
    DatabaseManager* dbManager;
    AlertManager* alertManager;
    //cu ajutorul unordered map vom tine evidenta locatiilor anterioare utilizatorului
    unordered_map<int, unordered_map<int,bool>> userZoneStatus;
public:
    ZoneManager(DatabaseManager* dbm,AlertManager* am) : dbManager(dbm), alertManager(am) {}
    void addZone(int userID,float latitude, float longitude, float radius);
    vector<ZoneEV> checkZonesEV(int userID);
    void SendZoneNotifications(int userID, int zoneID,const string& type);
    }; 