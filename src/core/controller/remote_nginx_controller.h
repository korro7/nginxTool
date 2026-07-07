#pragma once

#include "inginx_controller.h"

#include "../../ssh/ssh_session_manager.h"

namespace nxt {

class RemoteNginxController : public INginxController {
    Q_OBJECT
public:
    explicit RemoteNginxController(const SshCredential& credential, QObject* parent = nullptr);
    SshCredential credential() const;

    NginxPaths paths() const override;
    QString version() const override;
    QString status() const override;

    bool start() override;
    bool stop() override;
    bool restart() override;
    bool reload() override;
    QString testConfig() override;
    QString fetchStubStatus() const override;

    QString errorLog(int lines = 200) const override;
    QString accessLog(int lines = 200) const override;

    bool writeFile(const QString& path, const QString& content) override;
    bool removeFile(const QString& path) override;
    QString readFile(const QString& path) const override;
    QStringList listDir(const QString& path) const override;
    bool fileExists(const QString& path) const override;

    QString connectionName() const override;
    bool isLocal() const override;
    bool isConnected() const override;

private:
    QString executeAndWait(const QString& command, bool* success = nullptr) const;

    SshCredential m_credential;
    SshSessionManager* m_sessionManager = nullptr;
    mutable QString m_lastCommandOutput;
};

}  // namespace nxt
