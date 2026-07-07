#include "connection_store.h"

#include <QSettings>
#include <QVariant>

namespace nxt {

namespace {

const char* kConnectionsGroup = "connections";
const char* kRemoteArray = "remote";

void registerCredentialType()
{
    qRegisterMetaType<nxt::SshCredential>("nxt::SshCredential");
    qRegisterMetaTypeStreamOperators<nxt::SshCredential>("nxt::SshCredential");
}

}

QVector<SshCredential> ConnectionStore::load()
{
    registerCredentialType();
    QVector<SshCredential> credentials;
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(kConnectionsGroup));
    const int size = settings.beginReadArray(QString::fromLatin1(kRemoteArray));
    for (int index = 0; index < size; ++index) {
        settings.setArrayIndex(index);
        SshCredential credential = settings.value(QStringLiteral("credential")).value<SshCredential>();
        credential.password.clear();
        credential.passphrase.clear();
        credentials.append(credential);
    }
    settings.endArray();
    settings.endGroup();
    // Rewrite legacy entries so previously serialized password fields are removed.
    save(credentials);
    return credentials;
}

bool ConnectionStore::save(const QVector<SshCredential>& credentials)
{
    registerCredentialType();
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(kConnectionsGroup));
    settings.remove(QString());
    settings.beginWriteArray(QString::fromLatin1(kRemoteArray));
    for (int index = 0; index < credentials.size(); ++index) {
        settings.setArrayIndex(index);
        SshCredential credential = credentials.at(index);
        credential.password.clear();
        credential.passphrase.clear();
        settings.setValue(QStringLiteral("credential"), QVariant::fromValue(credential));
    }
    settings.endArray();
    settings.endGroup();
    settings.sync();
    return settings.status() == QSettings::NoError;
}

}  // namespace nxt
