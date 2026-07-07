#include "config_repository.h"

#include "../../common/constants.h"
#include "../../common/nginx_utils.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

namespace nxt {

namespace {

UpstreamBlock parseUpstreamBlock(const QString& content, const QString& fallbackName)
{
    UpstreamBlock upstream;
    upstream.name = fallbackName;

    const QRegularExpression headerRegex(QStringLiteral(R"(upstream\s+([^\s{]+))"));
    const auto headerMatch = headerRegex.match(content);
    if (headerMatch.hasMatch()) {
        upstream.name = headerMatch.captured(1).trimmed();
    }

    if (content.contains(QStringLiteral("least_conn;"))) {
        upstream.algorithm = QStringLiteral("least_conn");
    } else if (content.contains(QStringLiteral("ip_hash;"))) {
        upstream.algorithm = QStringLiteral("ip_hash");
    }

    const QRegularExpression serverRegex(QStringLiteral(R"(server\s+([^;\s]+)([^;]*);)"));
    auto iterator = serverRegex.globalMatch(content);
    while (iterator.hasNext()) {
        const auto match = iterator.next();
        UpstreamServer server;
        server.address = match.captured(1).trimmed();
        const QString options = match.captured(2);

        const QRegularExpression weightRegex(QStringLiteral(R"(weight=(\d+))"));
        const auto weightMatch = weightRegex.match(options);
        if (weightMatch.hasMatch()) {
            server.weight = weightMatch.captured(1).toInt();
        }

        const QRegularExpression failRegex(QStringLiteral(R"(max_fails=(\d+))"));
        const auto failMatch = failRegex.match(options);
        if (failMatch.hasMatch()) {
            server.maxFails = failMatch.captured(1).toInt();
        }

        const QRegularExpression timeoutRegex(QStringLiteral(R"(fail_timeout=(\d+))"));
        const auto timeoutMatch = timeoutRegex.match(options);
        if (timeoutMatch.hasMatch()) {
            server.failTimeout = timeoutMatch.captured(1).toInt();
        }

        if (options.contains(QStringLiteral("backup"))) {
            server.state = UpstreamServer::State::Backup;
        } else if (options.contains(QStringLiteral("down"))) {
            server.state = UpstreamServer::State::Down;
        }

        upstream.servers.append(server);
    }

    return upstream;
}

}

NginxConfig ConfigRepository::loadFromDirectory(const QString& confDir)
{
    NginxConfig config;
    if (confDir.isEmpty()) {
        return config;
    }

    const QDir dir(confDir);
    const QFileInfoList entries = dir.entryInfoList({QStringLiteral("*.conf")},
                                                    QDir::Files | QDir::NoDotAndDotDot,
                                                    QDir::Name);
    for (const QFileInfo& entry : entries) {
        QFile file(entry.absoluteFilePath());
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            continue;
        }

        const QString content = QString::fromUtf8(file.readAll());
        if (content.contains(QStringLiteral("upstream "))) {
            UpstreamBlock upstream = parseUpstreamBlock(content, entry.baseName());
            config.upstreams.append(upstream);
            continue;
        }

        ServerBlock site = ServerBlock::fromConfig(content);
        site.name = entry.baseName();
        config.sites.append(site);
    }

    return config;
}

bool ConfigRepository::writeSite(const QString& confDir, const ServerBlock& site)
{
    if (!NginxUtils::isSafeConfigName(site.name)) {
        return false;
    }

    const QString targetDir = resolveWritableConfigDir(confDir);
    QDir dir(targetDir);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return false;
    }

    QFile file(dir.filePath(site.fileName()));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return false;
    }

    file.write(site.toNginxConfig().toUtf8());
    file.write("\n");
    return true;
}

bool ConfigRepository::writeUpstream(const QString& confDir, const UpstreamBlock& upstream)
{
    if (!NginxUtils::isSafeConfigName(upstream.name)) {
        return false;
    }

    const QString targetDir = resolveWritableConfigDir(confDir);
    QDir dir(targetDir);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return false;
    }

    QFile file(dir.filePath(upstream.name + QStringLiteral(".upstream.conf")));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return false;
    }

    file.write(upstream.toNginxConfig().toUtf8());
    file.write("\n");
    return true;
}

QString ConfigRepository::resolveWritableConfigDir(const QString& preferredDir)
{
    if (!preferredDir.isEmpty()) {
        return preferredDir;
    }

    return QDir::current().filePath(constants::kFallbackConfigDirectory);
}

}  // namespace nxt
