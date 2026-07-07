#pragma once

#include <QDateTime>
#include <QString>
#include <QVector>

namespace nxt {

struct MonitorRecord {
    QDateTime timestamp;
    int activeConnections = 0;
    int accepts = 0;
    int handled = 0;
    int requests = 0;
};

class MonitorHistory {
public:
    explicit MonitorHistory(const QString& databasePath = QString());
    ~MonitorHistory();

    bool initialize();
    bool insert(const MonitorRecord& record);
    QVector<MonitorRecord> queryRange(const QDateTime& from, const QDateTime& to) const;
    QString databasePath() const;

private:
    QString connectionName() const;

    QString m_databasePath;
    QString m_connectionName;
};

}  // namespace nxt
