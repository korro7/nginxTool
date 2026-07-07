#include "ssh_session_manager.h"

#include <QTimer>

namespace nxt {

SshSessionManager::SshSessionManager(QObject* parent)
    : QObject(parent)
    , m_connection(new SshConnection(this))
    , m_keepAliveTimer(new QTimer(this))
{
    m_keepAliveTimer->setInterval(30000);
    connect(m_keepAliveTimer, &QTimer::timeout, this, &SshSessionManager::keepAlive);
    connect(m_connection, &SshConnection::connected, this, &SshSessionManager::connected);
    connect(m_connection, &SshConnection::disconnected, this, &SshSessionManager::disconnected);
    connect(m_connection, &SshConnection::commandError, this, &SshSessionManager::keepAliveFailed);
}

bool SshSessionManager::connectToHost(const SshCredential& credential)
{
    const bool connectedNow = m_connection->connectToHost(credential);
    if (connectedNow) {
        m_keepAliveTimer->start();
    }
    return connectedNow;
}

void SshSessionManager::disconnectFromHost()
{
    m_keepAliveTimer->stop();
    m_connection->disconnectFromHost();
}

bool SshSessionManager::isConnected() const
{
    return m_connection->isConnected();
}

SshConnection* SshSessionManager::connection() const
{
    return m_connection;
}

QString SshSessionManager::lastError() const
{
    return m_connection ? m_connection->lastError() : QString();
}

void SshSessionManager::keepAlive()
{
    if (!m_connection->isConnected()) {
        return;
    }
    m_connection->executeCommand(QStringLiteral("echo alive"), 5000);
}

}  // namespace nxt
