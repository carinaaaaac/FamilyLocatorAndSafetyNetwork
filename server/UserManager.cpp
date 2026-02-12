#include "UserManager.h"
#include <stdexcept>
using namespace std;
bool UserManager::login(const string& username)
{
    return dbManager->userExists(username);
}
bool UserManager::addUser(const string& username, int familyID)
{
    return dbManager->addUser(username,familyID);
}
int UserManager::getUserID(const string& username)
{
    return dbManager->getUserID(username);
}
bool UserManager::getFamilyMembers(int familyID, vector<int>& memberIDs)
{
    return dbManager->getFamilyMembers(familyID,memberIDs);
}