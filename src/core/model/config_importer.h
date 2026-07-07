#pragma once

#include "server_block.h"

namespace nxt {

class ConfigImporter {
public:
    static ServerBlock fromConfig(const QString& confText);
};

}  // namespace nxt
