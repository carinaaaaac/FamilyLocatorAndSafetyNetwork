#pragma once
#include <string>
#include "DatabaseManager.h"

class UserManager {
private:
    DatabaseManager* dbManager;
public:
    UserManager(DatabaseManager* dbm) : dbManager(dbm) {}
    bool login(const std::string& username);
    bool addUser(const std::string& username, int familyID);
    int getUserID(const std::string& username);
    bool getFamilyMembers(int familyID, std::vector<int>& memberIDs);
    int getUserFamilyID(int userID) {
        return dbManager->getUserFamilyID(userID);
    }
    std::string getUsername(int userID) {
        return dbManager->getUsername(userID);
    }
};