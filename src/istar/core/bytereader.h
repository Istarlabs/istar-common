// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QByteArrayView>
#include <QString>
#include <QtEndian>

#include <array>
#include <concepts>
#include <cstddef>
#include <cstring>
#include <type_traits>

namespace Istar
{
    /// A number that is read byte for byte: an integer or a floating point type, but not bool, whose bytes may hold
    /// any value.
    template <typename T>
    concept ReadableNumber = std::is_arithmetic_v<T> && !std::same_as<T, bool>;

    /// Reads little-endian values front to back from bytes it does not own: a network datagram, a file read into
    /// memory. A read that would run past the end returns a zero value and marks the reader failed, and every read
    /// after that fails as well - so a caller reads a whole record and checks failed() once, at the end.
    class ByteReader
    {
    public:
        /// The bytes have to outlive the reader.
        explicit ByteReader(QByteArrayView data) : m_data(data)
        {
        }

        [[nodiscard]] bool failed() const
        {
            return m_failed;
        }

        /// Every read so far was within the bytes.
        [[nodiscard]] bool ok() const
        {
            return !m_failed;
        }

        [[nodiscard]] bool atEnd() const
        {
            return m_position >= m_data.size();
        }

        [[nodiscard]] qsizetype position() const
        {
            return m_position;
        }

        [[nodiscard]] qsizetype remaining() const
        {
            return m_data.size() - m_position;
        }

        /// Marks the reader failed although the bytes were there: a value that no intact record holds. Every read
        /// after this fails, as after running past the end.
        void fail()
        {
            m_failed = true;
        }

        template <ReadableNumber T>
        T read()
        {
            T value{};
            const QByteArrayView bytes = take(sizeof(T));

            if (bytes.isEmpty())
            {
                return value;
            }

            std::memcpy(&value, bytes.data(), sizeof(T));
            return qFromLittleEndian(value);
        }

        /// An enumeration, stored as its underlying type. The value is not checked against the enumerators.
        template <typename Enum>
            requires std::is_enum_v<Enum>
        Enum readEnum()
        {
            return static_cast<Enum>(read<std::underlying_type_t<Enum>>());
        }

        /// One byte; anything but 0 is true.
        bool readBool()
        {
            return read<quint8>() != 0;
        }

        template <ReadableNumber T, std::size_t Count>
        std::array<T, Count> readArray()
        {
            std::array<T, Count> values{};

            for (T& value : values)
            {
                value = read<T>();
            }

            return values;
        }

        /// The next `count` bytes as they are, empty when they are not all there.
        QByteArrayView readBytes(qsizetype count)
        {
            return take(count);
        }

        void skip(qsizetype count)
        {
            take(count);
        }

        /// `length` bytes of UTF-8.
        QString readUtf8(qsizetype length)
        {
            return QString::fromUtf8(take(length));
        }

        /// A length of type `Length`, then that many bytes of UTF-8.
        template <std::unsigned_integral Length>
        QString readPrefixedUtf8()
        {
            const Length length = read<Length>();

            if (m_failed || length > static_cast<std::make_unsigned_t<qsizetype>>(remaining()))
            {
                m_failed = true;
                return {};
            }

            return readUtf8(static_cast<qsizetype>(length));
        }

        /// A field of `size` bytes holding UTF-8 that ends at the first zero byte, or at the end of the field.
        QString readFixedUtf8(qsizetype size)
        {
            const QByteArrayView field = take(size);
            const qsizetype end = field.indexOf('\0');

            return QString::fromUtf8(end < 0 ? field : field.first(end));
        }

    private:
        /// The next `count` bytes, or none and the reader failed when they are not all there.
        QByteArrayView take(qsizetype count)
        {
            if (m_failed || count < 0 || count > remaining())
            {
                m_failed = true;
                return {};
            }

            const QByteArrayView bytes = m_data.sliced(m_position, count);
            m_position += count;
            return bytes;
        }

        QByteArrayView m_data;
        qsizetype m_position = 0;
        bool m_failed = false;
    };
} // namespace Istar
