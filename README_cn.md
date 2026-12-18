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

[English](README.md)

基于[Michael Feathers](http://c2.com/cgi/wiki?CppUnitLite)的轻量级C++测试框架。

## 安装
两种安装方式，均要求系统已安装 CMake（>= 3.10）。

### 通过 brew
```bash
brew tap denleyhsiao/tap && brew install CppUnitLite
```

### 通过源码
1. 下载源码：`git clone https://github.com/denleyhsiao/CppUnitLite && cd CppUnitLite`
2. 配置选项（可选）：
    - `ENABLE_MEMORYLEAKWARN`：是否打开内存泄漏检测（默认 `ON`）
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

### 在其他 CMake 项目中使用
```cmake
find_package(CppUnitLite REQUIRED)
target_link_libraries(your_test PRIVATE CppUnitLite::CppUnitLite)
```

### 通过 Docker
构建镜像并运行示例测试（构建阶段会自动执行全部 `ctest` 用例）：
```bash
docker build -t cppunitlite .
docker run --rm cppunitlite
```

使用动态库等自定义构建参数：
```bash
docker build --build-arg BUILD_SHARED_LIBS=ON -t cppunitlite:shared .
docker run --rm cppunitlite:shared
```

构建预装了 `CppUnitLite`（位于 `/usr/local`）和编译工具链的开发环境镜像：
```bash
docker build --target dev -t cppunitlite:dev .
docker run --rm -it -v "$PWD:/workspace" cppunitlite:dev
```

## 运行
项目包含基于队列的单元测试示例 `DequeTest`（位于 `example/` 目录）：

| 文件名 | 描述 |
|---|---|
| main.cpp | 主文件 |
| DequeTest.cpp | 自定义 SetUp/TearDown 的单元测试文件 |
| DequeDefaultTest.cpp | 使用缺省 SetUp/TearDown 的单元测试文件 |
| Deque.h/Deque.cpp | 队列的定义与实现文件 |

## 打包
* 发布：`cpack --config build/CPackConfig.cmake`
* 源码：`cpack --config build/CPackSourceConfig.cmake`

## 发布与预编译下载（Tag 与自动构建）
在 [GitHub Releases](https://github.com/denleyhsiao/CppUnitLite/releases) 下载页面同时提供 **`master`（标准无 STL 版）** 与 **`light`（极简 STL 版）** 的多平台静态/动态库安装包（日常最新构建也可在 [GitHub Actions Artifacts](https://github.com/denleyhsiao/CppUnitLite/actions/workflows/ci-release.yml) 下载）：
- 标准版（`master`）：`CppUnitLite-<tag>-<os>-<arch>-{static,shared}.{tar.gz,zip}`
- 极简版（`light`）：`CppUnitLite-<tag>-light-<os>-<arch>-{static,shared}.{tar.gz,zip}`

推送 `v*` 格式的标签（如 `v0.2.0`）会自动触发 [.github/workflows/ci-release.yml](.github/workflows/ci-release.yml)：
- 自动在 Linux、macOS、Windows 上同时编译并通过 `ctest` 验证 **`master` 与 `light`** 两个分支的静态库与动态库产物，生成安装包及 `SHA256SUMS.txt`。
- 自动通过 [scripts/generate-changelog.sh](scripts/generate-changelog.sh) 提取 [CHANGELOG.md](CHANGELOG.md) 对应版本说明及自上一标签以来的提交记录。
- 自动在 GitHub Releases 下载页面创建发布、展示 ChangeLog 并上传全部构建产物。

打标签前可在本地预览 ChangeLog：
```bash
./scripts/generate-changelog.sh v0.2.0
git tag -a v0.2.0 -m "Release v0.2.0"
git push origin v0.2.0
```

## 分支说明（`master` vs `light`）
本仓库同时维护两个功能定位不同的分支，可按项目需求选用：

| 特性 | [`master`](https://github.com/denleyhsiao/CppUnitLite/tree/master)（标准版） | [`light`](https://github.com/denleyhsiao/CppUnitLite/tree/light)（极简版） |
|---|---|---|
| STL 依赖 | 无（内置 `SimpleString`） | 依赖 STL（`std::string`、`std::vector`、`std::ostringstream`） |
| 核心文件数 | 完整框架（`src/` + `include/CppUnitLite/`） | 仅 **8 个核心文件**（3 个 `.cpp` + 5 个 `.h`），极易直接嵌入项目 |
| `SetUp` / `TearDown` | 支持自定义与缺省实现 | 不包含 |
| 内存泄漏检测 | 支持（`ENABLE_MEMORYLEAKWARN` 开关） | 不包含 |
| 命令行参数（`-v`、`-r`、过滤） | 支持（`CommandLineTestRunner`） | 不包含（直接调用 `TestRegistry::runAllTests`） |
| 断言宏 | `CHECK`、`CHECK_EQUAL`、`STRCMP_EQUAL`、`LONGS_EQUAL`、`DOUBLES_EQUAL`、`FAIL`、`IGNORE_TEST` | `CHECK`、`CHECK_LONGS_EQUAL`、`CHECK_DOUBLES_EQUAL` |
| 执行进度输出 | 支持点状进度与详细模式 | 仅输出汇总结果 |
| 开源协议 | GPLv2+ | MIT |
| 适用场景 | 无 STL / 嵌入式环境，或需要完整测试能力 | 轻量项目，或希望直接拷贝 8 个源码文件集成 |

使用 `light` 分支：
```bash
git clone -b light https://github.com/denleyhsiao/CppUnitLite && cd CppUnitLite
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
也可直接在 [GitHub Releases](https://github.com/denleyhsiao/CppUnitLite/releases) 下载预编译的 `CppUnitLite-<tag>-light-*` 安装包。

## 许可证
本项目遵循 GNU General Public License version 2 or later（GPLv2+）协议发布，详见 [LICENSE](LICENSE)。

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
