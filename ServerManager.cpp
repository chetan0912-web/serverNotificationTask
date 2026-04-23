#include "ServerManager.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>

ServerManager::ServerManager(QAbstractListModel* parent) : QAbstractListModel(parent)
{
}
void ServerManager::readFromCsv(QString fileName)
{
    for(auto &server : m_mainServer)
    {
        delete server;
    }
    m_mainServer.clear();

    QFile file(fileName);

    if(!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "File not opened";
        return;
    }

    QTextStream in(&file);

    beginResetModel();

    while(!in.atEnd())
    {
        QString line = in.readLine();

        if(line.isEmpty())
            continue;

        QStringList data = line.split(",");

        if(data.size() < 3)
            continue;

        QString name = data[0];
        QString ip = data[1];
        int ping = data[2].toInt();

        ServerData* server = new ServerData(name, ip, ping, this);

        m_mainServer.insert(name, server);
    }
    endResetModel();

    syncSubServer();
    display();
}

void ServerManager::display()
{
    for(const auto &key : m_mainServer.keys())
    {
        ServerData* server = m_mainServer.value(key);
        qDebug() << "address  " << m_mainServer.value(key)
                 <<"|  Server:" << server->name()
                 << "| IP:" << server->ipAddress()
                 << "| Ping:" << server->ping()
                 << "\n\n";
    }
    qDebug() << "-----------SubServer list-----------\n\n";
    for (auto &skey : m_subServer.keys())
    {
        ServerData* server = m_subServer.value(skey);

        qDebug() << skey << " address:" << m_subServer.value(skey)
                 << "| Server:" << server->name()
                 << "| IP:" << server->ipAddress();
    }
}

void ServerManager::addToSubServer(int index)
{
    if (index < 0 || index >= m_mainServer.size())
        return;

    ServerData* server = m_mainServer.values().at(index);
    QString name = server->name();

    qDebug() << "Adress: " << server << name;
    if(m_subServer.size() < 3)
    {

        if (!m_subServer.contains(name)) {
            m_subServer.insert(name, server);

            emit subServersChanged();
        }
    }
}

QVariantList ServerManager::subServerList() const
{
    QVariantList list;

    for (auto &server : m_subServer) {
        if (server)
            list.append(QVariant::fromValue(static_cast<QObject*>(server)));
    }

    return list;
}

int ServerManager::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_mainServer.size();
}

QVariant ServerManager::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_mainServer.size())
        return QVariant();

    ServerData* server = m_mainServer.values().at(index.row());

    switch(role) {
    case NameRole:
        return server->name();
    case IpAddressRole:
        return server->ipAddress();
    case PingRole:
        return server->ping();
    }

    return QVariant();
}

QHash<int, QByteArray> ServerManager::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[NameRole] = "name";
    roles[IpAddressRole] = "ipAddress";
    roles[PingRole] = "ping";
    return roles;
}

void ServerManager::syncSubServer()
{
    for (auto it = m_subServer.begin(); it != m_subServer.end(); )
    {
        QString name = it.key();

        if (m_mainServer.contains(name))
        {
            auto obj =  m_subServer.find(it.key());
            qDebug() << "addrss is ========== " << obj.value();
            qDebug() << "address : " << it.value();
            it.value() = m_mainServer.value(name);
            ++it;

        }

        else
        {
            it = m_subServer.erase(it);
        }
    }

    emit subServersChanged();
}