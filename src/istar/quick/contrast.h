// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace Istar::Quick
{
    /// Colours that text can be read in, whatever colour scheme the desktop has.
    class Contrast : public QObject
    {
        Q_OBJECT
        QML_ELEMENT
        QML_SINGLETON

    public:
        using QObject::QObject;

        /// The contrast of two opaque colours as WCAG defines it, from 1 to 21.
        Q_INVOKABLE static double ratio(const QColor& first, const QColor& second);

        /// `color`, mixed with black or white only as far as text in it needs to have a contrast of 4.5:1 on
        /// `background` (WCAG AA). A colour that already has it stays as it is.
        Q_INVOKABLE static QColor readable(const QColor& color, const QColor& background);
    };
} // namespace Istar::Quick
