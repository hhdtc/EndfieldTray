#include "toggleshortcut.h"

#include <KGlobalAccel>

#include <QAction>
#include <QDebug>
#include <QKeySequence>

namespace
{
// Reset the pressed latch if kglobalacceld never reports the release (for
// example when it restarts mid-press), so the next press still toggles.
constexpr int releaseWatchdogMs = 30000;
}

ToggleShortcut::ToggleShortcut(QObject *parent)
    : QObject(parent)
{
    m_action = new QAction(this);
    // The internal action name predates the toggle behaviour. Keeping it means
    // an already configured shortcut and its kglobalshortcutsrc entry are
    // reused after the upgrade.
    m_action->setObjectName(QStringLiteral("hold-to-hide"));
    m_action->setText(tr("切换隐藏 HUD"));
    m_action->setProperty("componentName", QStringLiteral("endfield-tray"));
    m_action->setProperty("componentDisplayName", QStringLiteral("Endfield Tray"));

    const QKeySequence defaultShortcut(Qt::META | Qt::Key_H);
    KGlobalAccel::self()->setDefaultShortcut(m_action, {defaultShortcut});
    KGlobalAccel::self()->setShortcut(m_action, {defaultShortcut});

    connect(KGlobalAccel::self(), &KGlobalAccel::globalShortcutActiveChanged, this, [this](QAction *action, bool active) {
        if (action == m_action) {
            setPressed(active);
        }
    });

    // Fallback for setups that only deliver the activation itself. The real
    // press edge above normally wins, so the latch prevents a double toggle.
    connect(m_action, &QAction::triggered, this, [this] {
        setPressed(true);
    });

    m_releaseWatchdog.setSingleShot(true);
    m_releaseWatchdog.setInterval(releaseWatchdogMs);
    connect(&m_releaseWatchdog, &QTimer::timeout, this, [this] {
        if (m_pressed) {
            qWarning("endfield-tray: toggle shortcut release was not received; resetting.");
            setPressed(false);
        }
    });
}

bool ToggleShortcut::hidden() const
{
    return m_hidden;
}

void ToggleShortcut::setPressed(bool pressed)
{
    if (m_pressed == pressed) {
        return;
    }

    m_pressed = pressed;
    if (m_pressed) {
        m_releaseWatchdog.start();
        m_hidden = !m_hidden;
        Q_EMIT hiddenChanged();
    } else {
        m_releaseWatchdog.stop();
    }
}
