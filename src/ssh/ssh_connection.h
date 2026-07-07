#pragma once

#include "ssh_credential.h"

#include <QObject>
#include <QStringList>

namespace nxt {

class SshConnection : public QObject {
    Q_OBJECT
public:
    explicit SshConnection(QObject* parent = nullptr);

    static QString validateCredentialForShellSsh(const SshCredential& credential, bool sshAvailable);
    static QStringList buildBaseArgumentsForCredential(const SshCredential& credential, bool batchMode = true);
    static QString quotePosixShellArgument(const QString& value);

    bool connectToHost(const SshCredential& credential);
    void disconnectFromHost();
    bool isConnected() const;
    void executeCommand(const QString& command, int timeoutMs = 10000);
    SshCredential credential() const;
    QString lastError() const;

signals:
    void connected();
    void disconnected();
    void commandFinished(const QString& output, int exitCode);
    void commandError(const QString& error);

private:
    QStringList buildBaseArguments(bool batchMode = true) const;

    bool m_connected = false;
    SshCredential m_credential;
    QString m_lastError;
};

}  // namespace nxt
