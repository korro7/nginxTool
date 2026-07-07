#include "../src/ui/widgets/log_viewer.h"

#include <QtTest>

using namespace nxt;

class LogViewerLogicTest : public QObject {
    Q_OBJECT

private slots:
    void statusMessageForLogsReturnsFallbackWhenLogsAreEmpty();
    void statusMessageForLogsReturnsDefaultWhenFallbackIsEmpty();
    void statusMessageForLogsDescribesAvailableLogs();
    void statusMessageForFilterRestoresBaseStateWhenFilterClears();
    void statusMessageForFilterReportsNoMatches();
};

void LogViewerLogicTest::statusMessageForLogsReturnsFallbackWhenLogsAreEmpty()
{
    const QString fallback = QStringLiteral("No logs available yet. Check nginx paths, permissions, or runtime status.");
    QCOMPARE(LogViewer::statusMessageForLogs(QString(), QString(), fallback), fallback);
}

void LogViewerLogicTest::statusMessageForLogsReturnsDefaultWhenFallbackIsEmpty()
{
    QCOMPARE(LogViewer::statusMessageForLogs(QString(), QString(), QString()),
             QStringLiteral("Logs for the active connection will appear here."));
}

void LogViewerLogicTest::statusMessageForLogsDescribesAvailableLogs()
{
    QCOMPARE(LogViewer::statusMessageForLogs(QStringLiteral("GET /health"), QStringLiteral("warn: upstream slow")),
             QStringLiteral("Showing both access and error logs for the active connection."));
    QCOMPARE(LogViewer::statusMessageForLogs(QStringLiteral("GET /health"), QString()),
             QStringLiteral("Showing available log output for the active connection."));
}

void LogViewerLogicTest::statusMessageForFilterRestoresBaseStateWhenFilterClears()
{
    const QString baseMessage = QStringLiteral("No logs available yet. Check nginx paths, permissions, or runtime status.");
    QCOMPARE(LogViewer::statusMessageForFilter(QString(), QString(), QString(), baseMessage), baseMessage);
}

void LogViewerLogicTest::statusMessageForFilterReportsNoMatches()
{
    QCOMPARE(LogViewer::statusMessageForFilter(QStringLiteral("error"), QString(), QString(),
                                               QStringLiteral("Showing available log output for the active connection.")),
             QStringLiteral("No log lines matched the filter keyword \"error\"."));
}

QTEST_APPLESS_MAIN(LogViewerLogicTest)

#include "test_log_viewer_logic.moc"
