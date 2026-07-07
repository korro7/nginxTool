#pragma once

#include "monitor_history.h"

#include <QDateTime>
#include <QObject>

QT_BEGIN_NAMESPACE
class QNetworkAccessManager;
class QNetworkReply;
class QTimer;
QT_END_NAMESPACE

namespace nxt {

struct NginxStatus {
    enum class ProcessState {
        Running,
        Stopped,
        Unknown
    };

    int activeConnections = 0;
    int accepts = 0;
    int handled = 0;
    int requests = 0;
    ProcessState state = ProcessState::Unknown;
    QDateTime timestamp;

    double qps(const NginxStatus& previous) const;
};

class StatusPoller : public QObject {
    Q_OBJECT
public:
    explicit StatusPoller(QObject* parent = nullptr);
    ~StatusPoller() override;

    void setStatusUrl(const QString& url);
    QString statusUrl() const;

    void start(int intervalMs = 3000);
    void stop();
    bool isRunning() const;

    void setHistoryDatabasePath(const QString& databasePath);
    QString historyDatabasePath() const;

signals:
    void statusUpdated(const nxt::NginxStatus& status);
    void statusError(const QString& error);

private:
    void pollOnce();
    void handleReply(QNetworkReply* reply);

    QString m_statusUrl = QStringLiteral("http://127.0.0.1/nginx_status");
    QTimer* m_timer = nullptr;
    QNetworkAccessManager* m_networkManager = nullptr;
    MonitorHistory* m_history = nullptr;
    NginxStatus m_lastStatus;
};

}  // namespace nxt
