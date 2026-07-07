#include "../src/core/model/config_repository.h"

#include <QtTest>
#include <QTemporaryDir>

using namespace nxt;

class ConfigRepositoryTest : public QObject {
    Q_OBJECT

private slots:
    void writesAndLoadsSite();
    void writesAndLoadsUpstream();
};

void ConfigRepositoryTest::writesAndLoadsSite()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    ServerBlock site;
    site.name = QStringLiteral("repo-test");
    site.serverNames = QStringList{QStringLiteral("repo-test.local")};
    LocationBlock location;
    location.path = QStringLiteral("/");
    location.proxyPass = QStringLiteral("http://127.0.0.1:8088");
    site.locations.append(location);

    QVERIFY(ConfigRepository::writeSite(tempDir.path(), site));

    const NginxConfig loaded = ConfigRepository::loadFromDirectory(tempDir.path());
    QCOMPARE(loaded.sites.size(), 1);
    QCOMPARE(loaded.sites.first().name, QStringLiteral("repo-test"));
    QCOMPARE(loaded.sites.first().serverNames.first(), QStringLiteral("repo-test.local"));
}

void ConfigRepositoryTest::writesAndLoadsUpstream()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    UpstreamBlock upstream;
    upstream.name = QStringLiteral("backend_pool");
    upstream.algorithm = QStringLiteral("least_conn");
    UpstreamServer server;
    server.address = QStringLiteral("10.0.0.1:8080");
    server.weight = 2;
    upstream.servers.append(server);

    QVERIFY(ConfigRepository::writeUpstream(tempDir.path(), upstream));

    const NginxConfig loaded = ConfigRepository::loadFromDirectory(tempDir.path());
    QCOMPARE(loaded.upstreams.size(), 1);
    QCOMPARE(loaded.upstreams.first().name, QStringLiteral("backend_pool"));
    QCOMPARE(loaded.upstreams.first().algorithm, QStringLiteral("least_conn"));
    QCOMPARE(loaded.upstreams.first().servers.size(), 1);
    QCOMPARE(loaded.upstreams.first().servers.first().address, QStringLiteral("10.0.0.1:8080"));
}

QTEST_APPLESS_MAIN(ConfigRepositoryTest)

#include "test_config_repository.moc"
