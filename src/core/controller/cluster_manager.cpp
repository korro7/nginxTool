#include "cluster_manager.h"

#include "../../common/nginx_utils.h"

namespace nxt {

ClusterManager::ClusterManager(QObject* parent)
    : QObject(parent)
{
}

void ClusterManager::addController(INginxController* controller)
{
    if (!controller || m_controllers.contains(controller)) {
        return;
    }

    m_controllers.append(controller);
    if (!m_active) {
        setActive(controller);
    }
}

void ClusterManager::removeController(INginxController* controller)
{
    m_controllers.removeAll(controller);
    if (m_active == controller) {
        m_active = m_controllers.isEmpty() ? nullptr : m_controllers.first();
        emit activeControllerChanged(m_active);
    }
}

QVector<INginxController*> ClusterManager::controllers() const
{
    return m_controllers;
}

INginxController* ClusterManager::active() const
{
    return m_active;
}

void ClusterManager::setActive(INginxController* controller)
{
    if (m_active == controller) {
        return;
    }
    m_active = controller;
    emit activeControllerChanged(m_active);
}

QVector<ClusterManager::DeployResult> ClusterManager::deployConfig(
    const NginxConfig& config,
    const QVector<INginxController*>& targets,
    const std::function<void(const DeployResult&, int, int)>& progressCallback) const
{
    QVector<DeployResult> results;
    const int totalTargets = targets.size();
    for (int targetIndex = 0; targetIndex < totalTargets; ++targetIndex) {
        INginxController* target = targets.at(targetIndex);
        DeployResult result;
        result.target = target;
        if (!target) {
            result.error = QStringLiteral("Invalid target");
            results.append(result);
            if (progressCallback) {
                progressCallback(result, targetIndex + 1, totalTargets);
            }
            continue;
        }

        bool success = true;
        for (const UpstreamBlock& upstream : config.upstreams) {
            if (!NginxUtils::isSafeConfigName(upstream.name)) {
                success = false;
                result.error = QStringLiteral("Unsafe upstream configuration name: %1").arg(upstream.name);
                break;
            }
            success = success && target->writeFile(target->paths().confDir + QLatin1Char('/') +
                                                   upstream.name + QStringLiteral(".upstream.conf"),
                                                   upstream.toNginxConfig());
        }

        if (success) {
            for (const ServerBlock& site : config.sites) {
                if (!NginxUtils::isSafeConfigName(site.name)) {
                    success = false;
                    result.error = QStringLiteral("Unsafe site configuration name: %1").arg(site.name);
                    break;
                }
                success = success && target->writeFile(target->paths().confDir + QLatin1Char('/') +
                                                       site.fileName(),
                                                       site.toNginxConfig());
            }
        }

        result.success = success;
        if (success) {
            const QString testOutput = target->testConfig();
            if (testOutput.contains(QStringLiteral("successful"), Qt::CaseInsensitive) ||
                testOutput.contains(QStringLiteral("syntax is ok"), Qt::CaseInsensitive)) {
                if (!target->reload()) {
                    result.success = false;
                    result.error = QStringLiteral("nginx reload failed after a successful config test (%1)")
                                       .arg(target->status());
                }
            } else {
                result.success = false;
                result.error = testOutput;
            }
        } else if (result.error.isEmpty()) {
            result.error = target->isConnected()
                ? QStringLiteral("Failed to write one or more config files")
                : target->status();
        }

        results.append(result);
        if (progressCallback) {
            progressCallback(result, targetIndex + 1, totalTargets);
        }
    }

    return results;
}

}  // namespace nxt
