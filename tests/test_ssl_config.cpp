#include "../src/core/model/server_block.h"

#include <QtTest>

using namespace nxt;

class SslConfigTest : public QObject {
    Q_OBJECT

private slots:
    void serializesSslDirectives();
};

void SslConfigTest::serializesSslDirectives()
{
    SslConfig ssl;
    ssl.enabled = true;
    ssl.certificatePath = QStringLiteral("/etc/nginx/cert.pem");
    ssl.certificateKeyPath = QStringLiteral("/etc/nginx/key.pem");
    ssl.protocols = QStringList{QStringLiteral("TLSv1.2"), QStringLiteral("TLSv1.3")};
    ssl.ciphers = QStringList{QStringLiteral("HIGH"), QStringLiteral("!MD5")};

    const QString text = ssl.toNginxConfig();
    QVERIFY(text.contains(QStringLiteral("ssl_certificate /etc/nginx/cert.pem;")));
    QVERIFY(text.contains(QStringLiteral("ssl_certificate_key /etc/nginx/key.pem;")));
    QVERIFY(text.contains(QStringLiteral("ssl_protocols TLSv1.2 TLSv1.3;")));
    QVERIFY(text.contains(QStringLiteral("ssl_ciphers HIGH:!MD5;")));
}

QTEST_APPLESS_MAIN(SslConfigTest)

#include "test_ssl_config.moc"
