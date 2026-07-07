#pragma once

#include <QString>

namespace nxt {

struct NginxPaths {
    QString prefixPath;
    QString confPath;
    QString confDir;
    QString errorLogPath;
    QString accessLogPath;
    QString pidPath;
    QString nginxBin;

    static NginxPaths detect(const QString& nginxBin, const QString& versionOutput = QString());
};

}  // namespace nxt
