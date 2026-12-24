#pragma once
#include <QObject>

class RemoteInput final : public QObject {
    Q_OBJECT
public:
    explicit RemoteInput(QObject *parent = nullptr) : QObject(parent) {}
    bool eventFilter(QObject *watched, QEvent *event) override;
signals:
    void action(const QString &name);
};
