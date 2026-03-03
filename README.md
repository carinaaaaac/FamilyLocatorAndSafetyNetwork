# Family Locator and Safety Network

## Overview
**Family Locator and Safety Network** is a real-time tracking and safety application based on a client-server architecture. It allows families to monitor each other's locations on a map, establish virtual "safe zones" (geofencing), and instantly broadcast SOS alerts in case of an emergency. 

##  Key Features
* **Real-Time Location Tracking:** Clients periodically send their GPS coordinates to the server, updating the family map in real time.
* **Geofencing (Safe Zones):** Users can define circular safe areas (using latitude, longitude, and radius). The system monitors and alerts users when family members enter or leave these zones.
* **Emergency SOS Alerts:** A dedicated alert button instantly notifies all connected family members when a user is in danger.
* **Secure User Authentication:** Users log in with a unique username and are grouped by a `family_id` to ensure privacy and correct data distribution.

##  Technologies Used
* **Language:** C++17 
* **Client Framework (GUI):** Qt 6 (Qt Quick, QML, QtPositioning, QtLocation, QtNetwork) 
* **Networking:** TCP Sockets 
* **Server Architecture:** I/O Multiplexing using `select()` for concurrent client management 
* **Database:** SQLite (local file-based relational database) 
* **Build System:** CMake 

##  System Architecture
The project is divided into three main components:
1. **The Client (Qt/QML):** Provides the user interface, including a map view (via OSM plugin), login screen, and action buttons (Update Location, Add Zone, Alert).
2. **The Server (C++):** Manages connections and handles business logic through dedicated managers:
   * `CommandHandling`: Parses incoming text commands.
   * `UserManager`: Handles authentication and family grouping.
   * `LocationManager`: Processes and stores GPS updates.
   * `ZoneManager`: Validates geofencing parameters.
   * `AlertManager`: Distributes SOS notifications to family members.
   * `DatabaseManager`: Centralizes SQLite transactions.
3. **The Database (SQLite):** Maintains tables for `users`, `locations`, and `zones`.

## Communication Protocol
The application uses a custom text-based protocol over TCP. Each command is separated by a newline (`\n`), and parameters are space-separated.

**Sample Client Commands:**
* `LOGIN <username>`: Authenticates the user.
* `UPDATE_LOCATION <lat> <lon>`: Sends the current GPS coordinates.
* `ADD_ZONE <lat> <lon> <radius>`: Registers a new safe zone.
* `ALERT`: Broadcasts an emergency signal.

**Sample Server Responses:**
* `LOGIN_OK: <userID>` or `ERROR: INVALID USERNAME`.
* `ZONE_OK` / `ZONE_EVENT <userID> <zoneID> ENTER/EXIT`.
* `ALERT_EVENT: <userID>`.

##  How to Run

### Prerequisites
* **Qt 6** installed (with Location, Positioning, and Network modules).
* **CMake** (minimum version 3.16).
* **C++ Compiler** supporting C++17.
* **SQLite3** library.

### Building the Client
1. Clone the repository.
2. Open the project folder containing `CMakeLists.txt`.
3. Build using CMake:
   ```bash
   mkdir build && cd build
   cmake ..
   cmake --build .
