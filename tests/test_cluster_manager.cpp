#include "../src/core/controller/cluster_manager.h"

#include <QtTest>

using namespace nxt;

namespace {

class FakeController final : public INginxController {
    Q_OBJECT
public:
    FakeController(const QString& name, bool writeOk = true, bool testOk = true, bool reloadOk = true, bool connected = true)
        : m_name(name)
        , m_writeOk(writeOk)
        , m_testOk(testOk)
        , m_reloadOk(reloadOk)
        , m_connected(connected)
    {
        m_paths.confDir = QStringLiteral("/tmp");
    }

    NginxPaths paths() const override { return m_paths; }
    QString version() const override { return QStringLiteral("1.0"); }
    QString status() const override { return QStringLiteral("ok"); }
    bool start() override { return true; }
    bool stop() override { return true; }
    bool restart() override { return true; }
    bool reload() override { m_reloadCalled = true; return m_reloadOk; }
    QString testConfig() override { return m_testOk ? QStringLiteral("syntax is ok") : QStringLiteral("test failed"); }
    QString fetchStubStatus() const override { return QString(); }
    QString errorLog(int) const override { return QString(); }
    QString accessLog(int) const override { return QString(); }
    bool writeFile(const QString&, const QString&) override { ++m_writeCount; return m_writeOk; }
    bool removeFile(const QString&) override { return true; }
    QString readFile(const QString&) const override { return QString(); }
    QStringList listDir(const QString&) const override { return {}; }
    bool fileExists(const QString&) const override { return false; }
    QString connectionName() const override { return m_name; }
    bool isLocal() const override { return false; }
    bool isConnected() const override { return m_connected; }

    bool reloadCalled() const { return m_reloadCalled; }
    int writeCount() const { return m_writeCount; }

private:
    QString m_name;
    bool m_writeOk = true;
    bool m_testOk = true;
    bool m_reloadOk = true;
    bool m_connected = true;
    mutable bool m_reloadCalled = false;
    int m_writeCount = 0;
    NginxPaths m_paths;
};

}

class ClusterManagerTest : public QObject {
    Q_OBJECT

private slots:
    void deploysAcrossTargetsAndReportsProgress();
    void reportsReloadFailure();
    void rejectsUnsafeConfigNamesBeforeWriting();
};

void ClusterManagerTest::deploysAcrossTargetsAndReportsProgress()
{
    ClusterManager manager;
    FakeController okController(QStringLiteral("node-a"), true, true);
    FakeController failingController(QStringLiteral("node-b"), true, false);

    ServerBlock site;
    site.name = QStringLiteral("sample");
    site.serverNames = QStringList{QStringLiteral("sample.local")};
    NginxConfig config;
    config.sites.append(site);

    QVector<QString> callbackOrder;
    QVector<int> callbackProgress;
    const auto results = manager.deployConfig(
        config,
        {&okController, &failingController},
        [&callbackOrder, &callbackProgress](const ClusterManager::DeployResult& result, int completed, int total) {
            callbackOrder.append(result.target ? result.target->connectionName() : QStringLiteral("unknown"));
            callbackProgress.append(completed * 10 + total);
        });

    QCOMPARE(results.size(), 2);
    QVERIFY(results.at(0).success);
    QVERIFY(!results.at(1).success);
    QVERIFY(okController.reloadCalled());
    QVERIFY(!failingController.reloadCalled());
    const QVector<QString> expectedOrder{QStringLiteral("node-a"), QStringLiteral("node-b")};
    const QVector<int> expectedProgress{12, 22};
    QCOMPARE(callbackOrder, expectedOrder);
    QCOMPARE(callbackProgress, expectedProgress);
}

void ClusterManagerTest::reportsReloadFailure()
{
    ClusterManager manager;
    FakeController controller(QStringLiteral("node-reload"), true, true, false);

    ServerBlock site;
    site.name = QStringLiteral("sample");
    site.serverNames = QStringList{QStringLiteral("sample.local")};
    NginxConfig config;
    config.sites.append(site);

    const auto results = manager.deployConfig(config, {&controller});

    QCOMPARE(results.size(), 1);
    QVERIFY(!results.at(0).success);
    QVERIFY(controller.reloadCalled());
    QVERIFY(results.at(0).error.contains(QStringLiteral("reload failed"), Qt::CaseInsensitive));
}

void ClusterManagerTest::rejectsUnsafeConfigNamesBeforeWriting()
{
    ClusterManager manager;
    FakeController controller(QStringLiteral("node-safe"));

    ServerBlock site;
    site.name = QStringLiteral("../outside");
    NginxConfig config;
    config.sites.append(site);

    const auto results = manager.deployConfig(config, {&controller});

    QCOMPARE(results.size(), 1);
    QVERIFY(!results.first().success);
    QVERIFY(results.first().error.contains(QStringLiteral("unsafe"), Qt::CaseInsensitive));
    QCOMPARE(controller.writeCount(), 0);
    QVERIFY(!controller.reloadCalled());
}

QTEST_APPLESS_MAIN(ClusterManagerTest)

#include "test_cluster_manager.moc"
