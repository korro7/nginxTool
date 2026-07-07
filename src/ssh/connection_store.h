#pragma once

#include "ssh_credential.h"

#include <QVector>

namespace nxt {

class ConnectionStore {
public:
    static QVector<SshCredential> load();
    static bool save(const QVector<SshCredential>& credentials);
};

}  // namespace nxt
