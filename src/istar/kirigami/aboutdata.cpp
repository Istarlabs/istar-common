// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include "istar/kirigami/aboutdata.h"

using namespace Qt::StringLiterals;

namespace Istar::Kirigami
{
    namespace
    {
        constexpr auto Author = "Pascal Klose"_L1;
        constexpr auto AuthorEmail = "istarlabs_dev@proton.me"_L1;
        constexpr auto OrganisationDomain = "kurokyuu.net";
        constexpr auto GitHubOrganisation = "https://github.com/Istarlabs/"_L1;
    } // namespace

    KAboutData aboutData(const AboutInfo& info, const QList<KAboutPerson>& earlierAuthors, const QString& authorTask)
    {
        const QString homepage = GitHubOrganisation + info.repository;

        KAboutData about(info.componentName, info.displayName, info.version, info.shortDescription, info.licence,
                         info.copyrightStatement);

        for (const KAboutPerson& person : earlierAuthors)
        {
            about.addAuthor(person);
        }

        about.addAuthor(Author, authorTask, AuthorEmail, homepage);
        about.setHomepage(homepage);
        about.setOrganizationDomain(OrganisationDomain);
        about.setBugAddress((homepage + u"/issues"_s).toUtf8());

        return about;
    }
} // namespace Istar::Kirigami
