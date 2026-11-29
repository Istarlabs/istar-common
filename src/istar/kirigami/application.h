// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QString>
#include <QtGlobal>

class QWindow;

namespace Istar::Kirigami
{
    /// The KDE look for Qt Quick Controls: org.kde.desktop, or org.kde.breeze on Android, where the desktop style does
    /// not exist and Breeze follows the system's light and dark setting. A style chosen through
    /// QT_QUICK_CONTROLS_STYLE is the user's to keep. Before the first QML engine loads.
    void setupQuickStyle();

    /// Vulkan instead of the OpenGL default. QSG_RHI_BACKEND in the environment still wins, for a machine without a
    /// Vulkan driver. Before the first window exists.
    void preferVulkan();

#ifndef Q_OS_ANDROID
    /// Shows `window` and brings it to the front. On Wayland a program may only raise itself with the activation
    /// token of what asked for it: a second launch through KDBusService hands one over by the startup id, a clicked
    /// notification as `activationToken`.
    void raiseWindow(QWindow* window, const QString& activationToken = {});
#endif
} // namespace Istar::Kirigami
