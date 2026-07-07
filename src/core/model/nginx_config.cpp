#include "nginx_config.h"

#include <QDir>
#include <QFile>
#include <QTextStream>

namespace nxt {

bool NginxConfig::writeToDisk(const QString& confDir) const
{
    QDir dir(confDir);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return false;
    }

    for (const UpstreamBlock& upstream : upstreams) {
        QFile file(dir.filePath(upstream.name + QStringLiteral(".upstream.conf")));
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            return false;
        }
        QTextStream stream(&file);
        stream << upstream.toNginxConfig() << '\n';
    }

    for (const ServerBlock& site : sites) {
        QFile file(dir.filePath(site.fileName()));
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            return false;
        }
        QTextStream stream(&file);
        stream << site.toNginxConfig() << '\n';
    }

    return true;
}

QStringList NginxConfig::allFileNames() const
{
    QStringList fileNames;
    for (const UpstreamBlock& upstream : upstreams) {
        fileNames << upstream.name + QStringLiteral(".upstream.conf");
    }
    for (const ServerBlock& site : sites) {
        fileNames << site.fileName();
    }
    return fileNames;
}

}  // namespace nxt
