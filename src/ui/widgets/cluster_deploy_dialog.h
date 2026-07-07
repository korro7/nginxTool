#pragma once

#include <QList>
#include <QDialog>

QT_BEGIN_NAMESPACE
class QCheckBox;
class QDialogButtonBox;
class QListWidget;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QLabel;
QT_END_NAMESPACE

namespace nxt {

class ClusterDeployDialog : public QDialog {
    Q_OBJECT
public:
    explicit ClusterDeployDialog(QWidget* parent = nullptr);

    void setTargets(const QStringList& targetNames);
    void setConfigPreview(const QString& preview);
    QList<int> selectedIndexes() const;
    void resetExecutionState();
    void setDeployEnabled(bool enabled);
    void setProgress(int completed, int total);
    void appendResultLine(const QString& line, bool isError = false);
    void setStatusMessage(const QString& message, bool isError = false);
    void finishExecution(bool hasFailures);

signals:
    void deployRequested();

private:
    void setAllChecked(bool checked);

    QCheckBox* m_selectAllCheck = nullptr;
    QLabel* m_statusLabel = nullptr;
    QListWidget* m_targetList = nullptr;
    QPlainTextEdit* m_previewEdit = nullptr;
    QPlainTextEdit* m_resultEdit = nullptr;
    QProgressBar* m_progressBar = nullptr;
    QDialogButtonBox* m_buttonBox = nullptr;
    QPushButton* m_deployButton = nullptr;
};

}  // namespace nxt
