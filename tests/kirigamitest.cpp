// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include <istar/kirigami/aboutdata.h>
#include <istar/kirigami/taskprogress.h>

#include <QTest>

using namespace Qt::StringLiterals;

class KirigamiTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void aboutDataFillsInWhatTheApplicationsShare();
    void aPortListsTheEarlierAuthorsFirst();
    void taskProgressNamesTheDesktopEntry_data();
    void taskProgressNamesTheDesktopEntry();
    void taskProgressStaysWithinZeroAndOne();
};

void KirigamiTest::aboutDataFillsInWhatTheApplicationsShare()
{
    const KAboutData about = Istar::Kirigami::aboutData({
        .componentName = u"istar-example"_s,
        .displayName = u"Example"_s,
        .version = u"1.2.3"_s,
        .shortDescription = u"An example"_s,
        .licence = KAboutLicense::MIT,
        .repository = u"istar-example"_s,
        .copyrightStatement = u"© 2026 Pascal Klose"_s,
    });

    QCOMPARE(about.componentName(), u"istar-example"_s);
    QCOMPARE(about.version(), u"1.2.3"_s);
    QCOMPARE(about.copyrightStatement(), u"© 2026 Pascal Klose"_s);
    QCOMPARE(about.homepage(), u"https://github.com/Istarlabs/istar-example"_s);
    QCOMPARE(about.bugAddress(), u"https://github.com/Istarlabs/istar-example/issues"_s);
    QCOMPARE(about.organizationDomain(), u"kurokyuu.net"_s);
    QCOMPARE(about.authors().size(), 1);
    QCOMPARE(about.authors().first().name(), u"Pascal Klose"_s);
    QCOMPARE(about.licenses().first().key(), KAboutLicense::MIT);
}

void KirigamiTest::aPortListsTheEarlierAuthorsFirst()
{
    const KAboutData about = Istar::Kirigami::aboutData(
        {
            .componentName = u"istar-port"_s,
            .displayName = u"Port"_s,
            .version = u"0.1.0"_s,
            .shortDescription = u"A port"_s,
            .licence = KAboutLicense::GPL_V3,
            .repository = u"istar-port"_s,
            .copyrightStatement = u"© 2019 Someone Else, © 2026 Pascal Klose"_s,
        },
        {KAboutPerson(u"Someone Else"_s, u"Original"_s)}, u"Qt and Kirigami port"_s);

    QCOMPARE(about.authors().size(), 2);
    QCOMPARE(about.authors().at(0).name(), u"Someone Else"_s);
    QCOMPARE(about.authors().at(0).task(), u"Original"_s);
    QCOMPARE(about.authors().at(1).name(), u"Pascal Klose"_s);
    QCOMPARE(about.authors().at(1).task(), u"Qt and Kirigami port"_s);
}

void KirigamiTest::taskProgressNamesTheDesktopEntry_data()
{
    QTest::addColumn<QString>("entry");

    QTest::newRow("bare") << u"net.kurokyuu.istar-countdown"_s;
    QTest::newRow("with suffix") << u"net.kurokyuu.istar-countdown.desktop"_s;
}

void KirigamiTest::taskProgressNamesTheDesktopEntry()
{
    QFETCH(QString, entry);

    const QDBusMessage message = Istar::Kirigami::taskProgressMessage(entry, 0.25, true);

    QCOMPARE(message.type(), QDBusMessage::SignalMessage);
    QCOMPARE(message.interface(), u"com.canonical.Unity.LauncherEntry"_s);
    QCOMPARE(message.member(), u"Update"_s);
    QCOMPARE(message.arguments().first().toString(), u"application://net.kurokyuu.istar-countdown.desktop"_s);

    const QVariantMap properties = message.arguments().at(1).toMap();
    QCOMPARE(properties.value(u"progress"_s).toDouble(), 0.25);
    QCOMPARE(properties.value(u"progress-visible"_s).toBool(), true);
}

void KirigamiTest::taskProgressStaysWithinZeroAndOne()
{
    const auto progressOf = [](double progress)
    {
        return Istar::Kirigami::taskProgressMessage(u"x"_s, progress, true)
            .arguments()
            .at(1)
            .toMap()
            .value(u"progress"_s)
            .toDouble();
    };

    QCOMPARE(progressOf(-0.5), 0.0);
    QCOMPARE(progressOf(1.5), 1.0);
}

QTEST_GUILESS_MAIN(KirigamiTest)

#include "kirigamitest.moc"
