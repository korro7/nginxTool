#include "../src/core/backup/config_backup.h"

#include <QtTest>
#include <QFile>
#include <QTemporaryDir>

using namespace nxt;

class ConfigBackupTest : public QObject {
    Q_OBJECT

private slots:
    void createsAndRestoresBackup();
};

void ConfigBackupTest::createsAndRestoresBackup()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    const QString targetPath = tempDir.path() + QStringLiteral("/site.conf");
    QFile target(targetPath);
    QVERIFY(target.open(QIODevice::WriteOnly | QIODevice::Text));
    target.write("server { listen 80; }\n");
    target.close();

    const QString backupPath = ConfigBackup::createBackup(targetPath);
    QVERIFY(!backupPath.isEmpty());
    QVERIFY(QFileInfo::exists(backupPath));

    QVERIFY(target.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate));
    target.write("server { listen 81; }\n");
    target.close();

    QVERIFY(ConfigBackup::restore(backupPath, targetPath));

    QFile restored(targetPath);
    QVERIFY(restored.open(QIODevice::ReadOnly | QIODevice::Text));
    QCOMPARE(QString::fromUtf8(restored.readAll()).trimmed(), QStringLiteral("server { listen 80; }"));
}

QTEST_APPLESS_MAIN(ConfigBackupTest)

#include "test_config_backup.moc"
