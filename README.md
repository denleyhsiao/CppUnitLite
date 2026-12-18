# CppUnitLite

[![CI & Release][ci_image]][ci_url]
[![Release][release_image]][release_url]
[![Downloads][downloads_image]][release_url]
[![Platforms][platform_image]][ci_url]
[![CMake][cmake_image]][cmake_url]
[![C++][cpp_image]][repo_url]
[![Docker][docker_image]][docker_url]
[![GPLv2+ License][license_image]][license_url]

[中文](README_cn.md)

Lightweight C++ unit test framework, based on the original by Michael Feathers.
See [more](http://c2.com/cgi/wiki?CppUnitLite).

This repository provides **two CMake targets in a single `master` branch** (both under **GPLv2+**):
- **`CppUnitLite::CppUnitLite`** (root `include/` + `src/`): full no-STL variant (custom `SimpleString`, `SetUp`/`TearDown`, memory leak check, CLI runner).
- **`CppUnitLite::Light`** ([`light/`](light/)): minimal 8-file STL variant (`std::string`, `std::vector`, `std::ostringstream`), easy to embed directly.

## Install
Requires CMake >= 3.10.

### By brew
```bash
brew tap denleyhsiao/tap && brew install CppUnitLite
```

### By source (Standard + Light)
1. Download source: `git clone https://github.com/denleyhsiao/CppUnitLite && cd CppUnitLite`
2. Configure options (optional):
    - `ENABLE_MEMORYLEAKWARN`: Enable or disable memory leak check for standard target (default `ON`)
    - `CPPUNITLITE_BUILD_LIGHT`: Also build and install `CppUnitLite::Light` (default `ON`)
    - `BUILD_SHARED_LIBS`: Build shared libraries instead of static libraries (default `OFF`)
    - `CPPUNITLITE_BUILD_EXAMPLES`: Build example executables (default `ON` for top-level build)
    - `BUILD_TESTING`: Build and register unit tests with CTest (default `ON` for top-level build)
3. Build, test & install:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build
```

4. Uninstall: `cat build/install_manifest.txt | sudo xargs rm`

### Build `light/` standalone
You can also build only the minimal STL variant without touching the standard library:
```bash
cmake -S light -B build-light
cmake --build build-light
ctest --test-dir build-light --output-on-failure
cmake --install build-light
```
Or simply copy the 8 files in [`light/include/CppUnitLite/`](light/include/CppUnitLite/) and [`light/src/`](light/src/) directly into your project.

### Use in another CMake project
```cmake
find_package(CppUnitLite REQUIRED)

# Standard no-STL target
target_link_libraries(your_test PRIVATE CppUnitLite::CppUnitLite)

# Minimal STL target
target_link_libraries(your_light_test PRIVATE CppUnitLite::Light)
```
If you installed `light/` standalone, use `find_package(CppUnitLiteLight REQUIRED)` and link `CppUnitLite::Light`.

### By Docker
Build and run tests inside Docker (multi-stage build runs all `ctest` suites for both targets automatically):
```bash
docker build -t cppunitlite .
docker run --rm cppunitlite
```

Build with shared libraries or custom options:
```bash
docker build --build-arg BUILD_SHARED_LIBS=ON -t cppunitlite:shared .
docker run --rm cppunitlite:shared
```

Build a development container with both `CppUnitLite::CppUnitLite` and `CppUnitLite::Light` pre-installed in `/usr/local`:
```bash
docker build --target dev -t cppunitlite:dev .
docker run --rm -it -v "$PWD:/workspace" cppunitlite:dev
```

## Run
This repository includes unit test examples based on a deque (`DequeTest` for standard, `DequeLightTest` for light):

| filename | description |
|---|---|
| main.cpp | main entry point (`DequeTest`) |
| DequeTest.cpp | unit test file with custom SetUp/TearDown |
| DequeDefaultTest.cpp | unit test file with default SetUp/TearDown |
| DequeLightTest.cpp | standalone example using `CppUnitLite::Light` |
| Deque.h/Deque.cpp | deque definition & implementation |

## Variants Comparison (`Standard` vs `Light`)

| Feature | Standard (`CppUnitLite::CppUnitLite`) | Light (`CppUnitLite::Light` in [`light/`](light/)) |
|---|---|---|
| STL Dependency | None (custom `SimpleString`) | STL (`std::string`, `std::vector`, `std::ostringstream`) |
| Core Source Files | Full framework (`include/` + `src/`) | Only **8 files** (3 `.cpp` + 5 `.h`), easy to embed directly |
| `SetUp` / `TearDown` | Custom and default supported | Not included |
| Memory Leak Check | Supported (`ENABLE_MEMORYLEAKWARN`) | Not included |
| CLI Runner (`-v`, `-r`, filter) | Supported (`CommandLineTestRunner`) | Not included (use `TestRegistry::runAllTests`) |
| Assertion Macros | `CHECK`, `CHECK_EQUAL`, `STRCMP_EQUAL`, `LONGS_EQUAL`, `DOUBLES_EQUAL`, `FAIL`, `IGNORE_TEST` | `CHECK`, `CHECK_LONGS_EQUAL`, `CHECK_DOUBLES_EQUAL` |
| Progress Indicator | Dot / verbose output | Summary output only |
| License | GPLv2+ | GPLv2+ |
| Best For | Embedded / no-STL projects or full-featured unit testing | Minimal projects or dropping 8 source files straight into a repo |

## Release & Prebuilt Downloads
Prebuilt static and shared archives for **both Standard and Light** are published on the [GitHub Releases](https://github.com/denleyhsiao/CppUnitLite/releases) page (and latest CI snapshots in [GitHub Actions Artifacts](https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml)):
- Standard: `CppUnitLite-<tag>-<os>-<arch>-{static,shared}.{tar.gz,zip}`
- Light: `CppUnitLite-<tag>-light-<os>-<arch>-{static,shared}.{tar.gz,zip}`

Pushing a version tag matching `v*` (for example `v0.3.0`) automatically triggers [.github/workflows/ci-release.yml](.github/workflows/ci-release.yml), which builds, tests (`ctest`), packages both variants from the exact same tagged commit across Linux, macOS, and Windows (plus `SHA256SUMS.txt`), generates release notes via [scripts/generate-changelog.sh](scripts/generate-changelog.sh), and publishes to GitHub Releases.

## License
Released under the terms of the GNU General Public License version 2 or later. See [LICENSE](LICENSE).

[ci_image]: https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml/badge.svg?branch=master
[ci_url]: https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml

[release_image]: https://img.shields.io/github/v/release/denleyhsiao/CppUnitLite?style=flat&logo=github
[release_url]: https://github.com/denleyhsiao/CppUnitLite/releases

[downloads_image]: https://img.shields.io/github/downloads/denleyhsiao/CppUnitLite/total?style=flat

[platform_image]: https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey?style=flat

[cmake_image]: https://img.shields.io/badge/CMake-%3E%3D%203.10-064F8C?style=flat&logo=cmake&logoColor=white
[cmake_url]: CMakeLists.txt

[cpp_image]: https://img.shields.io/badge/C%2B%2B-98%20%7C%2011%20%7C%2014%20%7C%2017-00599C?style=flat&logo=cplusplus&logoColor=white
[repo_url]: https://github.com/denleyhsiao/CppUnitLite

[docker_image]: https://img.shields.io/badge/Docker-ready-2496ED?style=flat&logo=docker&logoColor=white
[docker_url]: Dockerfile

[license_image]: https://img.shields.io/badge/license-GPLv2%2B-blue?style=flat
[license_url]: LICENSE
