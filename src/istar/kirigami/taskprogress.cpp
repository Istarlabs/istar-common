// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include "istar/kirigami/taskprogress.h"

#include <QDBusConnection>
#include <QVariantMap>

using namespace Qt::StringLiterals;

namespace Istar::Kirigami
{
    namespace
    {
        constexpr auto Interface = "com.canonical.Unity.LauncherEntry"_L1;
        constexpr auto Member = "Update"_L1;
        /// Any path will do for the task manager; one of ours, so the signal is recognisable on the bus.
        constexpr auto ObjectPath = "/net/kurokyuu/TaskProgress"_L1;
        constexpr auto DesktopSuffix = ".desktop"_L1;
    } // namespace

    QDBusMessage taskProgressMessage(const QString& desktopEntry, double progress, bool visible)
    {
        QString name = desktopEntry;

        if (name.endsWith(DesktopSuffix))
        {
            name.chop(DesktopSuffix.size());
        }

        QDBusMessage message = QDBusMessage::createSignal(ObjectPath, Interface, Member);
        message << u"application://%1.desktop"_s.arg(name)
                << QVariantMap{{u"progress"_s, qBound(0.0, progress, 1.0)}, {u"progress-visible"_s, visible}};

        return message;
    }

    void publishTaskProgress(const QString& desktopEntry, double progress, bool visible)
    {
        QDBusConnection::sessionBus().send(taskProgressMessage(desktopEntry, progress, visible));
    }
} // namespace Istar::Kirigami
