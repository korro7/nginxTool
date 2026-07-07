#pragma once

#include <QDataStream>
#include <QMetaType>
#include <QString>

namespace nxt {

struct SshCredential {
    enum class Method {
        Password,
        PublicKey
    };

    Method method = Method::Password;
    QString host;
    int port = 22;
    QString username;
    QString password;
    QString privateKeyPath;
    QString passphrase;
};

bool operator==(const SshCredential& lhs, const SshCredential& rhs);
QDataStream& operator<<(QDataStream& stream, const SshCredential& credential);
QDataStream& operator>>(QDataStream& stream, SshCredential& credential);

}  // namespace nxt

Q_DECLARE_METATYPE(nxt::SshCredential)
