#include "../src/common/nginx_utils.h"

#include <QtTest>

using namespace nxt;

class NginxUtilsTest : public QObject {
    Q_OBJECT

private slots:
    void parsesVersion();
    void parsesStubStatus();
    void describesStubStatusFailures();
    void validatesConfigNames();
};

void NginxUtilsTest::parsesVersion()
{
    const QString output = QStringLiteral("nginx version: nginx/1.26.1");
    QCOMPARE(NginxUtils::parseNginxVersion(output), QStringLiteral("1.26.1"));
}

void NginxUtilsTest::validatesConfigNames()
{
    QVERIFY(NginxUtils::isSafeConfigName(QStringLiteral("api.example-com_1")));
    QVERIFY(!NginxUtils::isSafeConfigName(QStringLiteral("../outside")));
    QVERIFY(!NginxUtils::isSafeConfigName(QStringLiteral("site/name")));
    QVERIFY(!NginxUtils::isSafeConfigName(QStringLiteral("site;rm -rf")));
    QVERIFY(!NginxUtils::isSafeConfigName(QString()));
}

void NginxUtilsTest::parsesStubStatus()
{
    const QString payload =
        QStringLiteral("Active connections: 3\n"
                       "server accepts handled requests\n"
                       " 10 10 25\n"
                       "Reading: 1 Writing: 1 Waiting: 1\n");

    const auto snapshot = NginxUtils::parseStubStatus(payload);
    QVERIFY(snapshot.valid);
    QCOMPARE(snapshot.activeConnections, 3);
    QCOMPARE(snapshot.requests, 25);
    QCOMPARE(snapshot.waiting, 1);
}

void NginxUtilsTest::describesStubStatusFailures()
{
    const QString statusPath = QStringLiteral("/nginx_status");

    QCOMPARE(
        NginxUtils::describeStubStatusFailure(QString(), statusPath),
        QStringLiteral("Remote stub_status returned no data. Ensure nginx exposes /nginx_status and curl or wget is available on the target host."));

    QCOMPARE(
        NginxUtils::describeStubStatusFailure(QStringLiteral("curl: not found\nwget: not found"), statusPath),
        QStringLiteral("Remote stub_status could not be fetched because neither curl nor wget is available on the target host."));

    QCOMPARE(
        NginxUtils::describeStubStatusFailure(QStringLiteral("curl: (7) Failed to connect: Connection refused"), statusPath),
        QStringLiteral("The remote stub_status endpoint /nginx_status refused the connection. Ensure nginx is running and exposes the status location."));

    QCOMPARE(
        NginxUtils::describeStubStatusFailure(QStringLiteral("HTTP/1.1 404 Not Found"), statusPath),
        QStringLiteral("The remote stub_status endpoint /nginx_status was not found. Ensure the status location is configured on the target host."));
}

QTEST_APPLESS_MAIN(NginxUtilsTest)

#include "test_nginx_utils.moc"
