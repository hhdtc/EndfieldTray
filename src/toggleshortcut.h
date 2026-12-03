#pragma once

#include <QObject>
#include <QTimer>

class QAction;

/**
 * Registers a global "toggle HUD" shortcut (Meta+H by default) through
 * KGlobalAccel.
 *
 * Each press flips hidden(), so the HUD can be parked out of the way and
 * brought back with the same key. A real key combination is used instead of a
 * bare modifier: Wayland does not expose the global modifier state to clients,
 * and modifier-only shortcuts only fire once on release. KGlobalAccel reports
 * press and release separately, which lets the toggle react to the press edge
 * only.
 */
class ToggleShortcut : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool hidden READ hidden NOTIFY hiddenChanged)

public:
    explicit ToggleShortcut(QObject *parent = nullptr);

    bool hidden() const;

Q_SIGNALS:
    void hiddenChanged();

private:
    void setPressed(bool pressed);

    QAction *m_action = nullptr;
    QTimer m_releaseWatchdog;
    bool m_hidden = false;
    bool m_pressed = false;
};
