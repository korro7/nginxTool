#include "connection_dialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace nxt {

ConnectionDialog::ConnectionDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Add Remote Connection"));
    resize(420, 320);

    auto* layout = new QVBoxLayout(this);
    auto* formLayout = new QFormLayout();

    m_methodCombo = new QComboBox(this);
    m_methodCombo->addItem(tr("Public Key"), static_cast<int>(SshCredential::Method::PublicKey));
    m_methodCombo->addItem(tr("Password"), static_cast<int>(SshCredential::Method::Password));
    formLayout->addRow(tr("Auth method"), m_methodCombo);

    m_hostEdit = new QLineEdit(this);
    formLayout->addRow(tr("Host"), m_hostEdit);

    m_portSpin = new QSpinBox(this);
    m_portSpin->setRange(1, 65535);
    m_portSpin->setValue(22);
    formLayout->addRow(tr("Port"), m_portSpin);

    m_usernameEdit = new QLineEdit(this);
    formLayout->addRow(tr("Username"), m_usernameEdit);

    m_privateKeyEdit = new QLineEdit(this);
    formLayout->addRow(tr("Private key path"), m_privateKeyEdit);

    layout->addLayout(formLayout);

    m_hintLabel = new QLabel(this);
    m_hintLabel->setWordWrap(true);
    layout->addWidget(m_hintLabel);

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(m_buttonBox);

    connect(m_methodCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
        updateAuthModeUi();
    });
    updateAuthModeUi();
}

SshCredential ConnectionDialog::credential() const
{
    SshCredential credential;
    credential.method = static_cast<SshCredential::Method>(m_methodCombo->currentData().toInt());
    credential.host = m_hostEdit->text().trimmed();
    credential.port = m_portSpin->value();
    credential.username = m_usernameEdit->text().trimmed();
    credential.privateKeyPath = m_privateKeyEdit->text().trimmed();
    return credential;
}

void ConnectionDialog::updateAuthModeUi()
{
    const bool passwordMode =
        static_cast<SshCredential::Method>(m_methodCombo->currentData().toInt()) == SshCredential::Method::Password;
    m_privateKeyEdit->setEnabled(!passwordMode);

    if (passwordMode) {
        m_hintLabel->setText(
            tr("This build currently runs remote commands through the system ssh/scp tools. Password authentication is not supported in that flow yet, so public key mode is recommended."));
    } else {
        m_hintLabel->setText(
            tr("Public key authentication is the recommended mode for this build. Ensure the private key file exists on the local machine and the server accepts key-based login."));
    }

    if (m_buttonBox) {
        if (auto* okButton = m_buttonBox->button(QDialogButtonBox::Ok)) {
            okButton->setEnabled(!passwordMode);
        }
    }
}

}  // namespace nxt
