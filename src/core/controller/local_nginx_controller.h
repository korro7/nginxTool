#pragma once

#include "inginx_controller.h"
#include "nginx_platform.h"

namespace nxt {

class LocalNginxController : public INginxController {
    Q_OBJECT
public:
    explicit LocalNginxController(const QString& nginxBinary = QStringLiteral("nginx"),
                                  QObject* parent = nullptr);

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
    QString runNginxCommand(const QStringList& args) const;
    QString tailFile(const QString& path, int lines) const;
    QString resolveExecutable() const;

    QString m_nginxBinary;
    NginxPaths m_paths;
    QString m_version;
    Platform m_platform = Platform::Unknown;
};

}  // namespace nxt
