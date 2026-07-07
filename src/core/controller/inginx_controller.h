#pragma once

#include "../model/nginx_paths.h"

#include <QObject>
#include <QStringList>

namespace nxt {

class INginxController : public QObject {
    Q_OBJECT
public:
    explicit INginxController(QObject* parent = nullptr);
    ~INginxController() override;

    virtual NginxPaths paths() const = 0;
    virtual QString version() const = 0;
    virtual QString status() const = 0;

    virtual bool start() = 0;
    virtual bool stop() = 0;
    virtual bool restart() = 0;
    virtual bool reload() = 0;
    virtual QString testConfig() = 0;
    virtual QString fetchStubStatus() const = 0;

    virtual QString errorLog(int lines = 200) const = 0;
    virtual QString accessLog(int lines = 200) const = 0;

    virtual bool writeFile(const QString& path, const QString& content) = 0;
    virtual bool removeFile(const QString& path) = 0;
    virtual QString readFile(const QString& path) const = 0;
    virtual QStringList listDir(const QString& path) const = 0;
    virtual bool fileExists(const QString& path) const = 0;

    virtual QString connectionName() const = 0;
    virtual bool isLocal() const = 0;
    virtual bool isConnected() const = 0;

signals:
    void connectionLost();
    void reconnected();
};

}  // namespace nxt
