// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QDateTime>
#include <QTimeZone>

#include <algorithm>
#include <optional>
#include <utility>

namespace Istar
{
    /// The time between two moments as a calendar counts it: "2 years, 3 months, 5 days and 4 hours". Holds numbers
    /// only; the words are the application's to translate.
    struct CalendarDifference
    {
        /// `to` lies before `from`. The numbers below are never negative.
        bool past = false;
        int years = 0;
        int months = 0;
        int days = 0;
        /// Can be 24: the day on which the clocks go back has 25 hours.
        int hours = 0;
        int minutes = 0;
        int seconds = 0;

        bool operator==(const CalendarDifference&) const = default;

        /// Counts in the time zone of the earlier moment, whole months first, then whole days. A month that is too
        /// short ends on its last day, so 31 January to 28 February is one month. Nothing when a moment is invalid.
        [[nodiscard]] static std::optional<CalendarDifference> between(const QDateTime& from, const QDateTime& to)
        {
            if (!from.isValid() || !to.isValid())
            {
                return std::nullopt;
            }

            CalendarDifference result;
            result.past = to < from;

            const QDateTime start = result.past ? to : from;
            const QDateTime end = (result.past ? from : to).toTimeZone(start.timeRepresentation());

            // Always counted from the start: month by month, a short February would move every later month to the 28th.
            const int calendarMonths =
                ((end.date().year() - start.date().year()) * 12) + end.date().month() - start.date().month();
            const auto [months, afterMonths] = furthest(start, end, calendarMonths, [&start](qint64 count)
                                                        { return start.addMonths(static_cast<int>(count)); });
            const auto [days, afterDays] =
                furthest(afterMonths, end, afterMonths.date().daysTo(end.date()),
                         [&afterMonths](qint64 count) { return afterMonths.addDays(count); });

            const auto seconds = static_cast<int>(std::max<qint64>(0, afterDays.msecsTo(end)) / 1000);

            result.years = static_cast<int>(months / 12);
            result.months = static_cast<int>(months % 12);
            result.days = static_cast<int>(days);
            result.hours = seconds / 3600;
            result.minutes = seconds / 60 % 60;
            result.seconds = seconds % 60;
            return result;
        }

    private:
        /// The dates alone count one step too many when the time of day has not been reached yet.
        template <typename Advance>
        static std::pair<qint64, QDateTime> furthest(const QDateTime& start, const QDateTime& end, qint64 count,
                                                     Advance advance)
        {
            if (count > 0 && advance(count) > end)
            {
                --count;
            }

            return count > 0 ? std::pair{count, advance(count)} : std::pair{qint64{0}, start};
        }
    };
} // namespace Istar
