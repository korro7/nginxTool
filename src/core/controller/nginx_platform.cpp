#include "nginx_platform.h"

#include "../../common/platform_utils.h"

#include <QProcess>

namespace nxt {

Platform NginxPlatform::detect()
{
    if (PlatformUtils::isWindows()) {
        return isNginxService() ? Platform::WindowsService : Platform::WindowsStandalone;
    }

    if (PlatformUtils::isLinux()) {
        return hasSystemctl() ? Platform::LinuxSystemd : Platform::LinuxInitd;
    }

    return Platform::Unknown;
}

bool NginxPlatform::hasSystemctl()
{
    QProcess process;
    process.start(QStringLiteral("systemctl"), {QStringLiteral("--version")});
    if (!process.waitForFinished(2000)) {
        return false;
    }
    return process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
}

bool NginxPlatform::isNginxService()
{
    if (!PlatformUtils::isWindows()) {
        return false;
    }

    QProcess process;
    process.start(QStringLiteral("sc"), {QStringLiteral("query"), QStringLiteral("nginx")});
    if (!process.waitForFinished(3000)) {
        return false;
    }
    return process.exitCode() == 0;
}

}  // namespace nxt
