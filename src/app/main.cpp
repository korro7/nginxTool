#include "../common/constants.h"
#include "../ui/main_window.h"

#include <QApplication>
#include <QCoreApplication>
#include <QIcon>
#include <QLocale>
#include <QSettings>
#include <QTranslator>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setStyle(QStringLiteral("Fusion"));
    QCoreApplication::setOrganizationName(nxt::constants::kOrganizationName);
    QCoreApplication::setApplicationName(nxt::constants::kApplicationName);
    app.setWindowIcon(QIcon(QStringLiteral(":/icons/app_icon.png")));

    QTranslator translator;
    QSettings settings;
    settings.beginGroup(QStringLiteral("language"));
    const QString preferredLocale = settings.value(QStringLiteral("locale")).toString();
    settings.endGroup();

    const QString localeName = preferredLocale.isEmpty() ? QLocale::system().name() : preferredLocale;
    translator.load(QStringLiteral("nginx-tool_%1.qm").arg(localeName), QCoreApplication::applicationDirPath());
    app.installTranslator(&translator);

    nxt::MainWindow window;
    window.show();
    return app.exec();
}
