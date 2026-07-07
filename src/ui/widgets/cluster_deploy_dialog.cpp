#include "cluster_deploy_dialog.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QStyle>
#include <QVBoxLayout>

namespace nxt {

ClusterDeployDialog::ClusterDeployDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Deploy Current Config"));
    resize(900, 560);

    auto* layout = new QVBoxLayout(this);
    auto* contentLayout = new QHBoxLayout();

    auto* leftLayout = new QVBoxLayout();
    leftLayout->addWidget(new QLabel(tr("Select target connections"), this));
    m_selectAllCheck = new QCheckBox(tr("Select all targets"), this);
    leftLayout->addWidget(m_selectAllCheck);
    m_targetList = new QListWidget(this);
    leftLayout->addWidget(m_targetList, 1);

    auto* rightLayout = new QVBoxLayout();
    rightLayout->addWidget(new QLabel(tr("Serialized config preview"), this));
    m_previewEdit = new QPlainTextEdit(this);
    m_previewEdit->setReadOnly(true);
    rightLayout->addWidget(m_previewEdit, 1);

    contentLayout->addLayout(leftLayout, 1);
    contentLayout->addLayout(rightLayout, 2);
    layout->addLayout(contentLayout, 1);

    m_statusLabel = new QLabel(tr("Review the generated config, choose one or more targets, then deploy."), this);
    m_statusLabel->setObjectName(QStringLiteral("runtimeFeedbackLabel"));
    m_statusLabel->setProperty("severity", QStringLiteral("info"));
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel);

    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 1);
    m_progressBar->setValue(0);
    layout->addWidget(m_progressBar);

    layout->addWidget(new QLabel(tr("Deployment results"), this));
    m_resultEdit = new QPlainTextEdit(this);
    m_resultEdit->setReadOnly(true);
    m_resultEdit->setMaximumBlockCount(500);
    layout->addWidget(m_resultEdit, 1);

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Close, this);
    m_deployButton = m_buttonBox->addButton(tr("Deploy"), QDialogButtonBox::AcceptRole);
    connect(m_deployButton, &QPushButton::clicked, this, &ClusterDeployDialog::deployRequested);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_selectAllCheck, &QCheckBox::toggled, this, &ClusterDeployDialog::setAllChecked);
    layout->addWidget(m_buttonBox);
}

void ClusterDeployDialog::setTargets(const QStringList& targetNames)
{
    m_targetList->clear();
    for (const QString& name : targetNames) {
        auto* item = new QListWidgetItem(name, m_targetList);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
    if (m_selectAllCheck) {
        m_selectAllCheck->setChecked(false);
    }
}

void ClusterDeployDialog::setConfigPreview(const QString& preview)
{
    m_previewEdit->setPlainText(preview);
}

QList<int> ClusterDeployDialog::selectedIndexes() const
{
    QList<int> indexes;
    for (int row = 0; row < m_targetList->count(); ++row) {
        if (auto* item = m_targetList->item(row); item && item->checkState() == Qt::Checked) {
            indexes.append(row);
        }
    }
    return indexes;
}

void ClusterDeployDialog::resetExecutionState()
{
    if (m_progressBar) {
        m_progressBar->setRange(0, 1);
        m_progressBar->setValue(0);
    }
    if (m_resultEdit) {
        m_resultEdit->clear();
    }
    setStatusMessage(tr("Deployment is ready to start."), false);
    if (m_deployButton) {
        m_deployButton->setEnabled(true);
        m_deployButton->setText(tr("Deploy"));
    }
}

void ClusterDeployDialog::setDeployEnabled(bool enabled)
{
    if (m_deployButton) {
        m_deployButton->setEnabled(enabled);
    }
}

void ClusterDeployDialog::setProgress(int completed, int total)
{
    if (!m_progressBar) {
        return;
    }

    const int safeTotal = qMax(1, total);
    m_progressBar->setRange(0, safeTotal);
    m_progressBar->setValue(qBound(0, completed, safeTotal));
}

void ClusterDeployDialog::appendResultLine(const QString& line, bool isError)
{
    if (!m_resultEdit) {
        return;
    }

    const QString prefix = isError ? QStringLiteral("[FAILED] ") : QStringLiteral("[OK] ");
    m_resultEdit->appendPlainText(prefix + line);
}

void ClusterDeployDialog::setStatusMessage(const QString& message, bool isError)
{
    if (!m_statusLabel) {
        return;
    }

    m_statusLabel->setText(message);
    m_statusLabel->setProperty("severity", isError ? QStringLiteral("error") : QStringLiteral("info"));
    m_statusLabel->style()->unpolish(m_statusLabel);
    m_statusLabel->style()->polish(m_statusLabel);
    m_statusLabel->update();
}

void ClusterDeployDialog::finishExecution(bool hasFailures)
{
    if (m_deployButton) {
        m_deployButton->setEnabled(true);
        m_deployButton->setText(tr("Deploy Again"));
    }
    if (m_progressBar && m_progressBar->maximum() > 0) {
        m_progressBar->setValue(m_progressBar->maximum());
    }
    setStatusMessage(
        hasFailures ? tr("Deployment finished with one or more failures.") : tr("Deployment finished successfully."),
        hasFailures);
}

void ClusterDeployDialog::setAllChecked(bool checked)
{
    if (!m_targetList) {
        return;
    }

    for (int row = 0; row < m_targetList->count(); ++row) {
        if (auto* item = m_targetList->item(row)) {
            item->setCheckState(checked ? Qt::Checked : Qt::Unchecked);
        }
    }
}

}  // namespace nxt
