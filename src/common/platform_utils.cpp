#include "platform_utils.h"

#include <QDir>

namespace nxt {

bool PlatformUtils::isWindows()
{
#ifdef Q_OS_WIN
    return true;
#else
    return false;
#endif
}

bool PlatformUtils::isLinux()
{
#ifdef Q_OS_LINUX
    return true;
#else
    return false;
#endif
}

QString PlatformUtils::defaultShell()
{
    if (isWindows()) {
        return QStringLiteral("powershell");
    }
    return QStringLiteral("/bin/sh");
}

QString PlatformUtils::userHomePath()
{
    return QDir::homePath();
}

}  // namespace nxt
