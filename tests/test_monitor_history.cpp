#include "../src/core/monitor/monitor_history.h"

#include <QtTest>
#include <QTemporaryDir>

using namespace nxt;

class MonitorHistoryTest : public QObject {
    Q_OBJECT

private slots:
    void insertsAndQueriesRecords();
};

void MonitorHistoryTest::insertsAndQueriesRecords()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    MonitorHistory history(tempDir.path() + QStringLiteral("/monitor.sqlite"));
    QVERIFY(history.initialize());

    MonitorRecord record;
    record.timestamp = QDateTime::currentDateTimeUtc();
    record.activeConnections = 5;
    record.accepts = 100;
    record.handled = 100;
    record.requests = 250;
    QVERIFY(history.insert(record));

    const QVector<MonitorRecord> records = history.queryRange(record.timestamp.addSecs(-10),
                                                              record.timestamp.addSecs(10));
    QCOMPARE(records.size(), 1);
    QCOMPARE(records.first().activeConnections, 5);
    QCOMPARE(records.first().requests, 250);
}

QTEST_APPLESS_MAIN(MonitorHistoryTest)

#include "test_monitor_history.moc"
