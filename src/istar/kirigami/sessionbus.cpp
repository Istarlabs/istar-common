// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include "istar/kirigami/sessionbus.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusServiceWatcher>
#include <QDBusVariant>
#include <QGuiApplication>

using namespace Qt::StringLiterals;

namespace Istar::Kirigami
{
    namespace
    {
        // The freedesktop specification says org.freedesktop.StatusNotifierWatcher; what runs is KDE's name.
        constexpr auto WatcherService = "org.kde.StatusNotifierWatcher"_L1;
        constexpr auto WatcherPath = "/StatusNotifierWatcher"_L1;
        constexpr auto WatcherInterface = "org.kde.StatusNotifierWatcher"_L1;

        constexpr int TimeoutMs = 1000;

        class TrayHostFollower : public QObject
        {
            Q_OBJECT

        public:
            explicit TrayHostFollower(QObject* parent) : QObject(parent)
            {
                QDBusConnection bus = QDBusConnection::sessionBus();

                for (const auto signal : {"StatusNotifierHostRegistered"_L1, "StatusNotifierHostUnregistered"_L1})
                {
                    bus.connect(WatcherService, WatcherPath, WatcherInterface, signal, this, SLOT(refresh()));
                }

                // A watcher that crashes says nothing about its hosts.
                auto* service =
                    new QDBusServiceWatcher(WatcherService, bus, QDBusServiceWatcher::WatchForOwnerChange, this);
                connect(service, &QDBusServiceWatcher::serviceOwnerChanged, this, &TrayHostFollower::refresh);

                refresh();
            }

        private Q_SLOTS:
            void refresh()
            {
                QGuiApplication::setQuitOnLastWindowClosed(!trayHostAvailable());
            }
        };
    } // namespace

    std::optional<QVariant> sessionBusProperty(const QString& service, const QString& path, const QString& interface,
                                               const QString& name)
    {
        QDBusMessage request =
            QDBusMessage::createMethodCall(service, path, u"org.freedesktop.DBus.Properties"_s, u"Get"_s);
        request << interface << name;
        request.setAutoStartService(false);

        const QDBusMessage reply = QDBusConnection::sessionBus().call(request, QDBus::Block, TimeoutMs);

        if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty())
        {
            return std::nullopt;
        }

        return reply.arguments().constFirst().value<QDBusVariant>().variant();
    }

    bool trayHostAvailable()
    {
        return sessionBusProperty(WatcherService, WatcherPath, WatcherInterface, u"IsStatusNotifierHostRegistered"_s)
            .value_or(false)
            .toBool();
    }

    void keepRunningInTray()
    {
        new TrayHostFollower(QCoreApplication::instance());
    }
} // namespace Istar::Kirigami

#include "sessionbus.moc"
