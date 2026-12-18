# CppUnitLite

[![CI & Release][ci_image]][ci_url]
[![Release][release_image]][release_url]
[![Downloads][downloads_image]][release_url]
[![Platforms][platform_image]][ci_url]
[![CMake][cmake_image]][cmake_url]
[![C++][cpp_image]][repo_url]
[![Docker][docker_image]][docker_url]
[![GPLv2+ License][license_image]][license_url]

[English](README.md)

基于[Michael Feathers](http://c2.com/cgi/wiki?CppUnitLite)的轻量级 C++ 测试框架。

本仓库在单一 `master` 分支中同时提供**两个 CMake 目标**（均遵循 **GPLv2+** 协议）：
- **`CppUnitLite::CppUnitLite`**（根目录 `include/` + `src/`）：无 STL 依赖的完整标准版（内置 `SimpleString`、`SetUp`/`TearDown`、内存泄漏检测、命令行参数）。
- **`CppUnitLite::Light`**（[`light/`](light/) 目录）：仅 8 个核心文件的极简 STL 版（依赖 `std::string`/`std::vector`），可直接拷贝嵌入项目或独立构建。

## 安装
两种安装方式，均要求系统已安装 CMake（>= 3.10）。

### 通过 brew
```bash
brew tap denleyhsiao/tap && brew install CppUnitLite
```

### 通过源码（同时构建标准版与 Light 版）
1. 下载源码：`git clone https://github.com/denleyhsiao/CppUnitLite && cd CppUnitLite`
2. 配置选项（可选）：
    - `ENABLE_MEMORYLEAKWARN`：是否打开标准版内存泄漏检测（默认 `ON`）
    - `CPPUNITLITE_BUILD_LIGHT`：是否同时编译安装 `CppUnitLite::Light`（默认 `ON`）
    - `BUILD_SHARED_LIBS`：是否编译为动态库（默认 `OFF`）
    - `CPPUNITLITE_BUILD_EXAMPLES`：是否编译示例程序（顶层构建默认 `ON`）
    - `BUILD_TESTING`：是否编译并注册 CTest 单元测试（顶层构建默认 `ON`）
3. 编译、测试与安装：
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build
```
4. 卸载：`cat build/install_manifest.txt | sudo xargs rm`

### 单独构建 `light/` 极简版
若只需要极简 STL 版，可直接独立构建 `light/` 子目录：
```bash
cmake -S light -B build-light
cmake --build build-light
ctest --test-dir build-light --output-on-failure
cmake --install build-light
```
或者直接将 [`light/include/CppUnitLite/`](light/include/CppUnitLite/) 和 [`light/src/`](light/src/) 中的 8 个文件拷贝到你的项目中即可使用。

### 在其他 CMake 项目中使用
```cmake
find_package(CppUnitLite REQUIRED)

# 标准无 STL 版
target_link_libraries(your_test PRIVATE CppUnitLite::CppUnitLite)

# 极简 STL 版
target_link_libraries(your_light_test PRIVATE CppUnitLite::Light)
```
如果采用独立安装 `light/`，则使用 `find_package(CppUnitLiteLight REQUIRED)` 并链接 `CppUnitLite::Light`。

### 通过 Docker
构建镜像并运行测试（构建阶段会自动执行标准版与 Light 版的全部 `ctest` 用例）：
```bash
docker build -t cppunitlite .
docker run --rm cppunitlite
```

使用动态库等自定义构建参数：
```bash
docker build --build-arg BUILD_SHARED_LIBS=ON -t cppunitlite:shared .
docker run --rm cppunitlite:shared
```

构建预装了 `CppUnitLite::CppUnitLite` 与 `CppUnitLite::Light`（位于 `/usr/local`）的开发环境镜像：
```bash
docker build --target dev -t cppunitlite:dev .
docker run --rm -it -v "$PWD:/workspace" cppunitlite:dev
```

## 运行
项目包含基于队列的单元测试示例（标准版 `DequeTest` 与极简版 `DequeLightTest`，位于 `example/` 目录）：

| 文件名 | 描述 |
|---|---|
| main.cpp | 主文件（`DequeTest`） |
| DequeTest.cpp | 自定义 SetUp/TearDown 的单元测试文件 |
| DequeDefaultTest.cpp | 使用缺省 SetUp/TearDown 的单元测试文件 |
| DequeLightTest.cpp | 使用 `CppUnitLite::Light` 的独立示例 |
| Deque.h/Deque.cpp | 队列的定义与实现文件 |

## 打包
* 发布：`cpack --config build/CPackConfig.cmake`
* 源码：`cpack --config build/CPackSourceConfig.cmake`

## 版本对比（标准版 vs `light/` 极简版）

| 特性 | 标准版（`CppUnitLite::CppUnitLite`） | 极简版（[`light/`](light/)，`CppUnitLite::Light`） |
|---|---|---|
| STL 依赖 | 无（内置 `SimpleString`） | 依赖 STL（`std::string`、`std::vector`、`std::ostringstream`） |
| 核心文件数 | 完整框架（`include/` + `src/`） | 仅 **8 个核心文件**（3 个 `.cpp` + 5 个 `.h`），极易直接嵌入项目 |
| `SetUp` / `TearDown` | 支持自定义与缺省实现 | 不包含 |
| 内存泄漏检测 | 支持（`ENABLE_MEMORYLEAKWARN` 开关） | 不包含 |
| 命令行参数（`-v`、`-r`、过滤） | 支持（`CommandLineTestRunner`） | 不包含（直接调用 `TestRegistry::runAllTests`） |
| 断言宏 | `CHECK`、`CHECK_EQUAL`、`STRCMP_EQUAL`、`LONGS_EQUAL`、`DOUBLES_EQUAL`、`FAIL`、`IGNORE_TEST` | `CHECK`、`CHECK_LONGS_EQUAL`、`CHECK_DOUBLES_EQUAL` |
| 执行进度输出 | 支持点状进度与详细模式 | 仅输出汇总结果 |
| 开源协议 | GPLv2+ | GPLv2+ |
| 适用场景 | 无 STL / 嵌入式环境，或需要完整测试能力 | 轻量项目，或希望直接拷贝 8 个源码文件集成 |

## 发布与预编译下载（Tag 与自动构建）
在 [GitHub Releases](https://github.com/denleyhsiao/CppUnitLite/releases) 下载页面同时提供**标准版**与 **`light` 极简版**的多平台静态/动态库安装包（日常最新构建也可在 [GitHub Actions Artifacts](https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml) 下载）：
- 标准版：`CppUnitLite-<tag>-<os>-<arch>-{static,shared}.{tar.gz,zip}`
- 极简版：`CppUnitLite-<tag>-light-<os>-<arch>-{static,shared}.{tar.gz,zip}`

推送 `v*` 格式的标签（如 `v0.3.0`）会自动触发 [.github/workflows/ci-release.yml](.github/workflows/ci-release.yml)，基于**同一个精确标签提交**在 Linux、macOS、Windows 上分别编译测试并打包两个版本及 `SHA256SUMS.txt`，自动生成 ChangeLog 并发布到 GitHub Releases。

## 许可证
本项目遵循 GNU General Public License version 2 or later（GPLv2+）协议发布，详见 [LICENSE](LICENSE)。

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
