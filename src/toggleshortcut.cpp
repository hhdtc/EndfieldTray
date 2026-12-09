#include "toggleshortcut.h"

#include <KGlobalAccel>

#include <QAction>
#include <QKeySequence>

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
    // One flip per physical press: no repeat storm and no dependency on the
    // release event, which a focused input method can swallow.
    m_action->setAutoRepeat(false);

    const QKeySequence defaultShortcut(Qt::META | Qt::Key_H);
    KGlobalAccel::self()->setDefaultShortcut(m_action, {defaultShortcut});
    KGlobalAccel::self()->setShortcut(m_action, {defaultShortcut});

    connect(m_action, &QAction::triggered, this, [this] {
        m_hidden = !m_hidden;
        Q_EMIT hiddenChanged();
    });
}

bool ToggleShortcut::hidden() const
{
    return m_hidden;
}
