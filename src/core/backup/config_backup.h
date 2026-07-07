#pragma once

#include <QString>
#include <QStringList>

namespace nxt {

class ConfigBackup {
public:
    static QString createBackup(const QString& filePath);
    static QStringList listBackups(const QString& filePath);
    static bool restore(const QString& backupPath, const QString& targetPath);
    static void cleanup(const QString& filePath, int maxCount = 20);
};

}  // namespace nxt
