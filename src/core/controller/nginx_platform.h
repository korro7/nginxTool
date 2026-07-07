#pragma once

namespace nxt {

enum class Platform {
    Unknown,
    LinuxSystemd,
    LinuxInitd,
    WindowsService,
    WindowsStandalone
};

class NginxPlatform {
public:
    static Platform detect();
    static bool hasSystemctl();
    static bool isNginxService();
};

}  // namespace nxt
