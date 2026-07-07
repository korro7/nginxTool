#pragma once

#include <QString>

namespace nxt::constants {

inline constexpr int kDefaultBackupCount = 20;
inline constexpr int kDefaultMonitorIntervalMs = 3000;
inline constexpr int kDefaultHttpPort = 80;
inline constexpr int kDefaultHttpsPort = 443;

inline const QString kDefaultThemeResource = QStringLiteral(":/styles/theme_dark.qss");
inline const QString kDefaultSiteTemplate = QStringLiteral(":/templates/site_default.conf.tpl");
inline const QString kDefaultUpstreamTemplate = QStringLiteral(":/templates/upstream_default.conf.tpl");
inline const QString kDefaultStatusPath = QStringLiteral("/nginx_status");
inline const QString kFallbackConfigDirectory = QStringLiteral("runtime-conf");
inline const QString kOrganizationName = QStringLiteral("NginxTools");
inline const QString kApplicationName = QStringLiteral("Nginx Config Tool");

}  // namespace nxt::constants
