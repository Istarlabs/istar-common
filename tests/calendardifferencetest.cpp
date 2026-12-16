// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include <istar/core/calendardifference.h>

#include <QTest>
#include <QTimeZone>

using namespace Qt::StringLiterals;
using Istar::CalendarDifference;

class CalendarDifferenceTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void countsAsTheCalendarDoes_data();
    void countsAsTheCalendarDoes();
    void knowsThePast();
    void followsTheClockChange();
    void comparesMomentsAcrossTimeZones();
    void anInvalidMomentHasNoDifference();
};

void CalendarDifferenceTest::countsAsTheCalendarDoes_data()
{
    QTest::addColumn<QString>("from");
    QTest::addColumn<QString>("to");
    QTest::addColumn<CalendarDifference>("expected");

    QTest::newRow("same moment") << u"2026-05-01T12:00:00Z"_s << u"2026-05-01T12:00:00Z"_s << CalendarDifference{};
    QTest::newRow("two hours over midnight")
        << u"2026-12-16T23:00:00Z"_s << u"2026-12-17T01:00:00Z"_s << CalendarDifference{.hours = 2};
    QTest::newRow("every field") << u"2024-01-10T08:00:00Z"_s << u"2026-04-15T12:30:05Z"_s
                                 << CalendarDifference{
                                        .years = 2, .months = 3, .days = 5, .hours = 4, .minutes = 30, .seconds = 5};
    QTest::newRow("a second short of a year")
        << u"2025-03-01T00:00:00Z"_s << u"2026-02-28T23:59:59Z"_s
        << CalendarDifference{.months = 11, .days = 27, .hours = 23, .minutes = 59, .seconds = 59};
    QTest::newRow("over a short February")
        << u"2026-01-31T00:00:00Z"_s << u"2026-03-01T00:00:00Z"_s << CalendarDifference{.months = 1, .days = 1};
    QTest::newRow("a short February moves no later month")
        << u"2026-01-31T00:00:00Z"_s << u"2026-03-31T00:00:00Z"_s << CalendarDifference{.months = 2};
    QTest::newRow("from a leap day") << u"2024-02-29T00:00:00Z"_s << u"2025-02-28T00:00:00Z"_s
                                     << CalendarDifference{.years = 1};
}

void CalendarDifferenceTest::countsAsTheCalendarDoes()
{
    QFETCH(QString, from);
    QFETCH(QString, to);
    QFETCH(CalendarDifference, expected);

    const auto difference =
        CalendarDifference::between(QDateTime::fromString(from, Qt::ISODate), QDateTime::fromString(to, Qt::ISODate));

    QVERIFY(difference);
    QCOMPARE(*difference, expected);
}

void CalendarDifferenceTest::knowsThePast()
{
    const auto difference = CalendarDifference::between(QDateTime::fromString(u"2026-03-01T00:00:00Z"_s, Qt::ISODate),
                                                        QDateTime::fromString(u"2026-01-31T00:00:00Z"_s, Qt::ISODate));

    QCOMPARE(difference, (CalendarDifference{.past = true, .months = 1, .days = 1}));
}

void CalendarDifferenceTest::followsTheClockChange()
{
    const QTimeZone berlin("Europe/Berlin");

    if (!berlin.isValid())
    {
        QSKIP("no time zone data");
    }

    // 29 March 2026 has 23 hours and 25 October 25; from noon to noon both are one day.
    const auto noon = [&berlin](QDate date) { return QDateTime(date, QTime(12, 0), berlin); };

    QCOMPARE(CalendarDifference::between(noon({2026, 3, 28}), noon({2026, 3, 29})), CalendarDifference{.days = 1});
    QCOMPARE(CalendarDifference::between(noon({2026, 10, 24}), noon({2026, 10, 25})), CalendarDifference{.days = 1});

    const QDateTime midnight(QDate(2026, 10, 25), QTime(0, 0), berlin);
    QCOMPARE(CalendarDifference::between(midnight, midnight.addSecs(24LL * 3600)), CalendarDifference{.hours = 24});
}

void CalendarDifferenceTest::comparesMomentsAcrossTimeZones()
{
    QCOMPARE(CalendarDifference::between(QDateTime::fromString(u"2026-05-01T12:00:00+02:00"_s, Qt::ISODate),
                                         QDateTime::fromString(u"2026-05-01T12:00:00Z"_s, Qt::ISODate)),
             CalendarDifference{.hours = 2});
}

void CalendarDifferenceTest::anInvalidMomentHasNoDifference()
{
    QVERIFY(!CalendarDifference::between({}, QDateTime::currentDateTime()));
    QVERIFY(!CalendarDifference::between(QDateTime::currentDateTime(), {}));
}

QTEST_GUILESS_MAIN(CalendarDifferenceTest)

#include "calendardifferencetest.moc"
