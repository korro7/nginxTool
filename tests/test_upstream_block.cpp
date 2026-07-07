#include "../src/core/model/upstream_block.h"

#include <QtTest>

using namespace nxt;

class UpstreamBlockTest : public QObject {
    Q_OBJECT

private slots:
    void serializesUpstreamBlock();
};

void UpstreamBlockTest::serializesUpstreamBlock()
{
    UpstreamBlock block;
    block.name = QStringLiteral("backend_pool");
    block.algorithm = QStringLiteral("least_conn");

    UpstreamServer primary;
    primary.address = QStringLiteral("10.0.0.1:8080");
    primary.weight = 2;
    block.servers.append(primary);

    UpstreamServer backup;
    backup.address = QStringLiteral("10.0.0.2:8080");
    backup.state = UpstreamServer::State::Backup;
    block.servers.append(backup);

    const QString text = block.toNginxConfig();
    QVERIFY(text.contains(QStringLiteral("upstream backend_pool")));
    QVERIFY(text.contains(QStringLiteral("least_conn;")));
    QVERIFY(text.contains(QStringLiteral("server 10.0.0.1:8080 weight=2")));
    QVERIFY(text.contains(QStringLiteral("backup")));
}

QTEST_APPLESS_MAIN(UpstreamBlockTest)

#include "test_upstream_block.moc"
