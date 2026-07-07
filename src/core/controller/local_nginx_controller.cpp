#include "local_nginx_controller.h"

#include "../../common/constants.h"
#include "../model/nginx_paths.h"
#include "../../common/nginx_utils.h"

#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProcess>
#include <QStandardPaths>
#include <QTextStream>
#include <QTimer>
#include <QUrl>

namespace nxt {

namespace {

bool commandOutputIndicatesSuccess(const QString& output)
{
    return !output.contains(QStringLiteral("failed"), Qt::CaseInsensitive) &&
           !output.contains(QStringLiteral("error"), Qt::CaseInsensitive) &&
           !output.contains(QStringLiteral("not found"), Qt::CaseInsensitive);
}

}

LocalNginxController::LocalNginxController(const QString& nginxBinary, QObject* parent)
    : INginxController(parent)
    , m_nginxBinary(nginxBinary)
    , m_platform(NginxPlatform::detect())
{
    const QString versionOutput = runNginxCommand({QStringLiteral("-V")});
    m_version = NginxUtils::parseNginxVersion(versionOutput);
    m_paths = NginxPaths::detect(m_nginxBinary, versionOutput);
}

NginxPaths LocalNginxController::paths() const
{
    return m_paths;
}

QString LocalNginxController::version() const
{
    return m_version;
}

QString LocalNginxController::status() const
{
    switch (m_platform) {
    case Platform::WindowsService:
        return QStringLiteral("Windows Service");
    case Platform::WindowsStandalone:
        return QStringLiteral("Windows Standalone");
    case Platform::LinuxSystemd:
        return QStringLiteral("Linux systemd");
    case Platform::LinuxInitd:
        return QStringLiteral("Linux init.d");
    case Platform::Unknown:
    default:
        return QStringLiteral("Unknown");
    }
}

bool LocalNginxController::start()
{
    const QString executable = resolveExecutable();
    if (executable.isEmpty()) {
        return false;
    }

    if (m_platform == Platform::WindowsService) {
        return QProcess::execute(QStringLiteral("sc"), {QStringLiteral("start"), QStringLiteral("nginx")}) == 0;
    }

    return QProcess::startDetached(executable, QStringList());
}

bool LocalNginxController::stop()
{
    if (m_platform == Platform::WindowsStandalone) {
        return commandOutputIndicatesSuccess(
            runNginxCommand({QStringLiteral("-s"), QStringLiteral("stop")}));
    }

    if (m_platform == Platform::WindowsService) {
        return QProcess::execute(QStringLiteral("sc"), {QStringLiteral("stop"), QStringLiteral("nginx")}) == 0;
    }

    if (m_platform == Platform::LinuxSystemd) {
        return QProcess::execute(QStringLiteral("systemctl"), {QStringLiteral("stop"), QStringLiteral("nginx")}) == 0;
    }

    return commandOutputIndicatesSuccess(
        runNginxCommand({QStringLiteral("-s"), QStringLiteral("stop")}));
}

bool LocalNginxController::restart()
{
    if (m_platform == Platform::WindowsService) {
        return QProcess::execute(QStringLiteral("sc"), {QStringLiteral("stop"), QStringLiteral("nginx")}) == 0 &&
               QProcess::execute(QStringLiteral("sc"), {QStringLiteral("start"), QStringLiteral("nginx")}) == 0;
    }

    if (m_platform == Platform::LinuxSystemd) {
        return QProcess::execute(QStringLiteral("systemctl"), {QStringLiteral("restart"), QStringLiteral("nginx")}) == 0;
    }

    stop();
    return start();
}

bool LocalNginxController::reload()
{
    const QString output = runNginxCommand({QStringLiteral("-s"), QStringLiteral("reload")});
    return commandOutputIndicatesSuccess(output);
}

QString LocalNginxController::testConfig()
{
    return runNginxCommand({QStringLiteral("-t")});
}

QString LocalNginxController::fetchStubStatus() const
{
    QNetworkAccessManager manager;
    QEventLoop loop;
    QString payload;
    QString error;

    const QString url = QStringLiteral("http://127.0.0.1%1").arg(constants::kDefaultStatusPath);
    QNetworkReply* reply = manager.get(QNetworkRequest(QUrl(url)));
    QTimer timeoutTimer;
    timeoutTimer.setSingleShot(true);
    QObject::connect(&timeoutTimer, &QTimer::timeout, reply, &QNetworkReply::abort);
    QObject::connect(reply, &QNetworkReply::finished, &loop, [&]() {
        if (reply->error() == QNetworkReply::NoError) {
            payload = QString::fromUtf8(reply->readAll());
        } else {
            error = reply->errorString();
        }
        reply->deleteLater();
        loop.quit();
    });

    timeoutTimer.start(5000);
    loop.exec();
    return error.isEmpty() ? payload : error;
}

QString LocalNginxController::errorLog(int lines) const
{
    return tailFile(m_paths.errorLogPath, lines);
}

QString LocalNginxController::accessLog(int lines) const
{
    return tailFile(m_paths.accessLogPath, lines);
}

bool LocalNginxController::writeFile(const QString& path, const QString& content)
{
    QFile file(path);
    const QFileInfo info(path);
    QDir().mkpath(info.absolutePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return false;
    }

    QTextStream stream(&file);
    stream << content;
    return true;
}

bool LocalNginxController::removeFile(const QString& path)
{
    if (path.isEmpty()) {
        return false;
    }

    if (!QFileInfo::exists(path)) {
        return true;
    }

    return QFile::remove(path);
}

QString LocalNginxController::readFile(const QString& path) const
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    return QString::fromUtf8(file.readAll());
}

QStringList LocalNginxController::listDir(const QString& path) const
{
    const QDir dir(path);
    return dir.entryList(QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
}

bool LocalNginxController::fileExists(const QString& path) const
{
    return QFileInfo::exists(path);
}

QString LocalNginxController::connectionName() const
{
    return QStringLiteral("Local Machine");
}

bool LocalNginxController::isLocal() const
{
    return true;
}

bool LocalNginxController::isConnected() const
{
    return !resolveExecutable().isEmpty() || !m_version.isEmpty();
}

QString LocalNginxController::runNginxCommand(const QStringList& args) const
{
    const QString executable = resolveExecutable();
    if (executable.isEmpty()) {
        return QStringLiteral("nginx executable not found");
    }

    QProcess process;
    process.start(executable, args);
    if (!process.waitForFinished(5000)) {
        return process.errorString();
    }
    return QString::fromUtf8(process.readAllStandardOutput()) +
           QString::fromUtf8(process.readAllStandardError());
}

QString LocalNginxController::tailFile(const QString& path, int lines) const
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }

    const QStringList allLines = QString::fromUtf8(file.readAll()).split('\n');
    const int startIndex = qMax(0, allLines.size() - lines);
    return allLines.mid(startIndex).join('\n');
}

QString LocalNginxController::resolveExecutable() const
{
    if (QFileInfo::exists(m_nginxBinary)) {
        return m_nginxBinary;
    }

    const QString fromPath = QStandardPaths::findExecutable(m_nginxBinary);
    if (!fromPath.isEmpty()) {
        return fromPath;
    }

    if (!m_paths.nginxBin.isEmpty() && QFileInfo::exists(m_paths.nginxBin)) {
        return m_paths.nginxBin;
    }

    return QString();
}

}  // namespace nxt
