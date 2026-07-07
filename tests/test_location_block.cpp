#include "../src/core/model/location_block.h"

#include <QtTest>

using namespace nxt;

class LocationBlockTest : public QObject {
    Q_OBJECT

private slots:
    void serializesReverseProxyLocation();
    void parsesStaticLocation();
};

void LocationBlockTest::serializesReverseProxyLocation()
{
    LocationBlock block;
    block.type = LocationBlock::Type::ReverseProxy;
    block.path = QStringLiteral("/api/");
    block.proxyPass = QStringLiteral("http://127.0.0.1:9000");
    block.websocket = true;

    const QString text = block.toNginxConfig();
    QVERIFY(text.contains(QStringLiteral("location /api/")));
    QVERIFY(text.contains(QStringLiteral("proxy_pass http://127.0.0.1:9000;")));
    QVERIFY(text.contains(QStringLiteral("proxy_set_header Upgrade $http_upgrade;")));
}

void LocationBlockTest::parsesStaticLocation()
{
    const QString text =
        QStringLiteral("location ^~ /assets/ {\n"
                       "    root /srv/www;\n"
                       "    index index.html;\n"
                       "    autoindex on;\n"
                       "}\n");

    const LocationBlock block = LocationBlock::fromConfig(text);
    QCOMPARE(block.type, LocationBlock::Type::StaticFile);
    QCOMPARE(block.matchModifier, QStringLiteral("^~"));
    QCOMPARE(block.path, QStringLiteral("/assets/"));
    QCOMPARE(block.root, QStringLiteral("/srv/www"));
}

QTEST_APPLESS_MAIN(LocationBlockTest)

#include "test_location_block.moc"
