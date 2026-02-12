#pragma once
#include<string>
#include "LocationManager.h"
#include "ZoneManager.h"
#include "UserManager.h"
#include "AlertManager.h"
struct CommandResult
{
    string response;
    bool isAlert;
};
class CommandHandling
{
private:
    LocationManager* locationManager;
    ZoneManager* zoneManager;
    UserManager* userManager;
    AlertManager* alertManager;
    DatabaseManager* dbManager;

    int currentUserID;
    bool loggedIn;
public:
    CommandHandling(LocationManager* lm, ZoneManager* zm, UserManager* um, AlertManager* am, DatabaseManager *db) : locationManager(lm), zoneManager(zm), userManager(um), alertManager(am),dbManager(db), loggedIn(false), currentUserID(-1) {}
    CommandResult parseCommand(const string& command,int userID);
    int getCurrentUserID() const { return currentUserID; }
};