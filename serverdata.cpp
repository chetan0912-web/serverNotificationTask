#include "serverdata.h"
#include <QtCore/qdebug.h>


ServerData::ServerData(QString name, QString ip, int ping, QObject *parent)
    : QObject(parent)
{
    m_name = name;
    m_ipAddress = ip;
    m_ping = ping;
}

ServerData::~ServerData()
{
    qDebug() << "ServerData distructer is called ";
}
QString ServerData::name() const
{
    return m_name;
}

QString ServerData::ipAddress() const
{
    return m_ipAddress;
}

int ServerData::ping() const
{
    return m_ping;
}

