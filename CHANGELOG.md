# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- Consolidated the minimal 8-file STL `light` variant into `light/` on `master` as `CppUnitLite::Light` (unified under GPLv2+), supporting both unified builds (`CPPUNITLITE_BUILD_LIGHT=ON`) and standalone builds (`cmake -S light`).
- Added `example/DequeLightTest.cpp` and `light/tests/` (`CppUnitLiteLightTest`, `CppUnitLiteLightFailureTest`) integrated into `CTest`.

### Changed
- Simplified `.github/workflows/ci-release.yml` to build and package both standard and `light` variants from a single tagged commit without cross-branch checkouts.
- Updated `Dockerfile` to build, test, and install both `CppUnitLite::CppUnitLite` and `CppUnitLite::Light`.

## [0.2.0] - 2026-12-18

### Added
- Multi-stage `Dockerfile` (`toolchain`, `builder`, `dev`, `runtime`) and `.dockerignore`.
- Framework unit test suite (`tests/`) covering `SimpleString`, assertion macros, failure behavior, and CLI runner options, integrated with `CTest`.
- `TestResult::getFailureCount()` and non-zero failure count return value from `CommandLineTestRunner::RunAllTests()`.
- `StringFrom(int)` overload to resolve `int` ambiguity in `CHECK_EQUAL`.
- Exact assertion line number (`__LINE__`) reporting on `Failure` and `EqualsFailure`.
- CMake package config export (`CppUnitLiteConfig.cmake`, `CppUnitLiteTargets.cmake`, `CppUnitLite::CppUnitLite` alias) and `CPPUNITLITE_BUILD_EXAMPLES` option.
- Unified GitHub Actions CI & tag-triggered Release workflow (`.github/workflows/ci-release.yml`).

### Changed
- Upgraded minimum CMake version to `3.10` and modernized `CMakeLists.txt` / `example/CMakeLists.txt`.
- Made `ENABLE_MEMORYLEAKWARN=OFF` fully disable memory leak tracking and global `operator new`/`delete` overrides.
- Unified repository `LICENSE` and documentation to **GPLv2+** to match source file headers.
- Replaced deprecated `sprintf` calls with `snprintf` and eliminated compiler warnings under `-Wall -Wextra -Wpedantic -Werror`.

### Fixed
- Fixed stack buffer overflow in `StringFrom(long)` / `StringFrom(double)`, null pointer dereference in `SimpleString(const char*)`, and exception safety in `SimpleString::operator=`.
- Fixed heap buffer out-of-bounds access in `example/Deque.cpp` (`array_copy`, `push_front`, `pop_front`).
- Fixed uninitialized `Test::next_` pointer and added virtual destructors to `Test` and `TestResult`.
- Fixed `GccMemoryLeakWarning` null pointer `delete` accounting, `operator new` failure handling, C++11+/C++14 exception specs and sized deallocation, and duplicate `atexit` registration.
- Fixed infinite loop on negative `-r` repeat counts in `CommandLineTestRunner`.
- Fixed assertion macro hygiene (`do { ... } while (0)`), `STRCMP_EQUAL` null safety and temporary lifetime handling, and missing `<math.h>` in `Test.h`.

### Removed
- Removed incompatible CppUTest-era `StarterMemoryLeakWarning.cpp` and `SymbianMemoryLeakWarning.cpp` backends.
- Removed obsolete `.travis.yml`.

## [0.1] - 2018-05-08

### Added
- Initial CMake-based build and packaging for `CppUnitLite` with `DequeTest` example.
