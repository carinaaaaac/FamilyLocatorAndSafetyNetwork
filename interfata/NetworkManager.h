#pragma once
#include <QObject>
#include <QTcpSocket>
#include <QString>

class NetworkManager : public QObject {
    Q_OBJECT
public:
    explicit NetworkManager(QObject* parent = nullptr);

    Q_INVOKABLE void login(const QString& user);
    Q_INVOKABLE void logout();
    Q_INVOKABLE void updateLocation(double lat, double lon);
    Q_INVOKABLE void addZone(double lat, double lon, double radius);
    Q_INVOKABLE void sendAlert(const QString& msg);
    Q_INVOKABLE void requestSafeZones(){
        socket->write("GET_ZONES\n");
    }

signals:
    void connected();
    void disconnected();
    void alertReceived(const QString& msg);
    void locationUpdated(double lat, double lon);
    void zoneAdded(int zoneID);
    void infoMessage(const QString& msg);
    void loginSucceeded();
    void errorMessage(QString msg);
    void safeZonesReceived(QVariantList zones);
private slots:
    void onReadyRead();
    void onConnectedSlot();
    void onDisconnectedSlot();

private:
    QTcpSocket* socket;
    bool readingZones=false;
    QStringList zoneLines;
    QVariantList m_safeZones;
    void handleZonesFromServer(const QStringList& lines);
};
