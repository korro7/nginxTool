#pragma once

#include "nginx_config.h"

namespace nxt {

class ConfigRepository {
public:
    static NginxConfig loadFromDirectory(const QString& confDir);
    static bool writeSite(const QString& confDir, const ServerBlock& site);
    static bool writeUpstream(const QString& confDir, const UpstreamBlock& upstream);
    static QString resolveWritableConfigDir(const QString& preferredDir);
};

}  // namespace nxt
