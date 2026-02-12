#pragma once
#include <string>
#include <vector>
#include "DatabaseManager.h"

class AlertManager {
private:
    DatabaseManager* dbManager;
public:
    AlertManager(DatabaseManager* dbm) : dbManager(dbm) {}
    void saveAlert(int userID, const std::string& type);
    std::vector<Alert> getAlertsForFamily(int userID);
    void sendAlertNotifications(int userID, const std::string& type);
};