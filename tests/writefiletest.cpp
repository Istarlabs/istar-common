// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include <istar/core/writefile.h>

#include <QTemporaryDir>
#include <QTest>

using namespace Qt::StringLiterals;

class WriteFileTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void createsTheFolderAndReplacesTheFile();
    void aFailureGivesAReason();

private:
    static QByteArray contentOf(const QString& path)
    {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    }
};

void WriteFileTest::createsTheFolderAndReplacesTheFile()
{
    const QTemporaryDir directory;
    const QString path = directory.filePath(u"new/folder/file.txt"_s);

    QCOMPARE(Istar::writeFile(path, "a longer first text"), QString());
    QCOMPARE(contentOf(path), "a longer first text");

    QCOMPARE(Istar::writeFile(path, "second"), QString());
    QCOMPARE(contentOf(path), "second");
}

void WriteFileTest::aFailureGivesAReason()
{
    const QTemporaryDir directory;
    const QString file = directory.filePath(u"file"_s);

    QCOMPARE(Istar::writeFile(file, "kept"), QString());

    // A file where the folder should be, and a folder where the file should be.
    QVERIFY(!Istar::writeFile(file + u"/below"_s, "lost").isEmpty());
    QVERIFY(!Istar::writeFile(directory.path(), "lost").isEmpty());
    QCOMPARE(contentOf(file), "kept");
}

QTEST_GUILESS_MAIN(WriteFileTest)

#include "writefiletest.moc"
