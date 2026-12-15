// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include <istar/core/byteunitconverter.h>

#include <QTest>

using namespace Qt::StringLiterals;
using Istar::ByteUnitConverter;
using Istar::ByteUnitSizeType;

static_assert(ByteUnitConverter::fromGigabytes(2).totalBytes == 2'000'000'000);
static_assert(ByteUnitConverter::fromExbibytes(1).totalBytes == qint64{1} << 60);

class ByteUnitConverterTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void everyFactoryUsesItsOwnUnit();
    void findsTheBestUnit();
    void formats();
    void calculates();
    void parses();
    void parsesInTheGivenLocale();
    void rejectsWhatIsNotASize_data();
    void rejectsWhatIsNotASize();
};

void ByteUnitConverterTest::everyFactoryUsesItsOwnUnit()
{
    QCOMPARE(ByteUnitConverter::fromBytes(1).toString(), u"1.00 B"_s);
    QCOMPARE(ByteUnitConverter::fromKilobytes(1).toString(), u"1.00 KB"_s);
    QCOMPARE(ByteUnitConverter::fromMegabytes(1).toString(), u"1.00 MB"_s);
    QCOMPARE(ByteUnitConverter::fromGigabytes(1).toString(), u"1.00 GB"_s);
    QCOMPARE(ByteUnitConverter::fromTerabytes(1).toString(), u"1.00 TB"_s);
    QCOMPARE(ByteUnitConverter::fromPetabytes(1).toString(), u"1.00 PB"_s);
    QCOMPARE(ByteUnitConverter::fromExabytes(1).toString(), u"1.00 EB"_s);
    QCOMPARE(ByteUnitConverter::fromKibibytes(1).toString(true), u"1.00 KiB"_s);
    QCOMPARE(ByteUnitConverter::fromMebibytes(1).toString(true), u"1.00 MiB"_s);
    QCOMPARE(ByteUnitConverter::fromGibibytes(1).toString(true), u"1.00 GiB"_s);
    QCOMPARE(ByteUnitConverter::fromTebibytes(1).toString(true), u"1.00 TiB"_s);
    QCOMPARE(ByteUnitConverter::fromPebibytes(1).toString(true), u"1.00 PiB"_s);
    QCOMPARE(ByteUnitConverter::fromExbibytes(1).toString(true), u"1.00 EiB"_s);
}

void ByteUnitConverterTest::findsTheBestUnit()
{
    QCOMPARE(ByteUnitConverter::fromMegabytes(512).findBestUnit(false), ByteUnitSizeType::Megabyte);
    QCOMPARE(ByteUnitConverter::fromBytes(1023).findBestUnit(true), ByteUnitSizeType::Byte);
    QCOMPARE(ByteUnitConverter::fromBytes(0).findBestUnit(false), ByteUnitSizeType::Byte);
}

void ByteUnitConverterTest::formats()
{
    QCOMPARE(ByteUnitConverter::fromMegabytes(1500).toString(), u"1.50 GB"_s);
    QCOMPARE(ByteUnitConverter::fromMegabytes(1500).format(ByteUnitSizeType::Megabyte, 0), u"1500 MB"_s);
}

void ByteUnitConverterTest::calculates()
{
    const auto small = ByteUnitConverter::fromBytes(100);
    const auto large = ByteUnitConverter::fromBytes(200);

    QCOMPARE((small + large).totalBytes, 300);
    QCOMPARE((large - small).totalBytes, 100);
    QCOMPARE((small - large).totalBytes, 0);
    QCOMPARE((small * 3).totalBytes, 300);
    QCOMPARE((large / 3).totalBytes, 66);
    QVERIFY(small < large);
}

void ByteUnitConverterTest::parses()
{
    QCOMPARE(ByteUnitConverter::parse(u"1024"), ByteUnitConverter::fromBytes(1024));
    QCOMPARE(ByteUnitConverter::parse(u"10MB"), ByteUnitConverter::fromMegabytes(10));
    QCOMPARE(ByteUnitConverter::parse(u"  512 kb "), ByteUnitConverter::fromKilobytes(512));
    QCOMPARE(ByteUnitConverter::parse(u"1.5 GiB"), ByteUnitConverter::fromMebibytes(1536));
    QCOMPARE(ByteUnitConverter::parse(u"2g"), ByteUnitConverter::fromGigabytes(2));
    QCOMPARE(ByteUnitConverter::parse(u"7 bytes"), ByteUnitConverter::fromBytes(7));
    QCOMPARE(ByteUnitConverter::parse(u"0"), ByteUnitConverter::fromBytes(0));
}

void ByteUnitConverterTest::parsesInTheGivenLocale()
{
    const QLocale german(QLocale::German, QLocale::Germany);

    QCOMPARE(ByteUnitConverter::parse(u"1,5 GB", german), ByteUnitConverter::fromMegabytes(1500));
    QCOMPARE(ByteUnitConverter::parse(u"1.5 GB", german), std::nullopt);
}

void ByteUnitConverterTest::rejectsWhatIsNotASize_data()
{
    QTest::addColumn<QString>("text");

    for (const char* text :
         {"", "   ", "MB", "ten MB", "10 XB", "-1 KB", "nan", "nan MB", "inf", "inf MB", "1e400", "8 EiB", "10 EB"})
    {
        QTest::addRow("'%s'", text) << QString::fromLatin1(text);
    }
}

void ByteUnitConverterTest::rejectsWhatIsNotASize()
{
    QFETCH(const QString, text);

    QVERIFY(!ByteUnitConverter::parse(text));
}

QTEST_GUILESS_MAIN(ByteUnitConverterTest)

#include "byteunitconvertertest.moc"
