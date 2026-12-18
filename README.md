# CppUnitLite

[![CI & Release (master)][ci_image]][ci_url]
[![CI & Release (light)][ci_light_image]][ci_light_url]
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

## Install
Requires CMake >= 3.10.

### By brew
```bash
brew tap denleyhsiao/tap && brew install CppUnitLite
```

### By source
1. Download source: `git clone https://github.com/denleyhsiao/CppUnitLite && cd CppUnitLite`
2. Configure options (optional):
    - `ENABLE_MEMORYLEAKWARN`: Enable or disable memory leak check (default `ON`)
    - `BUILD_SHARED_LIBS`: Build shared library instead of static library (default `OFF`)
    - `CPPUNITLITE_BUILD_EXAMPLES`: Build example executable (default `ON` for top-level build)
    - `BUILD_TESTING`: Build and register unit tests with CTest (default `ON` for top-level build)
3. Build, test & install:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build
```

4. Uninstall: `cat build/install_manifest.txt | sudo xargs rm`

### Use in another CMake project
```cmake
find_package(CppUnitLite REQUIRED)
target_link_libraries(your_test PRIVATE CppUnitLite::CppUnitLite)
```

### By Docker
Build and run tests inside Docker (multi-stage build runs `ctest` automatically):
```bash
docker build -t cppunitlite .
docker run --rm cppunitlite
```

Build with shared library or custom options:
```bash
docker build --build-arg BUILD_SHARED_LIBS=ON -t cppunitlite:shared .
docker run --rm cppunitlite:shared
```

Build a development container with `CppUnitLite` pre-installed in `/usr/local`:
```bash
docker build --target dev -t cppunitlite:dev .
docker run --rm -it -v "$PWD:/workspace" cppunitlite:dev
```

## Run
This repository includes a unit test example based on a deque (`DequeTest`), using CppUnitLite as the unit test framework:

| filename | description |
|---|---|
| main.cpp | main entry point |
| DequeTest.cpp | unit test file with custom SetUp/TearDown |
| DequeDefaultTest.cpp | unit test file with default SetUp/TearDown |
| Deque.h/Deque.cpp | deque definition & implementation |

## Release & Prebuilt Downloads
Prebuilt static and shared archives for **both `master` (no-STL) and `light` (minimal STL)** are available on the [GitHub Releases](https://github.com/denleyhsiao/CppUnitLite/releases) page (and latest branch snapshots in [GitHub Actions Artifacts](https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml)):
- Standard (`master`): `CppUnitLite-<tag>-<os>-<arch>-{static,shared}.{tar.gz,zip}`
- Light (`light`): `CppUnitLite-<tag>-light-<os>-<arch>-{static,shared}.{tar.gz,zip}`

Pushing a version tag matching `v*` (for example `v0.2.0`) automatically triggers [.github/workflows/ci-release.yml](.github/workflows/ci-release.yml), which:
- Builds, tests (`ctest`), and packages static & shared release archives for **both `master` and `light`** across Linux, macOS, and Windows (plus `SHA256SUMS.txt`).
- Generates release notes from [CHANGELOG.md](CHANGELOG.md) and commit history since the previous tag via [scripts/generate-changelog.sh](scripts/generate-changelog.sh).
- Publishes the changelog and all prebuilt artifacts to the GitHub Releases page.

Preview changelog locally before tagging:
```bash
./scripts/generate-changelog.sh v0.2.0
git tag -a v0.2.0 -m "Release v0.2.0"
git push origin v0.2.0
```

## Branches (`master` vs `light`)
This repository maintains two branches for different integration needs:

| Feature | [`master`](https://github.com/denleyhsiao/CppUnitLite/tree/master) (Standard) | [`light`](https://github.com/denleyhsiao/CppUnitLite/tree/light) (Minimal) |
|---|---|---|
| STL Dependency | None (custom `SimpleString`) | STL (`std::string`, `std::vector`, `std::ostringstream`) |
| Core Source Files | `src/` + `include/CppUnitLite/` (full framework) | Only **8 files** (3 `.cpp` + 5 `.h`), easy to embed directly |
| `SetUp` / `TearDown` | Custom and default supported | Not included |
| Memory Leak Check | Supported (`ENABLE_MEMORYLEAKWARN`) | Not included |
| CLI Runner (`-v`, `-r`, filter) | Supported (`CommandLineTestRunner`) | Not included (use `TestRegistry::runAllTests`) |
| Assertion Macros | `CHECK`, `CHECK_EQUAL`, `STRCMP_EQUAL`, `LONGS_EQUAL`, `DOUBLES_EQUAL`, `FAIL`, `IGNORE_TEST` | `CHECK`, `CHECK_LONGS_EQUAL`, `CHECK_DOUBLES_EQUAL` |
| Progress Indicator | Dot / verbose output | Summary output only |
| License | GPLv2+ | MIT |
| Best For | Embedded / no-STL projects or full-featured unit testing | Minimal projects or dropping 8 source files straight into a repo |

To use the `light` branch:
```bash
git clone -b light https://github.com/denleyhsiao/CppUnitLite && cd CppUnitLite
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
Or download prebuilt `CppUnitLite-<tag>-light-*` archives directly from [GitHub Releases](https://github.com/denleyhsiao/CppUnitLite/releases).

## License
Released under the terms of the GNU General Public License version 2 or later. See [LICENSE](LICENSE).

[ci_image]: https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml/badge.svg?branch=master
[ci_url]: https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml

[ci_light_image]: https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml/badge.svg?branch=light
[ci_light_url]: https://github.com/denleyhsiao/CppUnitLite/tree/light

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
