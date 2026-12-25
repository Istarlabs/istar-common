// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QString>
#include <QVariant>

#include <optional>

namespace Istar::Kirigami
{
    /// One property of an object on the session bus. Nothing when there is no bus, the service does not run (it is not
    /// started for this) or it does not answer within a second; the caller waits that long at most.
    std::optional<QVariant> sessionBusProperty(const QString& service, const QString& path, const QString& interface,
                                               const QString& name);

    /// Whether something shows tray icons right now: Plasma's panel does, a plain GNOME session does not.
    bool trayHostAvailable();

    /// For a program with a tray icon: closing the last window leaves it running, but only while there is a tray to
    /// bring the window back from; otherwise closing it quits. Follows a tray that comes or goes later, as at login,
    /// where an application may start before the panel. Call it once, with the application object in place.
    void keepRunningInTray();
} // namespace Istar::Kirigami
