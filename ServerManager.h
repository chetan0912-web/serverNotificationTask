#ifndef SERVERMANAGER_H
#define SERVERMANAGER_H

#include <QAbstractListModel>
#include <QMap>
#include <QPointer>
#include <QStringList>

#include <QVariantList>
#include "serverdata.h"

class ServerManager : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(QVariantList subServerList READ subServerList NOTIFY subServersChanged)

public:
    enum ServerRoles {
        NameRole = 1,
        IpAddressRole,
        PingRole
    };

    explicit ServerManager(QAbstractListModel* parent = nullptr);

    Q_INVOKABLE void readFromCsv(QString newFileName);
    Q_INVOKABLE void display();

    Q_INVOKABLE void addToSubServer(int index);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    QVariantList subServerList() const;
    void syncSubServer();

signals:
    void subServersChanged();

private:
    QMap<QString, ServerData*> m_mainServer;
    QMap<QString, QPointer<ServerData>> m_subServer;
    // QStringList m_subServerOrder;
};

#endif // SERVERMANAGER_