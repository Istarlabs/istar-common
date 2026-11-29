<!--
SPDX-FileCopyrightText: 2026 Pascal Klose
SPDX-License-Identifier: MIT
-->

# istar-common

What the Istarlabs C++ projects would otherwise each write for themselves, in one place: a fix made here reaches
every one of them.

| Target | Needs | Holds |
| --- | --- | --- |
| `Istar::Core` | Qt 6.8 Core | `Istar::ByteReader`: little-endian values, texts and arrays out of a datagram or a file in memory, safe against data that ends too early |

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

## Building on its own

```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build
```

`python3 Scripts/cpp.py verify` does the same and also runs the tests under ASan and UBSan.

## Licence

MIT, so that every project may use it whatever its own licence: see [LICENSES/MIT.txt](LICENSES/MIT.txt).
