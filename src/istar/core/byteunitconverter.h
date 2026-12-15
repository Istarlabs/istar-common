// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QLatin1StringView>
#include <QLocale>
#include <QString>
#include <QStringView>
#include <QtAssert>
#include <algorithm>
#include <array>
#include <cmath>
#include <compare>
#include <optional>
#include <qbytearrayview.h>
#include <qstringview.h>
#include <qtypes.h>
#include <span>
#include <utility>

namespace Istar
{
    using namespace Qt::StringLiterals;
    enum class ByteUnitSizeType
    {
        Byte,
        Kilobyte,
        Megabyte,
        Gigabyte,
        Terabyte,
        Petabyte,
        Exabyte,

        // Binary units (1024-based)
        Kibibyte,
        Mebibyte,
        Gibibyte,
        Tebibyte,
        Pebibyte,
        Exbibyte,
    };

    struct ByteUnitConverter
    {
        qint64 totalBytes;
        constexpr explicit ByteUnitConverter(qint64 total) noexcept : totalBytes(total)
        {
        }
        // methods
        constexpr auto operator<=>(const ByteUnitConverter& other) const noexcept
        {
            return totalBytes <=> other.totalBytes;
        }
        constexpr auto operator==(const ByteUnitConverter& other) const noexcept
        {
            return totalBytes == other.totalBytes;
        }

        constexpr ByteUnitConverter operator+(const ByteUnitConverter& other) const noexcept
        {
            return fromBytes(totalBytes + other.totalBytes);
        }

        /// Stops at zero: a size is never negative.
        constexpr ByteUnitConverter operator-(const ByteUnitConverter& other) const noexcept
        {
            return fromBytes(std::max(qint64{0}, totalBytes - other.totalBytes));
        }

        constexpr ByteUnitConverter operator*(qint64 multiplier) const noexcept
        {
            return fromBytes(totalBytes * multiplier);
        }

        /// The divisor must not be zero.
        constexpr ByteUnitConverter operator/(qint64 divisor) const noexcept
        {
            return fromBytes(totalBytes / divisor);
        }

        static constexpr ByteUnitConverter fromBytes(qint64 value) noexcept
        {
            return ByteUnitConverter(value);
        }

        static constexpr ByteUnitConverter fromUnit(qint64 value, ByteUnitSizeType type)
        {
            return fromBytes(value * factor(type));
        }

        static constexpr ByteUnitConverter fromKilobytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Kilobyte);
        }

        static constexpr ByteUnitConverter fromMegabytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Megabyte);
        }

        static constexpr ByteUnitConverter fromGigabytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Gigabyte);
        }

        static constexpr ByteUnitConverter fromTerabytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Terabyte);
        }

        static constexpr ByteUnitConverter fromPetabytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Petabyte);
        }

        static constexpr ByteUnitConverter fromExabytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Exabyte);
        }

        static constexpr ByteUnitConverter fromKibibytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Kibibyte);
        }

        static constexpr ByteUnitConverter fromMebibytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Mebibyte);
        }

        static constexpr ByteUnitConverter fromGibibytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Gibibyte);
        }

        static constexpr ByteUnitConverter fromTebibytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Tebibyte);
        }

        static constexpr ByteUnitConverter fromPebibytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Pebibyte);
        }

        static constexpr ByteUnitConverter fromExbibytes(qint64 value)
        {
            return fromUnit(value, ByteUnitSizeType::Exbibyte);
        }

        [[nodiscard]] constexpr ByteUnitSizeType findBestUnit(bool useBinary) const noexcept
        {
            const std::span<const ByteUnitSizeType> t = useBinary
                ? std::span<const ByteUnitSizeType>{reverseOrderedBinaryUnits}
                : std::span<const ByteUnitSizeType>{reverseOrderedUnits};

            auto it = std::ranges::find_if(t, [&](ByteUnitSizeType x) { return totalBytes >= factor(x); });

            return (it != t.end()) ? *it : ByteUnitSizeType::Byte;
        }

        [[nodiscard]] QString format(ByteUnitSizeType unit, int decimals = 2) const
        {
            const double value = static_cast<double>(totalBytes) / static_cast<double>(factor(unit));

            return QString::number(value, 'f', decimals) + u' ' + symbol(unit);
        }

        /// In the largest unit that fits, with two decimals: "1.50 GB", or "1.40 GiB" in binary units.
        [[nodiscard]] QString toString(bool useBinary = false) const
        {
            return format(findBestUnit(useBinary));
        }

        /// A size with an optional unit in any case: "10MB", "1.5 GiB", "512kb", or "1024" for bytes. Nothing when the
        /// text is not a size, is negative or does not fit. Text that a user typed takes the user's locale; the
        /// default reads a configuration file or a command line the same way on every machine.
        [[nodiscard]] static std::optional<ByteUnitConverter> parse(QStringView input,
                                                                    const QLocale& locale = QLocale::c())
        {
            const QStringView text = input.trimmed();
            QStringView number = text;

            while (!number.isEmpty() && number.back().isLetter())
            {
                number.chop(1);
            }

            const QStringView suffix = text.sliced(number.size());
            const std::optional<ByteUnitSizeType> unit =
                suffix.isEmpty() ? ByteUnitSizeType::Byte : unitFromSymbol(suffix);

            if (!unit)
            {
                return std::nullopt;
            }

            bool isNumber = false;
            const double value = locale.toDouble(number.trimmed(), &isNumber);
            const double total = value * static_cast<double>(factor(*unit));

            // 2^63 is the first double past qint64; its maximum itself has no exact double.
            if (!isNumber || std::isnan(total) || total < 0.0 || total >= 0x1p63)
            {
                return std::nullopt;
            }

            return fromBytes(static_cast<qint64>(total));
        }

        constexpr static std::array<ByteUnitSizeType, 7> reverseOrderedBinaryUnits{
            ByteUnitSizeType::Exbibyte, ByteUnitSizeType::Pebibyte, ByteUnitSizeType::Tebibyte,
            ByteUnitSizeType::Gibibyte, ByteUnitSizeType::Mebibyte, ByteUnitSizeType::Kibibyte,
            ByteUnitSizeType::Byte};

        constexpr static std::array<ByteUnitSizeType, 7> reverseOrderedUnits{
            ByteUnitSizeType::Exabyte,  ByteUnitSizeType::Petabyte, ByteUnitSizeType::Terabyte,
            ByteUnitSizeType::Gigabyte, ByteUnitSizeType::Megabyte, ByteUnitSizeType::Kilobyte,
            ByteUnitSizeType::Byte};

        /// How many bytes one of the unit is.
        constexpr static qint64 factor(ByteUnitSizeType unit) noexcept
        {
            switch (unit)
            {
                case ByteUnitSizeType::Byte:
                    return 1;
                case ByteUnitSizeType::Kilobyte:
                    return 1'000;
                case ByteUnitSizeType::Megabyte:
                    return 1'000'000;
                case ByteUnitSizeType::Gigabyte:
                    return 1'000'000'000;
                case ByteUnitSizeType::Terabyte:
                    return 1'000'000'000'000;
                case ByteUnitSizeType::Petabyte:
                    return 1'000'000'000'000'000;
                case ByteUnitSizeType::Exabyte:
                    return 1'000'000'000'000'000'000;
                case ByteUnitSizeType::Kibibyte:
                    return 1'024;
                case ByteUnitSizeType::Mebibyte:
                    return 1'048'576;
                case ByteUnitSizeType::Gibibyte:
                    return 1'073'741'824;
                case ByteUnitSizeType::Tebibyte:
                    return 1'099'511'627'776;
                case ByteUnitSizeType::Pebibyte:
                    return 1'125'899'906'842'624;
                case ByteUnitSizeType::Exbibyte:
                    return 1'152'921'504'606'846'976;
            }

            Q_UNREACHABLE_RETURN(0);
        }

        constexpr static QLatin1StringView symbol(ByteUnitSizeType unit) noexcept
        {
            switch (unit)
            {
                case ByteUnitSizeType::Byte:
                    return "B"_L1;
                case ByteUnitSizeType::Kilobyte:
                    return "KB"_L1;
                case ByteUnitSizeType::Megabyte:
                    return "MB"_L1;
                case ByteUnitSizeType::Gigabyte:
                    return "GB"_L1;
                case ByteUnitSizeType::Terabyte:
                    return "TB"_L1;
                case ByteUnitSizeType::Petabyte:
                    return "PB"_L1;
                case ByteUnitSizeType::Exabyte:
                    return "EB"_L1;
                case ByteUnitSizeType::Kibibyte:
                    return "KiB"_L1;
                case ByteUnitSizeType::Mebibyte:
                    return "MiB"_L1;
                case ByteUnitSizeType::Gibibyte:
                    return "GiB"_L1;
                case ByteUnitSizeType::Tebibyte:
                    return "TiB"_L1;
                case ByteUnitSizeType::Pebibyte:
                    return "PiB"_L1;
                case ByteUnitSizeType::Exbibyte:
                    return "EiB"_L1;
            }

            Q_UNREACHABLE_RETURN({});
        }

        /// Ignores case: "MB", "mb" and "Mb" are all megabytes.
        static std::optional<ByteUnitSizeType> unitFromSymbol(QStringView text) noexcept
        {
            for (const auto& [k, v] : unitSymbols)
            {
                if (text.compare(k, Qt::CaseInsensitive) == 0)
                {
                    return v;
                }
            }

            return std::nullopt;
        }

        constexpr static std::array<std::pair<QLatin1StringView, ByteUnitSizeType>, 21> unitSymbols{
            {{"B"_L1, ByteUnitSizeType::Byte},       {"BYTE"_L1, ByteUnitSizeType::Byte},
             {"BYTES"_L1, ByteUnitSizeType::Byte},   {"K"_L1, ByteUnitSizeType::Kilobyte},
             {"KB"_L1, ByteUnitSizeType::Kilobyte},  {"M"_L1, ByteUnitSizeType::Megabyte},
             {"MB"_L1, ByteUnitSizeType::Megabyte},  {"G"_L1, ByteUnitSizeType::Gigabyte},
             {"GB"_L1, ByteUnitSizeType::Gigabyte},  {"T"_L1, ByteUnitSizeType::Terabyte},
             {"TB"_L1, ByteUnitSizeType::Terabyte},  {"P"_L1, ByteUnitSizeType::Petabyte},
             {"PB"_L1, ByteUnitSizeType::Petabyte},  {"E"_L1, ByteUnitSizeType::Exabyte},
             {"EB"_L1, ByteUnitSizeType::Exabyte},   {"KIB"_L1, ByteUnitSizeType::Kibibyte},
             {"MIB"_L1, ByteUnitSizeType::Mebibyte}, {"GIB"_L1, ByteUnitSizeType::Gibibyte},
             {"TIB"_L1, ByteUnitSizeType::Tebibyte}, {"PIB"_L1, ByteUnitSizeType::Pebibyte},
             {"EIB"_L1, ByteUnitSizeType::Exbibyte}}};
    };
}; // namespace Istar
