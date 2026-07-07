#pragma once

#include "../model/nginx_config.h"
#include "inginx_controller.h"

#include <functional>
#include <QObject>
#include <QVector>

namespace nxt {

class ClusterManager : public QObject {
    Q_OBJECT
public:
    explicit ClusterManager(QObject* parent = nullptr);

    void addController(INginxController* controller);
    void removeController(INginxController* controller);
    QVector<INginxController*> controllers() const;

    INginxController* active() const;
    void setActive(INginxController* controller);

    struct DeployResult {
        INginxController* target = nullptr;
        bool success = false;
        QString error;
    };

    QVector<DeployResult> deployConfig(const NginxConfig& config,
                                       const QVector<INginxController*>& targets,
                                       const std::function<void(const DeployResult&, int, int)>& progressCallback = {}) const;

signals:
    void activeControllerChanged(INginxController* controller);

private:
    QVector<INginxController*> m_controllers;
    INginxController* m_active = nullptr;
};

}  // namespace nxt
