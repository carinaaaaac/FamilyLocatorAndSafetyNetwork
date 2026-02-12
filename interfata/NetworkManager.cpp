#include "NetworkManager.h"
#include <QDebug>
#include <QStringList>

NetworkManager::NetworkManager(QObject* parent) : QObject(parent) {
    socket = new QTcpSocket(this);
    socket->connectToHost("10.102.96.63", 8080);

    connect(socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead);
    connect(socket, &QTcpSocket::connected, this, &NetworkManager::onConnectedSlot);
    connect(socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnectedSlot);
}

void NetworkManager::login(const QString& user) {
    QString cmd = QString("LOGIN %1 \n").arg(user);
    socket->write(cmd.toUtf8());
}

void NetworkManager::logout() {
    socket->write("LOGOUT\n");
}

void NetworkManager::updateLocation(double lat, double lon) {
    QString cmd = QString("UPDATE_LOCATION %1 %2\n").arg(lat).arg(lon);
    socket->write(cmd.toUtf8());
}

void NetworkManager::addZone(double lat, double lon, double radius) {
    QString cmd = QString("ADD_ZONE %1 %2 %3\n").arg(lat).arg(lon).arg(radius);
    socket->write(cmd.toUtf8());

    QVariantMap z;
    z["lat"] = lat;
    z["lon"] = lon;
    z["radius"] = radius;

    m_safeZones.append(z);
    emit safeZonesReceived(m_safeZones);
}

void NetworkManager::sendAlert(const QString& msg) {
    QString cmd = QString("ALERT %1\n").arg(msg);
    socket->write(cmd.toUtf8());
}
void NetworkManager::handleZonesFromServer(const QStringList& lines)
{
    QVariantList zones;
    for(const QString& line : lines){
        QStringList parts=line.split(' ');
        if(parts.size()!=3)
            continue;
        QVariantMap z;
        z["lat"]= parts[0].toDouble();
        z["lon"]=parts[1].toDouble();
        z["radius"]=parts[2].toDouble();
        zones << z;
    }
    emit safeZonesReceived(zones);
}

void NetworkManager::onReadyRead() {
    while (socket->canReadLine()) {
        QString line = socket->readLine().trimmed();
        //qDebug() << "[DEBUG] Line from server:" << line;
        if(line.startsWith("LOGIN_OK")){
            //qDebug() << "[DEBUG] Emitting loginSucceeded";
            emit loginSucceeded();
        }
        if(line == "ZONE_BEGIN"){
            readingZones = true;
            zoneLines.clear();
            continue;
        }
        else if(line == "ZONE_END"){
            readingZones=false;
            handleZonesFromServer(zoneLines);
            continue;
        }
        else if(readingZones && line.startsWith("ZONE")){
            zoneLines << line.mid(5);
            continue;
        }
        if (line.startsWith("ALERT")) {
            emit alertReceived(line);
        } else if (line.contains("LOCATIE ACTUALIZATA")) {
            QStringList parts= line.split(" ");
            if(parts.size() >= 4){
                double lat=parts[2].toDouble();
                double lon=parts[3].toDouble();
                emit locationUpdated(lat,lon);
            }
            emit infoMessage(line);   // trimitem și pe interfață
        } else if (line.contains("ZONA ADAUGATA")) {
            // emit zoneAdded(zoneID);
            emit infoMessage(line);
        }
        else if (line.startsWith("EROARE")){
            emit errorMessage(line);
        }
        else {
            // orice alt mesaj server
            emit infoMessage(line);
        }
    }
}



void NetworkManager::onConnectedSlot() { emit connected(); }
void NetworkManager::onDisconnectedSlot() { emit disconnected(); }
