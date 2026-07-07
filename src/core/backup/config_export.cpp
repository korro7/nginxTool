#include "config_export.h"

#include "../../common/platform_utils.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QUuid>

namespace nxt {

namespace {

bool runArchiveCommand(const QString& program,
                       const QStringList& arguments,
                       const QString& workingDirectory,
                       QString* error)
{
    QProcess process;
    if (!workingDirectory.isEmpty()) {
        process.setWorkingDirectory(workingDirectory);
    }
    process.start(program, arguments);
    if (!process.waitForFinished(30000)) {
        if (error) {
            *error = process.errorString();
        }
        return false;
    }

    if (process.exitCode() != 0) {
        if (error) {
            *error = QString::fromUtf8(process.readAllStandardError());
            if (error->isEmpty()) {
                *error = QString::fromUtf8(process.readAllStandardOutput());
            }
        }
        return false;
    }

    return true;
}

QString quotePowerShellLiteral(QString value)
{
    value.replace(QLatin1Char('\''), QStringLiteral("''"));
    return QLatin1Char('\'') + value + QLatin1Char('\'');
}

bool listArchiveEntries(const QString& archivePath, QStringList* entries, QString* error)
{
    QProcess process;
    if (PlatformUtils::isWindows()) {
        const QString command = QStringLiteral(
            "Add-Type -AssemblyName System.IO.Compression.FileSystem; "
            "$archive=[IO.Compression.ZipFile]::OpenRead(%1); "
            "try {$archive.Entries | ForEach-Object {$_.FullName}} finally {$archive.Dispose()}")
                                    .arg(quotePowerShellLiteral(QDir::toNativeSeparators(archivePath)));
        process.start(QStringLiteral("powershell"),
                      {QStringLiteral("-NoProfile"), QStringLiteral("-Command"), command});
    } else {
        process.start(QStringLiteral("unzip"),
                      {QStringLiteral("-Z1"), archivePath});
    }

    if (!process.waitForFinished(30000) || process.exitCode() != 0) {
        if (error) {
            const QString output = QString::fromUtf8(process.readAllStandardError()).trimmed();
            *error = output.isEmpty() ? process.errorString() : output;
        }
        return false;
    }

    if (entries) {
        *entries = QString::fromUtf8(process.readAllStandardOutput())
                       .split(QRegularExpression(QStringLiteral("[\\r\\n]+")), QString::SkipEmptyParts);
    }
    return true;
}

}

bool ConfigExport::isSafeArchiveEntryPath(const QString& entryPath)
{
    QString normalized = entryPath;
    normalized.replace(QLatin1Char('\\'), QLatin1Char('/'));
    if (normalized.isEmpty() || normalized.startsWith(QLatin1Char('/')) ||
        QRegularExpression(QStringLiteral(R"(^[A-Za-z]:)")).match(normalized).hasMatch()) {
        return false;
    }

    const QStringList segments = normalized.split(QLatin1Char('/'), QString::KeepEmptyParts);
    return !segments.contains(QStringLiteral(".."));
}

bool ConfigExport::exportToArchive(const QString& sourceDir, const QString& archivePath, QString* error)
{
    if (!QFileInfo(sourceDir).isDir()) {
        if (error) {
            *error = QStringLiteral("Source directory does not exist");
        }
        return false;
    }

    if (!QDir().mkpath(QFileInfo(archivePath).absolutePath())) {
        if (error) {
            *error = QStringLiteral("Failed to create archive destination directory");
        }
        return false;
    }
    const QString sourceAbsolute = QFileInfo(sourceDir).absoluteFilePath();
    const QString archiveAbsolute = QFileInfo(archivePath).absoluteFilePath();
    const bool archiveInsideSource = archiveAbsolute.startsWith(sourceAbsolute + QDir::separator());
    const QString actualArchivePath = archiveInsideSource
        ? QDir(QDir::tempPath()).filePath(QStringLiteral("nxt-export-%1.zip").arg(QUuid::createUuid().toString(QUuid::WithoutBraces)))
        : archivePath;
    if (archiveInsideSource) {
        QFile::remove(archivePath);
    }

    if (PlatformUtils::isWindows()) {
        const bool ok = runArchiveCommand(QStringLiteral("powershell"),
                                 {QStringLiteral("-NoProfile"),
                                  QStringLiteral("-Command"),
                                  QStringLiteral("Compress-Archive -Path %1 -DestinationPath %2 -Force")
                                      .arg(quotePowerShellLiteral(QDir::toNativeSeparators(sourceDir + QStringLiteral("\\*"))),
                                           quotePowerShellLiteral(QDir::toNativeSeparators(actualArchivePath)))},
                                 QString(),
                                 error);
        if (!ok) {
            return false;
        }
    } else {
        const bool ok = runArchiveCommand(QStringLiteral("zip"),
                                 {QStringLiteral("-r"), actualArchivePath, QStringLiteral(".")},
                                 sourceDir,
                                 error);
        if (!ok) {
            return false;
        }
    }

    if (archiveInsideSource) {
        if (!QFile::copy(actualArchivePath, archivePath)) {
            if (error) {
                *error = QStringLiteral("Failed to move temporary archive to destination");
            }
            QFile::remove(actualArchivePath);
            return false;
        }
        QFile::remove(actualArchivePath);
    }

    return true;
}

bool ConfigExport::importFromArchive(const QString& archivePath, const QString& targetDir, QString* error)
{
    if (!QFileInfo::exists(archivePath)) {
        if (error) {
            *error = QStringLiteral("Archive file does not exist");
        }
        return false;
    }

    QStringList entries;
    if (!listArchiveEntries(archivePath, &entries, error)) {
        return false;
    }
    for (const QString& entry : entries) {
        if (!isSafeArchiveEntryPath(entry)) {
            if (error) {
                *error = QStringLiteral("Archive contains an unsafe path: %1").arg(entry);
            }
            return false;
        }
    }

    if (!QDir().mkpath(targetDir)) {
        if (error) {
            *error = QStringLiteral("Failed to create archive target directory");
        }
        return false;
    }

    if (PlatformUtils::isWindows()) {
        return runArchiveCommand(QStringLiteral("powershell"),
                                 {QStringLiteral("-NoProfile"),
                                  QStringLiteral("-Command"),
                                  QStringLiteral("Expand-Archive -LiteralPath %1 -DestinationPath %2 -Force")
                                      .arg(quotePowerShellLiteral(QDir::toNativeSeparators(archivePath)),
                                           quotePowerShellLiteral(QDir::toNativeSeparators(targetDir)))},
                                 QString(),
                                 error);
    }

    return runArchiveCommand(QStringLiteral("unzip"),
                             {QStringLiteral("-o"), archivePath, QStringLiteral("-d"), targetDir},
                             QString(),
                             error);
}

}  // namespace nxt
