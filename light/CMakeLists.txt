cmake_minimum_required(VERSION 3.10)
project(CppUnitLiteLight
  VERSION 0.2.0
  DESCRIPTION "Minimal STL-based C++ unit test library (8-file core)"
  LANGUAGES CXX
)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(CPPUNITLITE_LIGHT_STANDALONE ON)
else()
  set(CPPUNITLITE_LIGHT_STANDALONE OFF)
endif()

if(CPPUNITLITE_LIGHT_STANDALONE AND WIN32)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

add_library(CppUnitLiteLight)
add_library(CppUnitLite::Light ALIAS CppUnitLiteLight)

include(GNUInstallDirs)
if(CPPUNITLITE_LIGHT_STANDALONE)
  set(CPPUNITLITE_LIGHT_INSTALL_INCDIR "${CMAKE_INSTALL_INCLUDEDIR}")
  set(CPPUNITLITE_LIGHT_EXPORT_SET CppUnitLiteLightTargets)
else()
  set(CPPUNITLITE_LIGHT_INSTALL_INCDIR "${CMAKE_INSTALL_INCLUDEDIR}/CppUnitLiteLight")
  set(CPPUNITLITE_LIGHT_EXPORT_SET CppUnitLiteTargets)
endif()

target_include_directories(CppUnitLiteLight
  PUBLIC
    "$<INSTALL_INTERFACE:${CPPUNITLITE_LIGHT_INSTALL_INCDIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)
target_sources(CppUnitLiteLight
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/TestRegistry.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/TestResult.cpp"
)

set_target_properties(CppUnitLiteLight
  PROPERTIES
    EXPORT_NAME Light
    VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

install(TARGETS CppUnitLiteLight
  EXPORT ${CPPUNITLITE_LIGHT_EXPORT_SET}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/CppUnitLite"
  DESTINATION "${CPPUNITLITE_LIGHT_INSTALL_INCDIR}"
  FILES_MATCHING PATTERN "*.h"
)

if(CPPUNITLITE_LIGHT_STANDALONE)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../LICENSE")
    set(CPPUNITLITE_LIGHT_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/../LICENSE")
    install(FILES "${CPPUNITLITE_LIGHT_LICENSE}"
      DESTINATION "${CMAKE_INSTALL_DOCDIR}"
    )
  endif()
  include(CMakePackageConfigHelpers)
  configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CppUnitLiteLightConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/CppUnitLiteLightConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/CppUnitLiteLight"
  )
  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/CppUnitLiteLightConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
  )
  install(EXPORT CppUnitLiteLightTargets
    FILE CppUnitLiteLightTargets.cmake
    NAMESPACE CppUnitLite::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/CppUnitLiteLight"
  )
  install(
    FILES
      "${CMAKE_CURRENT_BINARY_DIR}/CppUnitLiteLightConfig.cmake"
      "${CMAKE_CURRENT_BINARY_DIR}/CppUnitLiteLightConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/CppUnitLiteLight"
  )

  include(CTest)
  if(BUILD_TESTING)
    add_subdirectory(tests)
  endif()

  include(InstallRequiredSystemLibraries)
  if(DEFINED CPPUNITLITE_LIGHT_LICENSE)
    set(CPACK_RESOURCE_FILE_LICENSE "${CPPUNITLITE_LIGHT_LICENSE}")
  endif()
  set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
  set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
  set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
  include(CPack)
else()
  if(BUILD_TESTING)
    add_subdirectory(tests)
  endif()
endif()
