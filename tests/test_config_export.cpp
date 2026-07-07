#include "../src/core/backup/config_export.h"

#include <QtTest>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>

using namespace nxt;

class ConfigExportTest : public QObject {
    Q_OBJECT

private slots:
    void exportsAndImportsArchive();
    void rejectsUnsafeArchiveEntryPaths();
};

void ConfigExportTest::exportsAndImportsArchive()
{
    QTemporaryDir sourceDir;
    QTemporaryDir targetDir;
    QVERIFY(sourceDir.isValid());
    QVERIFY(targetDir.isValid());

    QFile sourceFile(sourceDir.path() + QStringLiteral("/site.conf"));
    QVERIFY(sourceFile.open(QIODevice::WriteOnly | QIODevice::Text));
    sourceFile.write("server { listen 80; }\n");
    sourceFile.close();

    const QString archivePath = sourceDir.path() + QStringLiteral("/bundle.zip");
    QString error;
    QVERIFY2(ConfigExport::exportToArchive(sourceDir.path(), archivePath, &error), qPrintable(error));
    QVERIFY(QFileInfo::exists(archivePath));

    QVERIFY2(ConfigExport::importFromArchive(archivePath, targetDir.path(), &error), qPrintable(error));
    QVERIFY(QFileInfo::exists(targetDir.path() + QStringLiteral("/site.conf")));
}

void ConfigExportTest::rejectsUnsafeArchiveEntryPaths()
{
    QVERIFY(ConfigExport::isSafeArchiveEntryPath(QStringLiteral("sites/example.conf")));
    QVERIFY(!ConfigExport::isSafeArchiveEntryPath(QStringLiteral("../outside.conf")));
    QVERIFY(!ConfigExport::isSafeArchiveEntryPath(QStringLiteral("sites/../../outside.conf")));
    QVERIFY(!ConfigExport::isSafeArchiveEntryPath(QStringLiteral("C:/outside.conf")));
    QVERIFY(!ConfigExport::isSafeArchiveEntryPath(QStringLiteral("/etc/nginx/nginx.conf")));
}

QTEST_APPLESS_MAIN(ConfigExportTest)

#include "test_config_export.moc"
