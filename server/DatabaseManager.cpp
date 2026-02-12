#include "DatabaseManager.h"
#include <stdexcept>
#include <iostream>
using namespace std;
DatabaseManager::DatabaseManager()
{
    if(sqlite3_open("families.db",&db)!= SQLITE_OK)
    {
        cerr<<("Nu se poate deschide baza de date");
        db=nullptr;
    }
    else
        initDatabase();
}
DatabaseManager::~DatabaseManager()
{
    sqlite3_close(db);
}
void DatabaseManager::initDatabase()
{
    const char* sql_users=
                "CREATE TABLE IF NOT EXISTS users ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                " username TEXT NOT NULL UNIQUE, "
                "family_id INTEGER"
                ");";
    const char* sql_locations=
                "CREATE TABLE IF NOT EXISTS locations ("
                "id_location INTEGER PRIMARY KEY AUTOINCREMENT,"
                "user_id INTEGER NOT NULL,"
                "latitude REAL,"
                "longitude REAL, "
                "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
                "FOREIGN KEY(user_id) REFERENCES users(id)"
                ");";
    const char * sql_zones=
                "CREATE TABLE IF NOT EXISTS zones ("
                "id_zone INTEGER PRIMARY KEY AUTOINCREMENT,"
                "family_id INTEGER NOT NULL,"
                "center_latitude REAL,"
                "center_longitude REAL,"
                "radius REAL, "
                "FOREIGN KEY(family_id) REFERENCES users(family_id)"
                ");";
    const char* sql_alerts=
                "CREATE TABLE IF NOT EXISTS alerts ("
                "id_alert INTEGER PRIMARY KEY AUTOINCREMENT,"
                "user_id INTEGER NOT NULL,"
                "type TEXT,"
                "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
                "FOREIGN KEY(user_id) REFERENCES users(id)"
                ");";
    //executam crearea tabelelor
    sqlite3_exec(db,sql_users,0,0,0);
    sqlite3_exec(db,sql_locations,0,0,0);
    sqlite3_exec(db,sql_zones,0,0,0);
    sqlite3_exec(db,sql_alerts,0,0,0);

}     

bool DatabaseManager::userExists(const string& username)
{
    string sql="SELECT COUNT(*) FROM users WHERE username='"+username+"';";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    bool exists=false;
    if(sqlite3_step(stmt)==SQLITE_ROW)
    {
        exists=sqlite3_column_int(stmt,0)>0;
    }
    sqlite3_finalize(stmt);
    return exists; 
}
int DatabaseManager::getUserID(const string& username)
{
    string sql="SELECT id FROM users WHERE username='"+username+"';";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    int userID=-1;
    if(sqlite3_step(stmt)==SQLITE_ROW)
    {
        userID=sqlite3_column_int(stmt,0);
    }
    sqlite3_finalize(stmt);
    return userID; 
}
bool DatabaseManager::addUser(const string& username, int familyID)
{
    string sql="INSERT INTO users (username,family_id) VALUES ('"+username+"',"+to_string(familyID)+");";
    char* errMsg=0;
    int rc=sqlite3_exec(db,sql.c_str(),0,0,&errMsg);
    if(rc!=SQLITE_OK)
    {
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}
bool DatabaseManager::getFamilyMembers(int familyID, vector<int>& memberIDS)
{
    string sql="SELECT id FROM users WHERE family_id="+to_string(familyID)+";";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    while(sqlite3_step(stmt)==SQLITE_ROW)
    {
        int id=sqlite3_column_int(stmt,0);
        memberIDS.push_back(id);
    }
    sqlite3_finalize(stmt);
    return true; 
}
bool DatabaseManager::addLocation(int userID, float latitude, float longitude)
{
    cout << "[DB DEBUG] Inserting location for userID=" << userID
     << " lat=" << latitude << " lon=" << longitude << endl;

    string sql="INSERT INTO locations (user_id,latitude,longitude, timestamp) VALUES ("+to_string(userID)+","+to_string(latitude)+","+to_string(longitude)+", datetime('now'));";
    char* errMsg=0;
    int rc=sqlite3_exec(db,sql.c_str(),nullptr,nullptr,&errMsg);
    if(rc!=SQLITE_OK)
    {
        cerr << "[SQL ERROR][addLocation] " << errMsg << endl;
        sqlite3_free(errMsg);
        return false;
    }
    cout << "[DB] Location inserted OK for user " << userID << endl;
    return true;
}
vector<Location> DatabaseManager::getLocations(int userID)
{
    vector<Location> locations;
    string sql="SELECT id_location, user_id, latitude, longitude, timestamp FROM locations WHERE user_id="+to_string(userID)+";";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    while(sqlite3_step(stmt)==SQLITE_ROW)
    {
        Location loc;
        loc.locationID=sqlite3_column_int(stmt,0);
        loc.userID=sqlite3_column_int(stmt,1);
        loc.lat=static_cast<float>(sqlite3_column_double(stmt,2));
        loc.lon=static_cast<float>(sqlite3_column_double(stmt,3));
        loc.time=reinterpret_cast<const char*>(sqlite3_column_text(stmt,4));
        locations.push_back(loc);
    }
    sqlite3_finalize(stmt);
    return locations; 
}
Location DatabaseManager::getLastLocation(int userID)
{
    auto locations=getLocations(userID);
    if(!locations.empty())
    {
        return locations.back();
    }
    cerr<<"No locations found for user"<<userID<<"\n";
    return Location{};
}

vector<Zone> DatabaseManager::getZones(int familyID)
{
    vector<Zone> zones;
    string sql="SELECT id_zone, family_id, center_latitude, center_longitude, radius FROM zones WHERE family_id="+to_string(familyID)+";";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    while(sqlite3_step(stmt)==SQLITE_ROW)
    {
        Zone zone;
        zone.zoneID=sqlite3_column_int(stmt,0);
        zone.familyID=sqlite3_column_int(stmt,1);
        zone.centerLat=static_cast<float>(sqlite3_column_double(stmt,2));
        zone.centerLon=static_cast<float>(sqlite3_column_double(stmt,3));
        zone.radius=static_cast<float>(sqlite3_column_double(stmt,4));
        zones.push_back(zone);
    }
    sqlite3_finalize(stmt);
    return zones; 
}
bool DatabaseManager::addZone(int familyID, float latitude, float longitude, float radius)
{
    string sql="INSERT INTO zones (family_id,center_latitude,center_longitude,radius) VALUES ("+ to_string(familyID)+","+to_string(latitude)+","+to_string(longitude)+","+to_string(radius)+");";
    char* errMsg=0;
    int rc=sqlite3_exec(db,sql.c_str(),0,0,&errMsg);
    if(rc!=SQLITE_OK)
    {
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}
bool DatabaseManager::addAlert(int userID, const string &type)
{
    string sql="INSERT INTO alerts (user_id,type,timestamp) VALUES ("+to_string(userID)+",'"+type+"', datetime('now'));";
    char* errMsg=0;
    int rc=sqlite3_exec(db,sql.c_str(),0,0,&errMsg);
    if(rc!=SQLITE_OK)
    {
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}
vector<Alert> DatabaseManager::getAlerts(int familyID)
{
    vector<Alert> alerts;
    string sql="SELECT a.id_alert, a.user_id, a.type, a.timestamp FROM alerts a "
               "JOIN users u ON a.user_id = u.id "
               "WHERE u.family_id="+to_string(familyID)+";";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    while(sqlite3_step(stmt)==SQLITE_ROW)
    {
        Alert alert;
        alert.alertID=sqlite3_column_int(stmt,0);
        alert.userID=sqlite3_column_int(stmt,1);
        alert.type=reinterpret_cast<const char*>(sqlite3_column_text(stmt,2));
        alert.time=reinterpret_cast<const char*>(sqlite3_column_text(stmt,3));
        alerts.push_back(alert);                                    
    }
    sqlite3_finalize(stmt);
    return alerts; 
}
int DatabaseManager::getUserFamilyID(int userID)
{
    string sql="SELECT family_id FROM users WHERE id="+to_string(userID)+";";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    int familyID=-1;
    if(sqlite3_step(stmt)==SQLITE_ROW)
    {
        familyID=sqlite3_column_int(stmt,0);
    }
    sqlite3_finalize(stmt);
    return familyID; 
}
string DatabaseManager::getUsername(int userID)
{
    string sql="SELECT username FROM users WHERE id="+to_string(userID)+";";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db,sql.c_str(),-1,&stmt,0);
    string username;
    if(sqlite3_step(stmt)==SQLITE_ROW)
    {
        username=reinterpret_cast<const char*>(sqlite3_column_text(stmt,0));
    }
    sqlite3_finalize(stmt);
    return username; 
}