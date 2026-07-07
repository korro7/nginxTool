#include "ssh_credential.h"

namespace nxt {

bool operator==(const SshCredential& lhs, const SshCredential& rhs)
{
    return lhs.method == rhs.method &&
           lhs.host == rhs.host &&
           lhs.port == rhs.port &&
           lhs.username == rhs.username &&
           lhs.password == rhs.password &&
           lhs.privateKeyPath == rhs.privateKeyPath &&
           lhs.passphrase == rhs.passphrase;
}

QDataStream& operator<<(QDataStream& stream, const SshCredential& credential)
{
    // Keep the legacy field layout, but never persist unsupported secrets in QSettings.
    stream << static_cast<qint32>(credential.method)
           << credential.host
           << credential.port
           << credential.username
           << QString()
           << credential.privateKeyPath
           << QString();
    return stream;
}

QDataStream& operator>>(QDataStream& stream, SshCredential& credential)
{
    qint32 method = 0;
    stream >> method
           >> credential.host
           >> credential.port
           >> credential.username
           >> credential.password
           >> credential.privateKeyPath
           >> credential.passphrase;
    credential.password.clear();
    credential.passphrase.clear();
    credential.method = static_cast<SshCredential::Method>(method);
    return stream;
}

}  // namespace nxt
