#include "config_importer.h"

namespace nxt {

ServerBlock ConfigImporter::fromConfig(const QString& confText)
{
    return ServerBlock::fromConfig(confText);
}

}  // namespace nxt
