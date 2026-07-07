#include "config_backup.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>

namespace nxt {

namespace {

QString backupPrefix(const QString& filePath)
{
    return QFileInfo(filePath).fileName() + QStringLiteral(".bak.");
}

}

QString ConfigBackup::createBackup(const QString& filePath)
{
    if (!QFileInfo::exists(filePath)) {
        return QString();
    }

    const QString timestamp = QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMddHHmmss"));
    const QString backupPath = filePath + QStringLiteral(".bak.") + timestamp;
    QFile::remove(backupPath);
    if (!QFile::copy(filePath, backupPath)) {
        return QString();
    }
    return backupPath;
}

QStringList ConfigBackup::listBackups(const QString& filePath)
{
    const QFileInfo info(filePath);
    const QDir dir = info.absoluteDir();
    QStringList backups = dir.entryList({backupPrefix(filePath) + QStringLiteral("*")},
                                        QDir::Files | QDir::NoDotAndDotDot,
                                        QDir::Name | QDir::Reversed);
    for (QString& backup : backups) {
        backup = dir.filePath(backup);
    }
    return backups;
}

bool ConfigBackup::restore(const QString& backupPath, const QString& targetPath)
{
    if (!QFileInfo::exists(backupPath)) {
        return false;
    }

    QFile::remove(targetPath);
    return QFile::copy(backupPath, targetPath);
}

void ConfigBackup::cleanup(const QString& filePath, int maxCount)
{
    QStringList backups = listBackups(filePath);
    if (backups.size() <= maxCount) {
        return;
    }

    for (int index = maxCount; index < backups.size(); ++index) {
        QFile::remove(backups.at(index));
    }
}

}  // namespace nxt
