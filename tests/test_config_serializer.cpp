#include "../src/common/config_serializer.h"

#include <QtTest>

using namespace nxt;

class ConfigSerializerTest : public QObject {
    Q_OBJECT

private slots:
    void serializesServerBlock();
    void serializesUpstreamBlock();
};

void ConfigSerializerTest::serializesServerBlock()
{
    ServerBlock block;
    block.name = QStringLiteral("serializer-site");
    block.serverNames = QStringList{QStringLiteral("serializer.local")};

    const QString serialized = ConfigSerializer::serialize(block);
    QVERIFY(serialized.contains(QStringLiteral("server {")));
    QVERIFY(serialized.contains(QStringLiteral("server_name serializer.local;")));
}

void ConfigSerializerTest::serializesUpstreamBlock()
{
    UpstreamBlock upstream;
    upstream.name = QStringLiteral("serializer_upstream");
    upstream.algorithm = QStringLiteral("least_conn");
    UpstreamServer server;
    server.address = QStringLiteral("127.0.0.1:9000");
    server.weight = 2;
    upstream.servers.append(server);

    const QString serialized = ConfigSerializer::serialize(upstream);
    QVERIFY(serialized.contains(QStringLiteral("upstream serializer_upstream")));
    QVERIFY(serialized.contains(QStringLiteral("least_conn;")));
    QVERIFY(serialized.contains(QStringLiteral("server 127.0.0.1:9000 weight=2")));
}

QTEST_APPLESS_MAIN(ConfigSerializerTest)

#include "test_config_serializer.moc"
