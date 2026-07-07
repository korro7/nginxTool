#pragma once

#include <QWidget>

namespace nxt {

class WelcomeWidget : public QWidget {
    Q_OBJECT
public:
    explicit WelcomeWidget(QWidget* parent = nullptr);

signals:
    void workspaceRequested();
    void remoteConnectionRequested();
    void importConfigRequested();
};

}  // namespace nxt
