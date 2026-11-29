// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QDBusMessage>
#include <QString>

namespace Istar::Kirigami
{
    /// The signal that puts a progress bar on a program's task in the panel, the one under a file manager's copy.
    /// It is Canonical's com.canonical.Unity.LauncherEntry because that is what applications already emitted; Plasma's
    /// task manager listens for it, from any object path, and finds the task through `desktopEntry` - a program
    /// without an installed .desktop file has no task for the bar to be drawn on, however correct the signal is.
    /// `desktopEntry` may end in ".desktop" or not; `progress` runs from 0 to 1.
    QDBusMessage taskProgressMessage(const QString& desktopEntry, double progress, bool visible);

    /// Sends taskProgressMessage() on the session bus. The bus only queues it: a program that quits right after
    /// gives the event loop one turn first, or the bar stays on a task whose program is gone.
    void publishTaskProgress(const QString& desktopEntry, double progress, bool visible);
} // namespace Istar::Kirigami
