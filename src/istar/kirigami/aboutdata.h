// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#pragma once

#include <KAboutData>

#include <QString>

namespace Istar::Kirigami
{
    /// What differs between the Istarlabs applications' About data; aboutData() fills in what they share.
    struct AboutInfo
    {
        /// The program's name on the command line and in paths, e.g. "istar-countdown".
        QString componentName;
        /// Translated by the caller: aboutData() runs no i18n() of its own.
        QString displayName;
        QString version;
        QString shortDescription;
        KAboutLicense::LicenseKey licence = KAboutLicense::GPL_V3;
        /// The repository under github.com/Istarlabs; the homepage and the bug address follow from it.
        QString repository;
        /// "© 2026 Pascal Klose": the years are the code's, not the clock's, so the caller writes them.
        QString copyrightStatement;
    };

    /// KAboutData with Pascal Klose as author, kurokyuu.net as organisation domain and the repository as homepage and
    /// bug address - the default would send bug reports to bugs.kde.org. The caller adds what is its own (further
    /// authors, components, the desktop file name) and makes it the application data.
    KAboutData aboutData(const AboutInfo& info);
} // namespace Istar::Kirigami
