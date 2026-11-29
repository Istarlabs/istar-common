// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include "istar/kirigami/application.h"

#include <QQuickStyle>
#include <QQuickWindow>

#ifndef Q_OS_ANDROID
#include <KWindowSystem>
#endif

using namespace Qt::StringLiterals;

namespace Istar::Kirigami
{
    void setupQuickStyle()
    {
        if (!qEnvironmentVariableIsEmpty("QT_QUICK_CONTROLS_STYLE"))
        {
            return;
        }

#ifdef Q_OS_ANDROID
        QQuickStyle::setStyle(u"org.kde.breeze"_s);
#else
        QQuickStyle::setStyle(u"org.kde.desktop"_s);
#endif
    }

    void preferVulkan()
    {
        if (qEnvironmentVariableIsEmpty("QSG_RHI_BACKEND"))
        {
            QQuickWindow::setGraphicsApi(QSGRendererInterface::Vulkan);
        }
    }

#ifndef Q_OS_ANDROID
    void raiseWindow(QWindow* window, const QString& activationToken)
    {
        if (window == nullptr)
        {
            return;
        }

        if (!activationToken.isEmpty())
        {
            KWindowSystem::setCurrentXdgActivationToken(activationToken);
        }

        window->show();
        KWindowSystem::updateStartupId(window);
        KWindowSystem::activateWindow(window);
    }
#endif
} // namespace Istar::Kirigami
