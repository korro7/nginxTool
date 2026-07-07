#include "ssl_form.h"

#include <QCheckBox>
#include <QDateTime>
#include <QDir>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QProcess>
#include <QPushButton>
#include <QVBoxLayout>

namespace nxt {

SslForm::SslForm(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* formLayout = new QFormLayout();
    m_enabledCheck = new QCheckBox(tr("Enable SSL for this site"), this);
    formLayout->addRow(QString(), m_enabledCheck);

    m_certificateEdit = new QLineEdit(this);
    formLayout->addRow(tr("Certificate path"), m_certificateEdit);

    m_keyEdit = new QLineEdit(this);
    formLayout->addRow(tr("Private key path"), m_keyEdit);

    m_protocolsEdit = new QLineEdit(this);
    m_protocolsEdit->setPlaceholderText(tr("TLSv1.2 TLSv1.3"));
    formLayout->addRow(tr("Protocols"), m_protocolsEdit);

    m_ciphersEdit = new QLineEdit(this);
    m_ciphersEdit->setPlaceholderText(tr("HIGH:!aNULL:!MD5"));
    formLayout->addRow(tr("Ciphers"), m_ciphersEdit);
    layout->addLayout(formLayout);

    auto* actionLayout = new QHBoxLayout();
    actionLayout->addStretch();
    m_generateButton = new QPushButton(tr("Generate Self-Signed"), this);
    actionLayout->addWidget(m_generateButton);
    layout->addLayout(actionLayout);

    m_statusLabel = new QLabel(tr("Configure certificate files or generate a self-signed pair."), this);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel);
    layout->addStretch();

    connect(m_enabledCheck, &QCheckBox::toggled, this, &SslForm::emitEdited);
    connect(m_certificateEdit, &QLineEdit::textChanged, this, &SslForm::emitEdited);
    connect(m_keyEdit, &QLineEdit::textChanged, this, &SslForm::emitEdited);
    connect(m_protocolsEdit, &QLineEdit::textChanged, this, &SslForm::emitEdited);
    connect(m_ciphersEdit, &QLineEdit::textChanged, this, &SslForm::emitEdited);
    connect(m_generateButton, &QPushButton::clicked, this, &SslForm::generateSelfSignedCertificate);
}

void SslForm::setSslConfig(bool enabled, const SslConfig& ssl)
{
    m_isUpdating = true;
    m_enabledCheck->setChecked(enabled);
    m_certificateEdit->setText(ssl.certificatePath);
    m_keyEdit->setText(ssl.certificateKeyPath);
    m_protocolsEdit->setText(ssl.protocols.join(QStringLiteral(" ")));
    m_ciphersEdit->setText(ssl.ciphers.join(QStringLiteral(":")));
    m_statusLabel->setText(tr("Configure certificate files or generate a self-signed pair."));
    m_isUpdating = false;
}

void SslForm::applyTo(ServerBlock& block) const
{
    block.sslEnabled = m_enabledCheck->isChecked();
    block.ssl.enabled = block.sslEnabled;
    block.ssl.certificatePath = m_certificateEdit->text().trimmed();
    block.ssl.certificateKeyPath = m_keyEdit->text().trimmed();
    block.ssl.protocols = m_protocolsEdit->text().simplified().split(' ', QString::SkipEmptyParts);
    block.ssl.ciphers = m_ciphersEdit->text().split(':', QString::SkipEmptyParts);
}

void SslForm::emitEdited()
{
    if (m_isUpdating) {
        return;
    }
    emit sslEdited();
}

void SslForm::generateSelfSignedCertificate()
{
    const QString runtimeDir = QDir::current().filePath(QStringLiteral("runtime-certs"));
    QDir().mkpath(runtimeDir);
    const QString timestamp = QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMddHHmmss"));
    const QString certPath = QDir(runtimeDir).filePath(QStringLiteral("selfsigned-%1.crt").arg(timestamp));
    const QString keyPath = QDir(runtimeDir).filePath(QStringLiteral("selfsigned-%1.key").arg(timestamp));

    QProcess process;
    process.start(QStringLiteral("openssl"),
                  {QStringLiteral("req"),
                   QStringLiteral("-x509"),
                   QStringLiteral("-nodes"),
                   QStringLiteral("-days"),
                   QStringLiteral("365"),
                   QStringLiteral("-newkey"),
                   QStringLiteral("rsa:2048"),
                   QStringLiteral("-keyout"),
                   keyPath,
                   QStringLiteral("-out"),
                   certPath,
                   QStringLiteral("-subj"),
                   QStringLiteral("/CN=localhost")});

    if (!process.waitForFinished(20000) || process.exitCode() != 0) {
        m_statusLabel->setText(tr("Failed to generate self-signed certificate. Ensure OpenSSL is installed and on PATH."));
        return;
    }

    m_certificateEdit->setText(certPath);
    m_keyEdit->setText(keyPath);
    m_enabledCheck->setChecked(true);
    m_statusLabel->setText(tr("Generated self-signed certificate at %1").arg(certPath));
    emitEdited();
}

}  // namespace nxt
