#pragma once

#include "ssh_connection.h"

#include <QObject>

QT_BEGIN_NAMESPACE
class QTimer;
QT_END_NAMESPACE

namespace nxt {

class SshSessionManager : public QObject {
    Q_OBJECT
public:
    explicit SshSessionManager(QObject* parent = nullptr);

    bool connectToHost(const SshCredential& credential);
    void disconnectFromHost();
    bool isConnected() const;
    SshConnection* connection() const;
    QString lastError() const;

signals:
    void connected();
    void disconnected();
    void keepAliveFailed(const QString& error);

private:
    void keepAlive();

    SshConnection* m_connection = nullptr;
    QTimer* m_keepAliveTimer = nullptr;
};

}  // namespace nxt
