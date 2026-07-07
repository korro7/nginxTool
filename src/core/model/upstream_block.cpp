#include "upstream_block.h"

#include <QStringList>

namespace nxt {

QString UpstreamBlock::toNginxConfig() const
{
    QStringList lines;
    if (!algorithm.isEmpty()) {
        lines << QStringLiteral("    %1;").arg(algorithm);
    }

    for (const UpstreamServer& server : servers) {
        QStringList options;
        options << QStringLiteral("weight=%1").arg(server.weight);
        options << QStringLiteral("max_fails=%1").arg(server.maxFails);
        options << QStringLiteral("fail_timeout=%1s").arg(server.failTimeout);
        if (server.state == UpstreamServer::State::Backup) {
            options << QStringLiteral("backup");
        } else if (server.state == UpstreamServer::State::Down) {
            options << QStringLiteral("down");
        }
        lines << QStringLiteral("    server %1 %2;").arg(server.address, options.join(' '));
    }

    return QStringLiteral("upstream %1 {\n%2\n}")
        .arg(name, lines.join('\n'));
}

}  // namespace nxt
