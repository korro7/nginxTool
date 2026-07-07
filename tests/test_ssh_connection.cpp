#include "../src/ssh/ssh_connection.h"

#include <QtTest>
#include <QTemporaryDir>
#include <QFile>

using namespace nxt;

class SshConnectionTest : public QObject {
    Q_OBJECT

private slots:
    void validatesCredentials();
    void buildsBaseArguments();
    void quotesRemoteShellArguments();
};

void SshConnectionTest::validatesCredentials()
{
    SshCredential credential;
    credential.method = SshCredential::Method::PublicKey;
    credential.port = 2222;

    QCOMPARE(
        SshConnection::validateCredentialForShellSsh(credential, true),
        QStringLiteral("Remote host and username are required."));

    credential.host = QStringLiteral("10.0.0.1");
    credential.username = QStringLiteral("deploy");
    QCOMPARE(
        SshConnection::validateCredentialForShellSsh(credential, false),
        QStringLiteral("The ssh executable is not available on PATH."));

    credential.method = SshCredential::Method::Password;
    QCOMPARE(
        SshConnection::validateCredentialForShellSsh(credential, true),
        QStringLiteral("Password authentication is not supported by the current shell-based SSH implementation. Use a public key connection."));

    credential.method = SshCredential::Method::PublicKey;
    QCOMPARE(
        SshConnection::validateCredentialForShellSsh(credential, true),
        QStringLiteral("The selected private key file does not exist."));

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    const QString keyPath = tempDir.path() + QStringLiteral("/id_test_key");
    QFile keyFile(keyPath);
    QVERIFY(keyFile.open(QIODevice::WriteOnly | QIODevice::Text));
    keyFile.write("dummy");
    keyFile.close();

    credential.privateKeyPath = keyPath;
    QCOMPARE(SshConnection::validateCredentialForShellSsh(credential, true), QString());

    credential.host = QStringLiteral("host;touch-pwned");
    QCOMPARE(
        SshConnection::validateCredentialForShellSsh(credential, true),
        QStringLiteral("Remote host or username contains unsupported characters."));
}

void SshConnectionTest::buildsBaseArguments()
{
    SshCredential credential;
    credential.port = 2022;
    credential.privateKeyPath = QStringLiteral("C:/keys/id_rsa");

    const QStringList batchArguments = SshConnection::buildBaseArgumentsForCredential(credential, true);
    QStringList expectedBatchArguments;
    expectedBatchArguments
        << QStringLiteral("-p")
        << QStringLiteral("2022")
        << QStringLiteral("-o")
        << QStringLiteral("BatchMode=yes")
        << QStringLiteral("-o")
        << QStringLiteral("StrictHostKeyChecking=accept-new")
        << QStringLiteral("-o")
        << QStringLiteral("ConnectTimeout=5")
        << QStringLiteral("-i")
        << QStringLiteral("C:/keys/id_rsa");
    QCOMPARE(batchArguments, expectedBatchArguments);

    const QStringList interactiveArguments = SshConnection::buildBaseArgumentsForCredential(credential, false);
    QVERIFY(!interactiveArguments.contains(QStringLiteral("BatchMode=yes")));
    QVERIFY(interactiveArguments.contains(QStringLiteral("StrictHostKeyChecking=accept-new")));
    QVERIFY(interactiveArguments.contains(QStringLiteral("ConnectTimeout=5")));
}

void SshConnectionTest::quotesRemoteShellArguments()
{
    QCOMPARE(SshConnection::quotePosixShellArgument(QStringLiteral("/etc/nginx/conf.d/site.conf")),
             QStringLiteral("'/etc/nginx/conf.d/site.conf'"));
    QCOMPARE(SshConnection::quotePosixShellArgument(QStringLiteral("/tmp/a'b;rm -rf /")),
             QStringLiteral("'/tmp/a'\"'\"'b;rm -rf /'"));
}

QTEST_APPLESS_MAIN(SshConnectionTest)

#include "test_ssh_connection.moc"
