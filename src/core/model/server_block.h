#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

#include "location_block.h"

namespace nxt {

struct SslConfig {
    bool enabled = false;
    QString certificatePath;
    QString certificateKeyPath;
    QStringList protocols {QStringLiteral("TLSv1.2"), QStringLiteral("TLSv1.3")};
    QStringList ciphers;

    QString toNginxConfig() const;
};

struct ServerBlock {
    QString name;
    QStringList serverNames;
    int listenPort = 80;
    bool sslEnabled = false;
    SslConfig ssl;
    QVector<LocationBlock> locations;
    QStringList customDirectives;
    bool enabled = true;

    QString toNginxConfig() const;
    QString fileName() const;
    static ServerBlock fromConfig(const QString& confText);
};

}  // namespace nxt
