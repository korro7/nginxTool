#pragma once

#include <QString>
#include <QStringList>

namespace nxt {

struct LocationBlock {
    enum class Type {
        ReverseProxy,
        StaticFile,
        Redirect,
        UpstreamRef,
        Custom
    };

    Type type = Type::ReverseProxy;
    QString matchModifier;
    QString path = QStringLiteral("/");

    QString proxyPass;
    bool websocket = false;
    int connectTimeout = 60;

    QString root;
    QString index = QStringLiteral("index.html");
    bool autoindex = false;

    int redirectCode = 301;
    QString redirectTarget;

    QString upstreamName;
    QStringList customDirectives;

    QString toNginxConfig() const;
    static LocationBlock fromConfig(const QString& text);
};

}  // namespace nxt
