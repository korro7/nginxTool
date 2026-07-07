#include "status_poller.h"

#include "../../common/nginx_utils.h"

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>

namespace nxt {

double NginxStatus::qps(const NginxStatus& previous) const
{
    const qint64 deltaMs = previous.timestamp.msecsTo(timestamp);
    if (deltaMs <= 0) {
        return 0.0;
    }
    return static_cast<double>(requests - previous.requests) * 1000.0 / static_cast<double>(deltaMs);
}

StatusPoller::StatusPoller(QObject* parent)
    : QObject(parent)
    , m_timer(new QTimer(this))
    , m_networkManager(new QNetworkAccessManager(this))
    , m_history(new MonitorHistory())
{
    connect(m_timer, &QTimer::timeout, this, &StatusPoller::pollOnce);
}

StatusPoller::~StatusPoller()
{
    delete m_history;
}

void StatusPoller::setStatusUrl(const QString& url)
{
    m_statusUrl = url;
}

QString StatusPoller::statusUrl() const
{
    return m_statusUrl;
}

void StatusPoller::start(int intervalMs)
{
    m_history->initialize();
    m_timer->start(intervalMs);
    pollOnce();
}

void StatusPoller::stop()
{
    m_timer->stop();
}

bool StatusPoller::isRunning() const
{
    return m_timer->isActive();
}

void StatusPoller::setHistoryDatabasePath(const QString& databasePath)
{
    delete m_history;
    m_history = new MonitorHistory(databasePath);
}

QString StatusPoller::historyDatabasePath() const
{
    return m_history->databasePath();
}

void StatusPoller::pollOnce()
{
    QNetworkReply* reply = m_networkManager->get(QNetworkRequest(QUrl(m_statusUrl)));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleReply(reply); });
}

void StatusPoller::handleReply(QNetworkReply* reply)
{
    const QByteArray payload = reply->readAll();
    if (reply->error() != QNetworkReply::NoError) {
        emit statusError(reply->errorString());
        reply->deleteLater();
        return;
    }

    const auto snapshot = NginxUtils::parseStubStatus(QString::fromUtf8(payload));
    if (!snapshot.valid) {
        emit statusError(QStringLiteral("Failed to parse stub_status response"));
        reply->deleteLater();
        return;
    }

    NginxStatus status;
    status.activeConnections = snapshot.activeConnections;
    status.accepts = snapshot.accepts;
    status.handled = snapshot.handled;
    status.requests = snapshot.requests;
    status.state = NginxStatus::ProcessState::Running;
    status.timestamp = QDateTime::currentDateTimeUtc();

    MonitorRecord record;
    record.timestamp = status.timestamp;
    record.activeConnections = status.activeConnections;
    record.accepts = status.accepts;
    record.handled = status.handled;
    record.requests = status.requests;
    m_history->insert(record);

    m_lastStatus = status;
    emit statusUpdated(status);
    reply->deleteLater();
}

}  // namespace nxt
