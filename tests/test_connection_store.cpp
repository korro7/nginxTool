#include "../src/ssh/connection_store.h"

#include <QtTest>
#include <QCoreApplication>
#include <QTemporaryDir>

using namespace nxt;

class ConnectionStoreTest : public QObject {
    Q_OBJECT

private slots:
    void savesAndLoadsCredentials();
};

void ConnectionStoreTest::savesAndLoadsCredentials()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    QCoreApplication::setOrganizationName(QStringLiteral("NginxToolsTest"));
    QCoreApplication::setApplicationName(QStringLiteral("ConnectionStoreTest"));
    qputenv("APPDATA", tempDir.path().toUtf8());
    qputenv("LOCALAPPDATA", tempDir.path().toUtf8());

    SshCredential credential;
    credential.method = SshCredential::Method::PublicKey;
    credential.host = QStringLiteral("10.0.0.1");
    credential.port = 2222;
    credential.username = QStringLiteral("deploy");
    credential.privateKeyPath = QStringLiteral("C:/keys/id_rsa");
    credential.password = QStringLiteral("must-not-be-persisted");
    credential.passphrase = QStringLiteral("must-not-be-persisted");

    QVERIFY(ConnectionStore::save({credential}));
    const QVector<SshCredential> loaded = ConnectionStore::load();
    QCOMPARE(loaded.size(), 1);
    QCOMPARE(loaded.first().host, credential.host);
    QCOMPARE(loaded.first().port, credential.port);
    QCOMPARE(loaded.first().username, credential.username);
    QCOMPARE(loaded.first().privateKeyPath, credential.privateKeyPath);
    QVERIFY(loaded.first().password.isEmpty());
    QVERIFY(loaded.first().passphrase.isEmpty());
}

QTEST_APPLESS_MAIN(ConnectionStoreTest)

#include "test_connection_store.moc"
