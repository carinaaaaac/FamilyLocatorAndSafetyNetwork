#include "AlertManager.h"
#include<iostream>
using namespace std;
void AlertManager::saveAlert(int userID, const string& type)
{
    if(dbManager->addAlert(userID,type))
    {
        cout<<"Alert saved for user "<<userID<<" of type "<<type<<"\n";
    }
    else
    {
        cout<<"Failed to save alert for user "<<userID<<"\n";
    }
    sendAlertNotifications(userID,type);
}
vector<Alert> AlertManager::getAlertsForFamily(int userID)
{
    int familyID=dbManager->getUserFamilyID(userID);
    return dbManager->getAlerts(familyID);
}
void AlertManager::sendAlertNotifications(int userID, const string& type)
{
    int familyID=dbManager->getUserFamilyID(userID);
    vector<int> memberIDs;
    dbManager->getFamilyMembers(familyID,memberIDs);
    for(int memberID : memberIDs)
    {
        if(memberID!=userID)
        {
            dbManager->addAlert(memberID,type);
            cout<<"Notification sent to user "<<memberID<<" about alert of type "<<type<<" from user "<<userID<<"\n";
        }
    }
}