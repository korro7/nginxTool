#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

#include "server_block.h"
#include "upstream_block.h"

namespace nxt {

struct NginxConfig {
    QVector<ServerBlock> sites;
    QVector<UpstreamBlock> upstreams;

    bool writeToDisk(const QString& confDir) const;
    QStringList allFileNames() const;
};

}  // namespace nxt
