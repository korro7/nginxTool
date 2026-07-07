#include "../src/core/model/nginx_paths.h"

#include <QtTest>

using namespace nxt;

class NginxPathsTest : public QObject {
    Q_OBJECT

private slots:
    void detectsFromVersionOutput();
};

void NginxPathsTest::detectsFromVersionOutput()
{
    const QString output =
        QStringLiteral("nginx version: nginx/1.26.1\n"
                       "configure arguments: --prefix=/usr/local/nginx "
                       "--conf-path=/usr/local/nginx/conf/nginx.conf "
                       "--error-log-path=/var/log/nginx/error.log "
                       "--http-log-path=/var/log/nginx/access.log "
                       "--pid-path=/run/nginx.pid");

    const NginxPaths paths = NginxPaths::detect(QStringLiteral("nginx"), output);
    QCOMPARE(paths.prefixPath, QStringLiteral("/usr/local/nginx"));
    QCOMPARE(paths.confPath, QStringLiteral("/usr/local/nginx/conf/nginx.conf"));
    QCOMPARE(paths.confDir, QStringLiteral("/usr/local/nginx/conf"));
    QCOMPARE(paths.errorLogPath, QStringLiteral("/var/log/nginx/error.log"));
    QCOMPARE(paths.accessLogPath, QStringLiteral("/var/log/nginx/access.log"));
    QCOMPARE(paths.pidPath, QStringLiteral("/run/nginx.pid"));
}

QTEST_APPLESS_MAIN(NginxPathsTest)

#include "test_nginx_paths.moc"
