#include <QGuiApplication>
#include  <QQmlApplicationEngine>
#include <QQmlContext>
#include "ServerManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    ServerManager server;

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty("serverManager", &server);

    const QUrl url(QStringLiteral("qrc:/ServerTask/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);

    return QCoreApplication::exec();
}
