#ifndef SERVERDATA_H
#define SERVERDATA_H

#include <QString>
#include <QObject>

class ServerData : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString name READ name NOTIFY nameChanged)
    Q_PROPERTY(QString ipAddress READ ipAddress NOTIFY ipAddressChanged)
    Q_PROPERTY(int ping READ ping NOTIFY pingChanged)

public:
    ServerData(QString name, QString ip, int ping, QObject *parent = nullptr);

    ~ServerData();

    QString name() const;
    QString ipAddress() const;
    int ping() const;

signals:
    void nameChanged();
    void ipAddressChanged();
    void pingChanged();

private:
    QString m_name;
    QString m_ipAddress;
    int m_ping;
};

#endif // SERVERDATA_H