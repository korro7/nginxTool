#include "nginx_utils.h"

#include <QCoreApplication>
#include <QRegularExpression>

namespace nxt {

QString NginxUtils::parseNginxVersion(const QString& output)
{
    const QRegularExpression versionRegex(QStringLiteral(R"(nginx\/([^\s]+))"));
    const QRegularExpressionMatch match = versionRegex.match(output);
    return match.hasMatch() ? match.captured(1) : QString();
}

QMap<QString, QString> NginxUtils::parseConfigureArguments(const QString& output)
{
    QMap<QString, QString> arguments;
    const QRegularExpression argRegex(QStringLiteral(R"(--([\w-]+)=([^\s]+))"));
    auto iterator = argRegex.globalMatch(output);
    while (iterator.hasNext()) {
        const auto match = iterator.next();
        arguments.insert(match.captured(1), match.captured(2));
    }
    return arguments;
}

StubStatusSnapshot NginxUtils::parseStubStatus(const QString& payload)
{
    StubStatusSnapshot snapshot;
    const QStringList lines = payload.split('\n', QString::SkipEmptyParts);
    if (lines.size() < 4) {
        return snapshot;
    }

    const QRegularExpression activeRegex(QStringLiteral(R"(Active connections:\s+(\d+))"));
    const auto activeMatch = activeRegex.match(lines.at(0));
    if (!activeMatch.hasMatch()) {
        return snapshot;
    }

    snapshot.activeConnections = activeMatch.captured(1).toInt();

    const QStringList counters = lines.at(2).simplified().split(' ');
    if (counters.size() >= 3) {
        snapshot.accepts = counters.at(0).toInt();
        snapshot.handled = counters.at(1).toInt();
        snapshot.requests = counters.at(2).toInt();
    }

    const QRegularExpression rwRegex(QStringLiteral(R"(Reading:\s+(\d+)\s+Writing:\s+(\d+)\s+Waiting:\s+(\d+))"));
    const auto rwMatch = rwRegex.match(lines.at(3));
    if (rwMatch.hasMatch()) {
        snapshot.reading = rwMatch.captured(1).toInt();
        snapshot.writing = rwMatch.captured(2).toInt();
        snapshot.waiting = rwMatch.captured(3).toInt();
    }

    snapshot.valid = true;
    return snapshot;
}

QString NginxUtils::describeStubStatusFailure(const QString& payload, const QString& statusPath)
{
    auto translate = [](const char* sourceText) {
        return QCoreApplication::translate("nxt::NginxUtils", sourceText);
    };

    const QString trimmed = payload.trimmed();
    if (trimmed.isEmpty()) {
        return translate("Remote stub_status returned no data. Ensure nginx exposes %1 and curl or wget is available on the target host.")
            .arg(statusPath);
    }

    if (trimmed.contains(QStringLiteral("SSH session is not connected"), Qt::CaseInsensitive) ||
        trimmed.contains(QStringLiteral("Remote Disconnected"), Qt::CaseInsensitive) ||
        trimmed.contains(QStringLiteral("Remote Error:"), Qt::CaseInsensitive)) {
        return translate("The remote SSH session is not connected. Reconnect to the target host and try refreshing the monitor again.");
    }

    const bool curlMissing = trimmed.contains(QStringLiteral("curl"), Qt::CaseInsensitive) &&
                             trimmed.contains(QStringLiteral("not found"), Qt::CaseInsensitive);
    const bool wgetMissing = trimmed.contains(QStringLiteral("wget"), Qt::CaseInsensitive) &&
                             trimmed.contains(QStringLiteral("not found"), Qt::CaseInsensitive);
    if (curlMissing && wgetMissing) {
        return translate("Remote stub_status could not be fetched because neither curl nor wget is available on the target host.");
    }

    if (trimmed.contains(QStringLiteral("Connection refused"), Qt::CaseInsensitive)) {
        return translate("The remote stub_status endpoint %1 refused the connection. Ensure nginx is running and exposes the status location.")
            .arg(statusPath);
    }

    if (trimmed.contains(QStringLiteral("404"), Qt::CaseInsensitive) ||
        trimmed.contains(QStringLiteral("Not Found"), Qt::CaseInsensitive)) {
        return translate("The remote stub_status endpoint %1 was not found. Ensure the status location is configured on the target host.")
            .arg(statusPath);
    }

    const QString firstLine = trimmed.split('\n', QString::SkipEmptyParts).value(0).trimmed();
    return firstLine.isEmpty()
        ? translate("Remote stub_status returned unexpected output.")
        : translate("Remote stub_status returned unexpected output: %1").arg(firstLine);
}

QStringList NginxUtils::splitServerNames(const QString& value)
{
    QString normalized = value;
    normalized.replace(',', ' ');
    QStringList names = normalized.split(' ', QString::SkipEmptyParts);
    for (QString& name : names) {
        name = name.trimmed();
    }
    return names;
}

bool NginxUtils::isSafeConfigName(const QString& value)
{
    static const QRegularExpression safeName(
        QStringLiteral(R"(^[A-Za-z0-9][A-Za-z0-9._-]{0,127}$)"));
    return safeName.match(value).hasMatch() && !value.contains(QStringLiteral(".."));
}

}  // namespace nxt
