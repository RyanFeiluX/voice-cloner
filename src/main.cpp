#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTranslator>
#include <QLocale>
#include <QIcon>
#include "src/app/Application.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("VoiceCloner");
    QCoreApplication::setApplicationName("VoiceCloner");
    QCoreApplication::setApplicationVersion(APP_VERSION);

    QGuiApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/icons/app.png"));

    QTranslator translator;
    const QString locale = QLocale::system().name();
    if (translator.load("VoiceCloner_" + locale, ":/i18n")) {
        app.installTranslator(&translator);
    }

    Application application;
    application.setInitialTranslator(&translator);

    QQmlApplicationEngine engine;
    application.initialize(engine);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() {
        QCoreApplication::exit(-1);
    });

    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/VoiceCloner/src/ui/qml/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
