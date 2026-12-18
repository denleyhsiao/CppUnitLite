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

## 对比
各分支的特点
* master
    - 不依赖于STL，通过SimpleString重写了string
    - 支持自定义SetUp/TearDown，也有缺省的支持
    - 有内存泄漏检测
    - 支持命令行参数
* light
    - 依赖于STL的string
    - 不支持SetUp/TearDown
    - 可以像boost一样直接将源码包含进项目：主要是文件少，只需src+include/CppUnitLite目录下的共8个文件，其实master也是可以这样做的
    - 没有执行进度条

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
