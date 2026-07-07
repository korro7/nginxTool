#include "monitor_history.h"

#include <QDir>
#include <QFileInfo>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QUuid>

namespace nxt {

MonitorHistory::MonitorHistory(const QString& databasePath)
    : m_databasePath(databasePath.isEmpty()
          ? QDir::current().filePath(QStringLiteral("runtime-data/monitor-history.sqlite"))
          : databasePath)
    , m_connectionName(QStringLiteral("monitor-history-%1").arg(QUuid::createUuid().toString(QUuid::WithoutBraces)))
{
}

MonitorHistory::~MonitorHistory()
{
    if (QSqlDatabase::contains(m_connectionName)) {
        QSqlDatabase::removeDatabase(m_connectionName);
    }
}

bool MonitorHistory::initialize()
{
    QDir().mkpath(QFileInfo(m_databasePath).absolutePath());
    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    db.setDatabaseName(m_databasePath);
    if (!db.open()) {
        return false;
    }

    QSqlQuery query(db);
    return query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS nginx_status ("
        "timestamp TEXT NOT NULL,"
        "active_connections INTEGER NOT NULL,"
        "accepts INTEGER NOT NULL,"
        "handled INTEGER NOT NULL,"
        "requests INTEGER NOT NULL)"));
}

bool MonitorHistory::insert(const MonitorRecord& record)
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    if (!db.isOpen() && !const_cast<MonitorHistory*>(this)->initialize()) {
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "INSERT INTO nginx_status (timestamp, active_connections, accepts, handled, requests) "
        "VALUES (?, ?, ?, ?, ?)"));
    query.addBindValue(record.timestamp.toUTC().toString(Qt::ISODate));
    query.addBindValue(record.activeConnections);
    query.addBindValue(record.accepts);
    query.addBindValue(record.handled);
    query.addBindValue(record.requests);
    return query.exec();
}

QVector<MonitorRecord> MonitorHistory::queryRange(const QDateTime& from, const QDateTime& to) const
{
    QVector<MonitorRecord> records;
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    if (!db.isOpen()) {
        return records;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "SELECT timestamp, active_connections, accepts, handled, requests "
        "FROM nginx_status WHERE timestamp >= ? AND timestamp <= ? ORDER BY timestamp ASC"));
    query.addBindValue(from.toUTC().toString(Qt::ISODate));
    query.addBindValue(to.toUTC().toString(Qt::ISODate));
    if (!query.exec()) {
        return records;
    }

    while (query.next()) {
        MonitorRecord record;
        record.timestamp = QDateTime::fromString(query.value(0).toString(), Qt::ISODate);
        record.timestamp.setTimeSpec(Qt::UTC);
        record.activeConnections = query.value(1).toInt();
        record.accepts = query.value(2).toInt();
        record.handled = query.value(3).toInt();
        record.requests = query.value(4).toInt();
        records.append(record);
    }

    return records;
}

QString MonitorHistory::databasePath() const
{
    return m_databasePath;
}

QString MonitorHistory::connectionName() const
{
    return m_connectionName;
}

}  // namespace nxt
