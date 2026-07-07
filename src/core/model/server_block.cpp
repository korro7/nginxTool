#include "server_block.h"

#include "../../common/nginx_utils.h"

#include <QRegularExpression>
#include <QStringList>

namespace nxt {

namespace {

QString indentLines(const QStringList& lines)
{
    QStringList indented;
    indented.reserve(lines.size());
    for (const QString& line : lines) {
        indented << QStringLiteral("    ") + line;
    }
    return indented.join('\n');
}

}

QString SslConfig::toNginxConfig() const
{
    if (!enabled) {
        return QString();
    }

    QStringList lines;
    lines << QStringLiteral("ssl_certificate %1;").arg(certificatePath);
    lines << QStringLiteral("ssl_certificate_key %1;").arg(certificateKeyPath);
    if (!protocols.isEmpty()) {
        lines << QStringLiteral("ssl_protocols %1;").arg(protocols.join(' '));
    }
    if (!ciphers.isEmpty()) {
        lines << QStringLiteral("ssl_ciphers %1;").arg(ciphers.join(':'));
    }
    return lines.join('\n');
}

QString ServerBlock::toNginxConfig() const
{
    QStringList lines;
    QString listenLine = QStringLiteral("listen %1").arg(listenPort);
    if (sslEnabled) {
        listenLine += QStringLiteral(" ssl");
    }
    listenLine += QLatin1Char(';');
    lines << listenLine;

    if (!serverNames.isEmpty()) {
        lines << QStringLiteral("server_name %1;").arg(serverNames.join(' '));
    }

    if (sslEnabled) {
        SslConfig effectiveSsl = ssl;
        effectiveSsl.enabled = true;
        const QString sslText = effectiveSsl.toNginxConfig();
        if (!sslText.isEmpty()) {
            lines << sslText.split('\n');
        }
    }

    lines << customDirectives;

    for (const LocationBlock& location : locations) {
        lines << location.toNginxConfig();
    }

    return QStringLiteral("server {\n%1\n}")
        .arg(indentLines(lines));
}

QString ServerBlock::fileName() const
{
    return QStringLiteral("%1.conf").arg(name.isEmpty() ? QStringLiteral("site") : name);
}

ServerBlock ServerBlock::fromConfig(const QString& confText)
{
    ServerBlock block;

    const QRegularExpression listenRegex(QStringLiteral(R"(listen\s+(\d+))"));
    const auto listenMatch = listenRegex.match(confText);
    if (listenMatch.hasMatch()) {
        block.listenPort = listenMatch.captured(1).toInt();
    }

    const QRegularExpression nameRegex(QStringLiteral(R"(server_name\s+([^;]+);)"));
    const auto nameMatch = nameRegex.match(confText);
    if (nameMatch.hasMatch()) {
        block.serverNames = NginxUtils::splitServerNames(nameMatch.captured(1));
        if (!block.serverNames.isEmpty()) {
            block.name = block.serverNames.first();
        }
    }

    block.sslEnabled = confText.contains(QStringLiteral(" ssl;")) ||
                       confText.contains(QStringLiteral("listen 443 ssl"));

    const QRegularExpression locationRegex(QStringLiteral(R"(location\s+[^{]+\{[^}]*\})"),
                                           QRegularExpression::DotMatchesEverythingOption);
    auto iterator = locationRegex.globalMatch(confText);
    while (iterator.hasNext()) {
        block.locations.append(LocationBlock::fromConfig(iterator.next().captured(0)));
    }

    return block;
}

}  // namespace nxt
