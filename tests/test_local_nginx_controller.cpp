#include "../src/core/controller/local_nginx_controller.h"

#include <QFileInfo>
#include <QTemporaryDir>
#include <QtTest>

using namespace nxt;

class LocalNginxControllerTest : public QObject {
    Q_OBJECT

private slots:
    void writesAndRemovesFile();
    void reportsMissingExecutableFailures();
};

void LocalNginxControllerTest::writesAndRemovesFile()
{
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    LocalNginxController controller(QStringLiteral("missing-nginx-binary"));
    const QString filePath = tempDir.filePath(QStringLiteral("sample.conf"));
    const QString content = QStringLiteral("server { listen 8080; }\n");

    QVERIFY(controller.writeFile(filePath, content));
    QVERIFY(controller.fileExists(filePath));
    QCOMPARE(controller.readFile(filePath), content);

    QVERIFY(controller.removeFile(filePath));
    QVERIFY(!QFileInfo::exists(filePath));
}

void LocalNginxControllerTest::reportsMissingExecutableFailures()
{
    LocalNginxController controller(QStringLiteral("missing-nginx-binary-for-test"));
    QVERIFY(!controller.start());
    QVERIFY(!controller.reload());
}

QTEST_APPLESS_MAIN(LocalNginxControllerTest)

#include "test_local_nginx_controller.moc"
