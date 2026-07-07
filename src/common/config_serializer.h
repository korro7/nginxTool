#pragma once

#include "../core/model/location_block.h"
#include "../core/model/server_block.h"
#include "../core/model/upstream_block.h"

#include <QString>

namespace nxt {

class ConfigSerializer {
public:
    static QString serialize(const LocationBlock& location)
    {
        return location.toNginxConfig();
    }

    static QString serialize(const ServerBlock& server)
    {
        return server.toNginxConfig();
    }

    static QString serialize(const UpstreamBlock& upstream)
    {
        return upstream.toNginxConfig();
    }
};

}  // namespace nxt
