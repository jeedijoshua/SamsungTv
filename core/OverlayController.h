#pragma once
#include <QObject>

// Overlay focus is independent of the underlying route's remembered focus.
class OverlayController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool open READ open NOTIFY changed)
    Q_PROPERTY(int index READ index NOTIFY changed)
public:
    explicit OverlayController(QObject *parent = nullptr) : QObject(parent) {}
    bool open() const { return m_open; }
    int index() const { return m_index; }
    Q_INVOKABLE void show() { if (m_open) return; m_open = true; m_index = 0; emit changed(); }
    Q_INVOKABLE void hide() { if (!m_open) return; m_open = false; emit changed(); }
    Q_INVOKABLE void toggle() { if (m_open) hide(); else show(); }
    Q_INVOKABLE void move(int delta, int count) {
        if (!m_open || count < 1) return;
        const int next = qBound(0, m_index + delta, count - 1);
        if (next == m_index) return;
        m_index = next; emit changed();
    }
    Q_INVOKABLE void select(int index, int count) {
        if (!m_open || index < 0 || index >= count || index == m_index) return;
        m_index = index; emit changed();
    }
signals:
    void changed();
private:
    bool m_open = false;
    int m_index = 0;
};
