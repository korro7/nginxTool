#pragma once

#include <QString>

namespace nxt {

class PlatformUtils {
public:
    static bool isWindows();
    static bool isLinux();
    static QString defaultShell();
    static QString userHomePath();
};

}  // namespace nxt
