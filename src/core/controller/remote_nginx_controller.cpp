#include "remote_nginx_controller.h"

#include "../../common/constants.h"

#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryFile>

namespace nxt {

RemoteNginxController::RemoteNginxController(const SshCredential& credential, QObject* parent)
    : INginxController(parent)
    , m_credential(credential)
    , m_sessionManager(new SshSessionManager(this))
{
    m_sessionManager->connectToHost(credential);
}

SshCredential RemoteNginxController::credential() const
{
    return m_credential;
}

NginxPaths RemoteNginxController::paths() const
{
    NginxPaths paths;
    paths.nginxBin = QStringLiteral("nginx");
    paths.confDir = QStringLiteral("/etc/nginx/conf.d");
    paths.confPath = QStringLiteral("/etc/nginx/nginx.conf");
    paths.errorLogPath = QStringLiteral("/var/log/nginx/error.log");
    paths.accessLogPath = QStringLiteral("/var/log/nginx/access.log");
    return paths;
}

QString RemoteNginxController::version() const
{
    return executeAndWait(QStringLiteral("nginx -v 2>&1"));
}

QString RemoteNginxController::status() const
{
    if (m_sessionManager->isConnected()) {
        return QStringLiteral("Remote Connected");
    }

    const QString errorText = m_sessionManager->lastError().trimmed();
    return errorText.isEmpty()
        ? QStringLiteral("Remote Disconnected")
        : QStringLiteral("Remote Error: %1").arg(errorText);
}

bool RemoteNginxController::start()
{
    bool success = false;
    executeAndWait(QStringLiteral("nginx"), &success);
    return success;
}

bool RemoteNginxController::stop()
{
    bool success = false;
    executeAndWait(QStringLiteral("nginx -s stop"), &success);
    return success;
}

bool RemoteNginxController::restart()
{
    return stop() && start();
}

bool RemoteNginxController::reload()
{
    bool success = false;
    executeAndWait(QStringLiteral("nginx -s reload"), &success);
    return success;
}

QString RemoteNginxController::testConfig()
{
    return executeAndWait(QStringLiteral("nginx -t 2>&1"));
}

QString RemoteNginxController::fetchStubStatus() const
{
    const QString statusUrl = QStringLiteral("http://127.0.0.1%1").arg(constants::kDefaultStatusPath);
    return executeAndWait(
        QStringLiteral("(curl -fsS %1 2>/dev/null || wget -qO- %1 2>/dev/null) || true").arg(statusUrl));
}

QString RemoteNginxController::errorLog(int lines) const
{
    return executeAndWait(QStringLiteral("tail -n %1 /var/log/nginx/error.log 2>&1")
                              .arg(qBound(1, lines, 10000)));
}

QString RemoteNginxController::accessLog(int lines) const
{
    return executeAndWait(QStringLiteral("tail -n %1 /var/log/nginx/access.log 2>&1")
                              .arg(qBound(1, lines, 10000)));
}

bool RemoteNginxController::writeFile(const QString& path, const QString& content)
{
    if (!m_sessionManager->isConnected()) {
        m_lastCommandOutput = m_sessionManager->lastError().isEmpty()
            ? QStringLiteral("SSH session is not connected")
            : m_sessionManager->lastError();
        return false;
    }

    if (QStandardPaths::findExecutable(QStringLiteral("scp")).isEmpty()) {
        m_lastCommandOutput = QStringLiteral("The scp executable is not available on PATH.");
        return false;
    }

    if (m_credential.method == SshCredential::Method::Password) {
        m_lastCommandOutput = QStringLiteral("Password authentication is not supported for remote file upload in the current build.");
        return false;
    }

    if (!m_credential.privateKeyPath.isEmpty() && !QFileInfo::exists(m_credential.privateKeyPath)) {
        m_lastCommandOutput = QStringLiteral("The selected private key file does not exist.");
        return false;
    }

    QTemporaryFile tempFile;
    if (!tempFile.open()) {
        m_lastCommandOutput = QStringLiteral("Failed to create a temporary file for upload.");
        return false;
    }
    tempFile.write(content.toUtf8());
    tempFile.flush();

    QProcess process;
    QStringList arguments;
    arguments << QStringLiteral("-P") << QString::number(m_credential.port);
    arguments << QStringLiteral("-o") << QStringLiteral("BatchMode=yes");
    arguments << QStringLiteral("-o") << QStringLiteral("StrictHostKeyChecking=accept-new");
    arguments << QStringLiteral("-o") << QStringLiteral("ConnectTimeout=5");
    if (!m_credential.privateKeyPath.isEmpty()) {
        arguments << QStringLiteral("-i") << m_credential.privateKeyPath;
    }
    arguments << tempFile.fileName();
    const QString remotePath = SshConnection::quotePosixShellArgument(path);
    arguments << QStringLiteral("%1@%2:%3").arg(m_credential.username, m_credential.host, remotePath);
    process.start(QStringLiteral("scp"), arguments);
    if (!process.waitForFinished(15000)) {
        m_lastCommandOutput = process.errorString();
        return false;
    }

    const QString output = QString::fromUtf8(process.readAllStandardOutput()) +
                           QString::fromUtf8(process.readAllStandardError());
    if (process.exitCode() != 0) {
        m_lastCommandOutput = output.simplified().isEmpty()
            ? QStringLiteral("Remote file upload failed.")
            : output.simplified();
        return false;
    }

    m_lastCommandOutput.clear();
    return true;
}

bool RemoteNginxController::removeFile(const QString& path)
{
    bool success = false;
    executeAndWait(QStringLiteral("rm -f -- %1 2>&1")
                       .arg(SshConnection::quotePosixShellArgument(path)),
                   &success);
    return success;
}

QString RemoteNginxController::readFile(const QString& path) const
{
    return executeAndWait(QStringLiteral("cat -- %1 2>&1")
                              .arg(SshConnection::quotePosixShellArgument(path)));
}

QStringList RemoteNginxController::listDir(const QString& path) const
{
    bool success = false;
    const QString output = executeAndWait(QStringLiteral("ls -1 -- %1 2>&1")
                                              .arg(SshConnection::quotePosixShellArgument(path)),
                                          &success);
    return success ? output.split('\n', QString::SkipEmptyParts) : QStringList{};
}

bool RemoteNginxController::fileExists(const QString& path) const
{
    bool success = false;
    const QString output = executeAndWait(QStringLiteral("test -f %1 && echo yes || echo no")
                                              .arg(SshConnection::quotePosixShellArgument(path)),
                                          &success);
    return success && output.contains(QStringLiteral("yes"));
}

QString RemoteNginxController::connectionName() const
{
    return QStringLiteral("%1@%2").arg(m_credential.username, m_credential.host);
}

bool RemoteNginxController::isLocal() const
{
    return false;
}

bool RemoteNginxController::isConnected() const
{
    return m_sessionManager->isConnected();
}

QString RemoteNginxController::executeAndWait(const QString& command, bool* success) const
{
    if (success) {
        *success = false;
    }

    if (!m_sessionManager->isConnected()) {
        const QString errorText = m_sessionManager->lastError().isEmpty()
            ? QStringLiteral("SSH session is not connected")
            : m_sessionManager->lastError();
        m_lastCommandOutput = errorText;
        return errorText;
    }

    QString output;
    auto* connection = m_sessionManager->connection();
    bool commandSuccess = false;
    const QMetaObject::Connection finishedConnection = QObject::connect(
        connection, &SshConnection::commandFinished, connection, [&](const QString& result, int) {
        output = result;
        commandSuccess = true;
    }, Qt::DirectConnection);
    const QMetaObject::Connection errorConnection = QObject::connect(
        connection, &SshConnection::commandError, connection, [&](const QString& error) {
        output = error;
    }, Qt::DirectConnection);
    connection->executeCommand(command, 10000);
    QObject::disconnect(finishedConnection);
    QObject::disconnect(errorConnection);
    if (success) {
        *success = commandSuccess;
    }
    m_lastCommandOutput = output;
    return output;
}

}  // namespace nxt
