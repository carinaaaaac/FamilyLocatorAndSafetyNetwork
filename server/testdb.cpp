#include "DatabaseManager.h"
#include <iostream>

using namespace std;

int main()
{
    try {
        DatabaseManager dbManager;
        dbManager.initDatabase();
        // Adaugare utilizatori
        dbManager.addUser("alice", 1);
        dbManager.addUser("bob", 1);

        // Verificare existenta utilizator
        if (dbManager.userExists("alice")) {
            cout << "User 'alice' exists." << endl;
        }

        // Adaugare locatie
        int aliceID = dbManager.getUserID("alice");
        dbManager.addLocation(aliceID, 45.76f, 21.23f);

        // Adaugare zona
        dbManager.addZone(1, 45.76f, 21.23f, 100.0f);

        // Adaugare alerta
        dbManager.addAlert(aliceID, "SOS");

        // Preluare si afisare alerte pentru familia 1
        vector<Alert> alerts = dbManager.getAlerts(1);
        for (const auto& alert : alerts) {
            cout << "Alert ID: " << alert.alertID << ", User ID: " << alert.userID
                 << ", Type: " << alert.type << ", Time: " << alert.time << endl;
        }

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}