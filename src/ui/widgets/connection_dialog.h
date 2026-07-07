#pragma once

#include "../../ssh/ssh_credential.h"

#include <QDialog>

QT_BEGIN_NAMESPACE
class QComboBox;
class QDialogButtonBox;
class QLabel;
class QLineEdit;
class QSpinBox;
QT_END_NAMESPACE

namespace nxt {

class ConnectionDialog : public QDialog {
    Q_OBJECT
public:
    explicit ConnectionDialog(QWidget* parent = nullptr);

    SshCredential credential() const;

private:
    void updateAuthModeUi();

    QComboBox* m_methodCombo = nullptr;
    QDialogButtonBox* m_buttonBox = nullptr;
    QLabel* m_hintLabel = nullptr;
    QLineEdit* m_hostEdit = nullptr;
    QSpinBox* m_portSpin = nullptr;
    QLineEdit* m_usernameEdit = nullptr;
    QLineEdit* m_privateKeyEdit = nullptr;
};

}  // namespace nxt
