#pragma once
#include <sqlite3.h>
#include <string>
#include <vector>

struct Location{
    int locationID;
    int userID;
    float lat;
    float lon;
    std::string time;
};
struct Zone{
    int zoneID;
    int familyID;
    float centerLat;
    float centerLon;
    float radius;
};
struct Alert{
    int alertID;
    int userID;
    std::string type;
    std::string time;
};
struct User{
    int userID;
    std::string username;
    int familyID;
};
class DatabaseManager{
private:
    sqlite3* db;
public:
    DatabaseManager();
    ~DatabaseManager();
    void initDatabase();

    bool userExists(const std::string& username);
    int getUserID(const std::string& username);
    bool addUser(const std::string& username, int familyID);
    bool getFamilyMembers(int familyID,std::vector<int>& memberIDS);
    int getUserFamilyID(int userID);
    std::string getUsername(int userID);

    bool addLocation(int userID, float latitude, float longitude);
    std::vector<Location> getLocations(int userID);
    Location getLastLocation(int userID);

    bool addZone(int familyID,float latitude, float longitude, float radius);
    std::vector<Zone> getZones(int familyID);
    
    bool addAlert(int userID, const std::string &type);
    std::vector<Alert> getAlerts(int familyID);
};