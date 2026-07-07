#include "../src/core/model/config_importer.h"

#include <QtTest>

using namespace nxt;

class ConfigImporterTest : public QObject {
    Q_OBJECT

private slots:
    void importsServerBasics();
};

void ConfigImporterTest::importsServerBasics()
{
    const QString conf =
        QStringLiteral("server {\n"
                       "    listen 8080;\n"
                       "    server_name api.example.com www.api.example.com;\n"
                       "    location / {\n"
                       "        proxy_pass http://127.0.0.1:9000;\n"
                       "    }\n"
                       "}\n");

    const ServerBlock block = ConfigImporter::fromConfig(conf);
    QCOMPARE(block.listenPort, 8080);
    QCOMPARE(block.serverNames.size(), 2);
    QCOMPARE(block.serverNames.first(), QStringLiteral("api.example.com"));
    QCOMPARE(block.locations.size(), 1);
    QCOMPARE(block.locations.first().proxyPass, QStringLiteral("http://127.0.0.1:9000"));
}

QTEST_APPLESS_MAIN(ConfigImporterTest)

#include "test_config_importer.moc"
