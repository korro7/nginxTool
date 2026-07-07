#pragma once

#include <QString>

namespace nxt {

class ConfigExport {
public:
    static bool exportToArchive(const QString& sourceDir, const QString& archivePath, QString* error = nullptr);
    static bool importFromArchive(const QString& archivePath, const QString& targetDir, QString* error = nullptr);
    static bool isSafeArchiveEntryPath(const QString& entryPath);
};

}  // namespace nxt
