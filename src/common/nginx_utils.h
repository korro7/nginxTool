#pragma once

#include <QMap>
#include <QString>
#include <QStringList>

namespace nxt {

struct StubStatusSnapshot {
    int activeConnections = 0;
    int accepts = 0;
    int handled = 0;
    int requests = 0;
    int reading = 0;
    int writing = 0;
    int waiting = 0;
    bool valid = false;
};

class NginxUtils {
public:
    static QString parseNginxVersion(const QString& output);
    static QMap<QString, QString> parseConfigureArguments(const QString& output);
    static StubStatusSnapshot parseStubStatus(const QString& payload);
    static QString describeStubStatusFailure(const QString& payload, const QString& statusPath);
    static QStringList splitServerNames(const QString& value);
    static bool isSafeConfigName(const QString& value);
};

}  // namespace nxt
