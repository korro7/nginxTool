#include "nginx_paths.h"

#include "../../common/nginx_utils.h"

#include <QDir>
#include <QFileInfo>

namespace nxt {

namespace {

QString parentDirectory(const QString& path)
{
    if (path.isEmpty()) {
        return QString();
    }

    if (path.startsWith(QLatin1Char('/'))) {
        const int slashIndex = path.lastIndexOf(QLatin1Char('/'));
        if (slashIndex <= 0) {
            return QStringLiteral("/");
        }
        return path.left(slashIndex);
    }

    return QFileInfo(path).absolutePath();
}

}

NginxPaths NginxPaths::detect(const QString& nginxBin, const QString& versionOutput)
{
    NginxPaths paths;
    paths.nginxBin = nginxBin;

    const auto args = NginxUtils::parseConfigureArguments(versionOutput);
    paths.prefixPath = args.value(QStringLiteral("prefix"));
    paths.confPath = args.value(QStringLiteral("conf-path"));
    paths.errorLogPath = args.value(QStringLiteral("error-log-path"));
    paths.pidPath = args.value(QStringLiteral("pid-path"));
    paths.accessLogPath = args.value(QStringLiteral("http-log-path"));

    if (!paths.confPath.isEmpty()) {
        paths.confDir = parentDirectory(paths.confPath);
    } else if (!paths.prefixPath.isEmpty()) {
        paths.confDir = QDir(paths.prefixPath).filePath(QStringLiteral("conf"));
        paths.confPath = QDir(paths.confDir).filePath(QStringLiteral("nginx.conf"));
    }

    return paths;
}

}  // namespace nxt
