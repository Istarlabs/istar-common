// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include <istar/core/bytereader.h>

#include <QTest>

using namespace Qt::StringLiterals;

namespace
{
    enum class Colour : quint16
    {
        Red = 1,
        Blue = 0x0302,
    };

    /// The bytes of `value`, little-endian, as a datagram would carry them.
    template <typename T>
    QByteArray littleEndian(T value)
    {
        QByteArray bytes(sizeof(T), '\0');
        qToLittleEndian(value, bytes.data());
        return bytes;
    }
} // namespace

class ByteReaderTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void readsNumbersLittleEndian();
    void readsEnumsBoolsAndArrays();
    void readsTexts();
    void aFixedFieldWithoutZeroIsReadWhole();
    void runningPastTheEndFailsAndStaysFailed();
    void aLengthBeyondTheDataFails();
    void aCallerCanFailTheReader();
    void negativeCountsFail();
};

void ByteReaderTest::readsNumbersLittleEndian()
{
    const QByteArray data = littleEndian<qint32>(-5) + littleEndian<quint16>(0xBEEF) +
        littleEndian<quint64>(1ULL << 40) + littleEndian<float>(1.5F) + littleEndian<double>(-2.25);
    Istar::ByteReader reader(data);

    QCOMPARE(reader.read<qint32>(), -5);
    QCOMPARE(reader.read<quint16>(), quint16(0xBEEF));
    QCOMPARE(reader.read<quint64>(), 1ULL << 40);
    QCOMPARE(reader.read<float>(), 1.5F);
    QCOMPARE(reader.read<double>(), -2.25);
    QVERIFY(reader.ok());
    QVERIFY(reader.atEnd());
    QCOMPARE(reader.position(), data.size());
}

void ByteReaderTest::readsEnumsBoolsAndArrays()
{
    const QByteArray data =
        littleEndian<quint16>(0x0302) + QByteArray("\x00\x07", 2) + littleEndian<qint16>(1) + littleEndian<qint16>(-2);
    Istar::ByteReader reader(data);

    QCOMPARE(reader.readEnum<Colour>(), Colour::Blue);
    QCOMPARE(reader.readBool(), false);
    QCOMPARE(reader.readBool(), true);

    const auto values = reader.readArray<qint16, 2>();
    QCOMPARE(values[0], qint16(1));
    QCOMPARE(values[1], qint16(-2));
    QVERIFY(reader.ok());
}

void ByteReaderTest::readsTexts()
{
    const QByteArray data =
        littleEndian<quint16>(5) + "Monza" + littleEndian<quint32>(6) + "Grüne" + QByteArray("Spa\0xyz\0\0", 9) + "abc";
    Istar::ByteReader reader(data);

    QCOMPARE(reader.readPrefixedUtf8<quint16>(), u"Monza"_s);
    QCOMPARE(reader.readPrefixedUtf8<quint32>(), u"Grüne"_s);
    QCOMPARE(reader.readFixedUtf8(9), u"Spa"_s);
    QCOMPARE(reader.remaining(), 3);
    QCOMPARE(reader.readUtf8(3), u"abc"_s);
    QVERIFY(reader.ok());
}

void ByteReaderTest::aFixedFieldWithoutZeroIsReadWhole()
{
    Istar::ByteReader reader(QByteArrayView("Imola"));

    QCOMPARE(reader.readFixedUtf8(5), u"Imola"_s);
    QVERIFY(reader.ok());
}

void ByteReaderTest::runningPastTheEndFailsAndStaysFailed()
{
    const QByteArray data = littleEndian<quint16>(7) + QByteArray(1, 'x');
    Istar::ByteReader reader(data);

    QCOMPARE(reader.read<quint16>(), quint16(7));
    QCOMPARE(reader.read<quint32>(), 0U);
    QVERIFY(reader.failed());

    // The byte that is still there is not read once the reader has failed.
    QCOMPARE(reader.read<quint8>(), quint8(0));
    QCOMPARE(reader.readUtf8(1), QString());
    QVERIFY(reader.failed());
}

void ByteReaderTest::aLengthBeyondTheDataFails()
{
    const QByteArray data = littleEndian<quint32>(0xFFFFFFFF) + "short";
    Istar::ByteReader reader(data);

    QCOMPARE(reader.readPrefixedUtf8<quint32>(), QString());
    QVERIFY(reader.failed());
}

void ByteReaderTest::aCallerCanFailTheReader()
{
    const QByteArray data = littleEndian<quint32>(1) + littleEndian<quint32>(2);
    Istar::ByteReader reader(data);

    QCOMPARE(reader.read<quint32>(), 1U);
    reader.fail();
    QCOMPARE(reader.read<quint32>(), 0U);
    QVERIFY(reader.failed());
}

void ByteReaderTest::negativeCountsFail()
{
    Istar::ByteReader reader(QByteArrayView("data"));

    reader.skip(-1);
    QVERIFY(reader.failed());
    QCOMPARE(reader.position(), 0);
}

QTEST_GUILESS_MAIN(ByteReaderTest)

#include "bytereadertest.moc"
