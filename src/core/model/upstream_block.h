#pragma once

#include <QVector>
#include <QString>

namespace nxt {

struct UpstreamServer {
    enum class State {
        Active,
        Backup,
        Down
    };

    QString address;
    int weight = 1;
    int maxFails = 1;
    int failTimeout = 10;
    State state = State::Active;
};

struct UpstreamBlock {
    QString name;
    QString algorithm;
    QVector<UpstreamServer> servers;

    QString toNginxConfig() const;
};

}  // namespace nxt
