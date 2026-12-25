<!--
SPDX-FileCopyrightText: 2026 Pascal Klose
SPDX-License-Identifier: MIT
-->

# istar-common

What the Istarlabs C++ projects would otherwise each write for themselves, in one place: a fix made here reaches
every one of them.

| Target | Needs | Holds |
| --- | --- | --- |
| `Istar::Core` | Qt 6.8 Core | `Istar::ByteReader`: little-endian values, texts and arrays out of a datagram or a file in memory, safe against data that ends too early; `Istar::ByteUnitConverter`: sizes in decimal and binary units, as text and out of text; `Istar::CalendarDifference`: years to seconds between two moments; `Istar::writeFile()`: a whole file or none |
| `Istar::Kirigami` | Qt Gui/Quick/DBus, KF6 CoreAddons and WindowSystem | What the Kirigami applications set up alike: the Quick Controls style, Vulkan, raising the window on Wayland, the About data, the progress bar on the task in the panel, running on in the tray, a property from the session bus |
| `Istar::Quick` | Qt Quick, KF6 Kirigami | The QML module `net.kurokyuu.istar`: `ConfirmDialog`, `FilterField`, `Contrast` |
| `cmake/IstarProject.cmake` | CMake, ECM | `istar_git_version()` (the git height as third version number) and `istar_kde_defaults()` (ECM, KDE settings, C++26) |

## Using it

As a git submodule, added with CMake. A project can come by it twice - directly and through a library that uses
it too - so it is only added when nobody has yet:

```bash
git submodule add https://github.com/Istarlabs/istar-common.git external/istar-common
```

```cmake
if(NOT TARGET Istar::Core)
    add_subdirectory(external/istar-common)
endif()
target_link_libraries(your-target PRIVATE Istar::Core)
```

It needs Qt 6.8 or newer (Core) and a C++20 compiler. Fedora: `sudo dnf install cmake gcc-c++ qt6-qtbase-devel`.

### A Kirigami application

`Istar::Kirigami` is built only when the project asks for it, so a data library that adds istar-common needs no KDE
Frameworks. An application asks before it adds the directory - and before a library that adds it as well, since only
the first add counts:

```cmake
project(istar-example VERSION 0.1 LANGUAGES CXX)

include(external/istar-common/cmake/IstarProject.cmake)
istar_git_version()                    # 0.1.<commits since the line above changed>
istar_kde_defaults(${KF_MIN_VERSION})  # ECM, KDEInstallDirs, KDECMakeSettings, KDECompilerSettings, C++26

set(ISTAR_COMMON_KIRIGAMI ON)
add_subdirectory(external/istar-common)
add_subdirectory(external/istar-truckdata)  # adds no second copy

target_link_libraries(istar-example PRIVATE Istar::Kirigami)
```

```cpp
#include <istar/kirigami/aboutdata.h>
#include <istar/kirigami/application.h>
#include <istar/kirigami/sessionbus.h>
#include <istar/kirigami/taskprogress.h>

Istar::Kirigami::setupQuickStyle();   // org.kde.desktop, org.kde.breeze on Android
Istar::Kirigami::preferVulkan();      // unless QSG_RHI_BACKEND says otherwise

KAboutData about = Istar::Kirigami::aboutData({.componentName = u"istar-example"_s,
                                               .displayName = i18n("Example"),
                                               .version = QStringLiteral(EXAMPLE_VERSION),
                                               .shortDescription = i18n("What it does"),
                                               .licence = KAboutLicense::GPL_V3,
                                               .repository = u"istar-example"_s,
                                               .copyrightStatement = i18n("© 2026 Pascal Klose")});
KAboutData::setApplicationData(about);

Istar::Kirigami::raiseWindow(window, token);                                   // not on Android
Istar::Kirigami::publishTaskProgress(u"net.kurokyuu.istar-example"_s, 0.4, true);  // not on Android
Istar::Kirigami::keepRunningInTray();  // not on Android; without a tray, closing the window quits
```

### The QML module

Comes with `ISTAR_COMMON_KIRIGAMI` as well. Linking `Istar::Quick` is all it takes, there is nothing to install:

```cmake
target_link_libraries(istar-example PRIVATE Istar::Kirigami Istar::Quick)
```

```qml
import net.kurokyuu.istar

// Only before something that cannot be undone. The verb is on the button, Cancel has the focus, the desktop decides on
// the order of the two.
ConfirmDialog {
    title: i18n("Overwrite the profile \"%1\"?", name)
    subtitle: i18n("The settings in it so far are lost.")
    verb: i18n("Overwrite")
    verbIcon: "document-save"
    onAccepted: controller.overwrite(name)
}

// Ctrl+F reaches it, the first Escape empties it, Down asks for the list below.
FilterField {
    onListRequested: list.forceActiveFocus()
}

// Positive, neutral, negative and link colour are too weak for text on a light scheme: 4.5:1, whatever the scheme.
QQC2.Label {
    color: Contrast.readable(Kirigami.Theme.negativeTextColor, Kirigami.Theme.backgroundColor)
}
```

The module has no texts of its own, so it needs no translation: what an application says comes from the application.

### `Istar::ByteReader`

```cpp
#include <istar/core/bytereader.h>

Istar::ByteReader reader(datagram);

const auto id = reader.read<quint32>();
const auto speed = reader.read<float>();
const QString driver = reader.readPrefixedUtf8<quint16>();
const QString track = reader.readFixedUtf8(32);

if (reader.failed())
{
    // The datagram ended before the record did; every value read is zero or empty.
}
```

A read that would run past the end returns a zero value and marks the reader failed, and so does every read after
it - a whole record is read, then checked once.

### `Istar::ByteUnitConverter`

```cpp
#include <istar/core/byteunitconverter.h>

using Istar::ByteUnitConverter;

ByteUnitConverter::fromMegabytes(1500).toString();     // "1.50 GB"
ByteUnitConverter::fromMebibytes(1536).toString(true); // "1.50 GiB"

const auto limit = ByteUnitConverter::parse(u"1.5 GiB");         // std::optional, empty when it is not a size
const auto typed = ByteUnitConverter::parse(u"1,5 GB", QLocale()); // what a user typed, in the user's locale
```

A size is a `qint64` of bytes. `parse()` refuses what does not fit; the factories, `+` and `*` do not check for an
overflow.

### `Istar::CalendarDifference`

```cpp
#include <istar/core/calendardifference.h>

if (const auto left = Istar::CalendarDifference::between(QDateTime::currentDateTime(), target); left && !left->past)
{
    // left->years, months, days, hours, minutes, seconds; the words are the application's to translate.
}
```

### `Istar::writeFile()`

```cpp
#include <istar/core/writefile.h>

if (const QString reason = Istar::writeFile(path, json); !reason.isEmpty())
{
    showError(i18n("Cannot write \"%1\": %2", path, reason)); // the file that was there is untouched
}
```

## Building on its own

```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build
```

`python3 Scripts/cpp.py verify` does the same and also runs the tests under ASan and UBSan.

## Licence

MIT, so that every project may use it whatever its own licence: see [LICENSES/MIT.txt](LICENSES/MIT.txt).
