// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QByteArrayView>
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>
#include <QString>

namespace Istar
{
    /// Writes the whole file or leaves the one that is there untouched: the bytes go to a temporary file that then
    /// takes its place. A missing folder is created. Empty when it worked, otherwise the system's reason, for the
    /// caller to put into a sentence of its own.
    [[nodiscard]] inline QString writeFile(const QString& path, QByteArrayView data)
    {
        // Not checked: when the folder cannot be made, opening the file fails and says why.
        QDir().mkpath(QFileInfo(path).absolutePath());

        QSaveFile file(path);

        if (!file.open(QIODevice::WriteOnly) || file.write(data.data(), data.size()) != data.size() || !file.commit())
        {
            return file.errorString();
        }

        return {};
    }
} // namespace Istar
