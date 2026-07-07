#include "../src/core/model/server_block.h"

#include <QtTest>

using namespace nxt;

class ServerBlockTest : public QObject {
    Q_OBJECT

private slots:
    void serializesServerBlock();
};

void ServerBlockTest::serializesServerBlock()
{
    ServerBlock block;
    block.name = QStringLiteral("example");
    block.serverNames = QStringList{QStringLiteral("example.com"), QStringLiteral("www.example.com")};
    block.listenPort = 443;
    block.sslEnabled = true;
    block.ssl.certificatePath = QStringLiteral("/etc/nginx/cert.pem");
    block.ssl.certificateKeyPath = QStringLiteral("/etc/nginx/key.pem");

    LocationBlock location;
    location.path = QStringLiteral("/");
    location.proxyPass = QStringLiteral("http://127.0.0.1:8080");
    block.locations.append(location);

    const QString text = block.toNginxConfig();
    QVERIFY(text.contains(QStringLiteral("listen 443 ssl;")));
    QVERIFY(text.contains(QStringLiteral("server_name example.com www.example.com;")));
    QVERIFY(text.contains(QStringLiteral("proxy_pass http://127.0.0.1:8080;")));
}

QTEST_APPLESS_MAIN(ServerBlockTest)

#include "test_server_block.moc"
