#include "ssh_connection.h"

#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>

namespace nxt {

SshConnection::SshConnection(QObject* parent)
    : QObject(parent)
{
}

QString SshConnection::validateCredentialForShellSsh(const SshCredential& credential, bool sshAvailable)
{
    if (credential.host.isEmpty() || credential.username.isEmpty()) {
        return QStringLiteral("Remote host and username are required.");
    }

    if (!sshAvailable) {
        return QStringLiteral("The ssh executable is not available on PATH.");
    }

    static const QRegularExpression safeHost(QStringLiteral(R"(^[A-Za-z0-9.:\[\]-]+$)"));
    static const QRegularExpression safeUsername(QStringLiteral(R"(^[A-Za-z0-9._-]+$)"));
    if (!safeHost.match(credential.host).hasMatch() ||
        !safeUsername.match(credential.username).hasMatch()) {
        return QStringLiteral("Remote host or username contains unsupported characters.");
    }

    if (credential.port < 1 || credential.port > 65535) {
        return QStringLiteral("Remote port must be between 1 and 65535.");
    }

    if (credential.method == SshCredential::Method::Password) {
        return QStringLiteral("Password authentication is not supported by the current shell-based SSH implementation. Use a public key connection.");
    }

    if (credential.privateKeyPath.isEmpty() || !QFileInfo(credential.privateKeyPath).isFile()) {
        return QStringLiteral("The selected private key file does not exist.");
    }

    return QString();
}

QString SshConnection::quotePosixShellArgument(const QString& value)
{
    QString escaped = value;
    escaped.replace(QLatin1Char('\''), QStringLiteral("'\"'\"'"));
    return QLatin1Char('\'') + escaped + QLatin1Char('\'');
}

QStringList SshConnection::buildBaseArgumentsForCredential(const SshCredential& credential, bool batchMode)
{
    QStringList arguments;
    arguments << QStringLiteral("-p") << QString::number(credential.port);
    if (batchMode) {
        arguments << QStringLiteral("-o") << QStringLiteral("BatchMode=yes");
    }
    arguments << QStringLiteral("-o") << QStringLiteral("StrictHostKeyChecking=accept-new")
              << QStringLiteral("-o") << QStringLiteral("ConnectTimeout=5");
    if (!credential.privateKeyPath.isEmpty()) {
        arguments << QStringLiteral("-i") << credential.privateKeyPath;
    }
    return arguments;
}

bool SshConnection::connectToHost(const SshCredential& credential)
{
    m_lastError.clear();
    m_credential = credential;

    m_lastError = validateCredentialForShellSsh(
        credential,
        !QStandardPaths::findExecutable(QStringLiteral("ssh")).isEmpty());
    if (!m_lastError.isEmpty()) {
        m_connected = false;
        return false;
    }

    QProcess process;
    QStringList arguments = buildBaseArguments(true);
    arguments << QStringLiteral("%1@%2").arg(credential.username, credential.host)
              << QStringLiteral("echo connected");
    process.start(QStringLiteral("ssh"), arguments);
    if (!process.waitForFinished(8000)) {
        m_lastError = process.errorString();
        m_connected = false;
        return false;
    }

    if (process.exitCode() != 0) {
        const QString output = QString::fromUtf8(process.readAllStandardOutput()) +
                               QString::fromUtf8(process.readAllStandardError());
        m_lastError = output.simplified().isEmpty()
            ? QStringLiteral("Failed to establish the SSH connection.")
            : output.simplified();
        m_connected = false;
        return false;
    }

    m_connected = true;
    emit connected();
    return true;
}

void SshConnection::disconnectFromHost()
{
    if (!m_connected) {
        return;
    }
    m_connected = false;
    m_lastError.clear();
    emit disconnected();
}

bool SshConnection::isConnected() const
{
    return m_connected;
}

void SshConnection::executeCommand(const QString& command, int timeoutMs)
{
    if (!m_connected) {
        const QString errorText = m_lastError.isEmpty()
            ? QStringLiteral("SSH connection is not established")
            : m_lastError;
        emit commandError(errorText);
        return;
    }

    QProcess process;
    QStringList arguments = buildBaseArguments(true);
    arguments << QStringLiteral("%1@%2").arg(m_credential.username, m_credential.host)
              << command;
    process.start(QStringLiteral("ssh"), arguments);
    if (!process.waitForFinished(timeoutMs)) {
        m_lastError = process.errorString();
        emit commandError(m_lastError);
        return;
    }

    const QString output = QString::fromUtf8(process.readAllStandardOutput()) +
                           QString::fromUtf8(process.readAllStandardError());
    if (process.exitCode() != 0) {
        m_lastError = output.simplified().isEmpty() ? QStringLiteral("Remote command execution failed.") : output.simplified();
        emit commandError(m_lastError);
        return;
    }

    m_lastError.clear();
    emit commandFinished(output, process.exitCode());
}

SshCredential SshConnection::credential() const
{
    return m_credential;
}

QString SshConnection::lastError() const
{
    return m_lastError;
}

QStringList SshConnection::buildBaseArguments(bool batchMode) const
{
    return buildBaseArgumentsForCredential(m_credential, batchMode);
}

}  // namespace nxt
