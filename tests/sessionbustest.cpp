// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include <istar/kirigami/sessionbus.h>

#include <QDBusConnection>
#include <QGuiApplication>
#include <QScopeGuard>
#include <QTest>
#include <QThread>

using namespace Qt::StringLiterals;

namespace
{
    constexpr auto Service = "org.kde.StatusNotifierWatcher"_L1;
    constexpr auto ObjectPath = "/StatusNotifierWatcher"_L1;
} // namespace

/// Stands in for Plasma's watcher. CMake runs this test on a bus of its own, where the name is free.
class FakeWatcher : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.StatusNotifierWatcher")
    Q_PROPERTY(bool IsStatusNotifierHostRegistered MEMBER hostRegistered)

public:
    bool hostRegistered = false;

Q_SIGNALS:
    void StatusNotifierHostRegistered();
    void StatusNotifierHostUnregistered();
};

class SessionBusTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void withoutAServiceThereIsNoValue();
    void closingQuitsOnlyWithoutATray();

private:
    /// A connection of its own, as the real watcher is another program.
    QDBusConnection m_bus = QDBusConnection::connectToBus(QDBusConnection::SessionBus, u"watcher"_s);
};

void SessionBusTest::initTestCase()
{
    if (!m_bus.isConnected())
    {
        QSKIP("no session bus");
    }

    if (qEnvironmentVariableIsEmpty("ISTAR_TEST_PRIVATE_BUS"))
    {
        QSKIP("would take the tray's name on the user's own bus; ctest runs it on a private one");
    }
}

void SessionBusTest::withoutAServiceThereIsNoValue()
{
    QVERIFY(!Istar::Kirigami::sessionBusProperty(Service, ObjectPath, Service, u"ProtocolVersion"_s));
    QVERIFY(!Istar::Kirigami::trayHostAvailable());
}

void SessionBusTest::closingQuitsOnlyWithoutATray()
{
    Istar::Kirigami::keepRunningInTray();
    QVERIFY(QGuiApplication::quitOnLastWindowClosed());

    // The fake answers from a thread of its own: the call under test blocks this one.
    QThread thread;
    auto* watcher = new FakeWatcher;
    watcher->hostRegistered = true;

    // Before the move: registering gives the object a child, which has to be made in the object's own thread.
    const bool registered = m_bus.registerObject(
        ObjectPath, watcher, QDBusConnection::ExportAllProperties | QDBusConnection::ExportAllSignals);

    watcher->moveToThread(&thread);
    connect(&thread, &QThread::finished, watcher, &QObject::deleteLater);
    thread.start();

    // A failed check leaves the function early, and a running thread must not be destroyed.
    const auto stop = qScopeGuard(
        [&thread]
        {
            thread.quit();
            thread.wait();
        });

    QVERIFY(registered);
    QVERIFY(m_bus.registerService(Service));
    QTRY_VERIFY(!QGuiApplication::quitOnLastWindowClosed());
    QVERIFY(Istar::Kirigami::trayHostAvailable());
    QVERIFY(!Istar::Kirigami::sessionBusProperty(Service, ObjectPath, Service, u"NoSuchProperty"_s));

    const auto setHost = [watcher](bool registered)
    {
        QMetaObject::invokeMethod(
            watcher,
            [watcher, registered]
            {
                watcher->hostRegistered = registered;
                registered ? Q_EMIT watcher->StatusNotifierHostRegistered()
                           : Q_EMIT watcher->StatusNotifierHostUnregistered();
            },
            Qt::BlockingQueuedConnection);
    };

    setHost(false);
    QTRY_VERIFY(QGuiApplication::quitOnLastWindowClosed());
    setHost(true);
    QTRY_VERIFY(!QGuiApplication::quitOnLastWindowClosed());

    // The watcher goes without a word, as after a crash.
    QVERIFY(m_bus.unregisterService(Service));
    QTRY_VERIFY(QGuiApplication::quitOnLastWindowClosed());
}

QTEST_GUILESS_MAIN(SessionBusTest)

#include "sessionbustest.moc"
