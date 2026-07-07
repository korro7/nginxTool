#include "location_block.h"

#include <QRegularExpression>
#include <QStringList>

namespace nxt {

namespace {

QString indent(const QStringList& lines)
{
    QStringList indented;
    indented.reserve(lines.size());
    for (const QString& line : lines) {
        indented.append(QStringLiteral("    ") + line);
    }
    return indented.join('\n');
}

}

QString LocationBlock::toNginxConfig() const
{
    QStringList directives;
    switch (type) {
    case Type::ReverseProxy:
        directives << QStringLiteral("proxy_pass %1;").arg(proxyPass);
        directives << QStringLiteral("proxy_connect_timeout %1s;").arg(connectTimeout);
        if (websocket) {
            directives << QStringLiteral("proxy_http_version 1.1;");
            directives << QStringLiteral("proxy_set_header Upgrade $http_upgrade;");
            directives << QStringLiteral("proxy_set_header Connection \"upgrade\";");
        }
        break;
    case Type::StaticFile:
        directives << QStringLiteral("root %1;").arg(root);
        directives << QStringLiteral("index %1;").arg(index);
        if (autoindex) {
            directives << QStringLiteral("autoindex on;");
        }
        break;
    case Type::Redirect:
        directives << QStringLiteral("return %1 %2;").arg(redirectCode).arg(redirectTarget);
        break;
    case Type::UpstreamRef:
        directives << QStringLiteral("proxy_pass http://%1;").arg(upstreamName);
        break;
    case Type::Custom:
        directives << customDirectives;
        break;
    }

    const QString modifierPart = matchModifier.isEmpty() ? QString() : matchModifier + QLatin1Char(' ');
    return QStringLiteral("location %1%2 {\n%3\n}")
        .arg(modifierPart, path, indent(directives));
}

LocationBlock LocationBlock::fromConfig(const QString& text)
{
    LocationBlock location;

    const QRegularExpression locationRegex(QStringLiteral(R"(location\s+((?:(=|~\*|~|\^~)\s+)?([^\s{]+)))"));
    const auto locationMatch = locationRegex.match(text);
    if (locationMatch.hasMatch()) {
        location.matchModifier = locationMatch.captured(2).trimmed();
        location.path = locationMatch.captured(3).trimmed();
    }

    const QRegularExpression proxyRegex(QStringLiteral(R"(proxy_pass\s+([^;]+);)"));
    const auto proxyMatch = proxyRegex.match(text);
    if (proxyMatch.hasMatch()) {
        location.proxyPass = proxyMatch.captured(1).trimmed();
        if (location.proxyPass.startsWith(QStringLiteral("http://"))) {
            location.type = Type::ReverseProxy;
        }
    }

    const QRegularExpression rootRegex(QStringLiteral(R"(root\s+([^;]+);)"));
    const auto rootMatch = rootRegex.match(text);
    if (rootMatch.hasMatch()) {
        location.type = Type::StaticFile;
        location.root = rootMatch.captured(1).trimmed();
    }

    const QRegularExpression returnRegex(QStringLiteral(R"(return\s+(\d+)\s+([^;]+);)"));
    const auto returnMatch = returnRegex.match(text);
    if (returnMatch.hasMatch()) {
        location.type = Type::Redirect;
        location.redirectCode = returnMatch.captured(1).toInt();
        location.redirectTarget = returnMatch.captured(2).trimmed();
    }

    return location;
}

}  // namespace nxt
