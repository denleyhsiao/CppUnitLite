cmake_minimum_required(VERSION 3.10)
project(CppUnitLite
  VERSION 0.2.0
  DESCRIPTION "Cpp unit test library"
  LANGUAGES CXX
)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(CPPUNITLITE_IS_TOP_LEVEL ON)
else()
  set(CPPUNITLITE_IS_TOP_LEVEL OFF)
endif()

option(ENABLE_MEMORYLEAKWARN "Open memory leak warn" ON)
option(CPPUNITLITE_BUILD_LIGHT "Build minimal STL CppUnitLite::Light library" ON)
option(CPPUNITLITE_BUILD_EXAMPLES "Build CppUnitLite examples" ${CPPUNITLITE_IS_TOP_LEVEL})

if(CPPUNITLITE_IS_TOP_LEVEL)
  include(CTest)
endif()

configure_file(
  "${PROJECT_SOURCE_DIR}/CppUnitLiteConfig.h.in"
  "${PROJECT_BINARY_DIR}/CppUnitLiteConfig.h"
)

if(CPPUNITLITE_IS_TOP_LEVEL AND WIN32)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

add_library(${PROJECT_NAME})
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_compile_definitions(${PROJECT_NAME}
  PRIVATE
    $<$<BOOL:${MSVC}>:_CRT_SECURE_NO_WARNINGS>
)

include(GNUInstallDirs)
target_include_directories(${PROJECT_NAME}
  PUBLIC
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  PRIVATE
    "${PROJECT_BINARY_DIR}"
)
target_sources(${PROJECT_NAME}
  PRIVATE
    "${PROJECT_SOURCE_DIR}/src/CommandLineTestRunner.cpp"
    "${PROJECT_SOURCE_DIR}/src/EqualsFailure.cpp"
    "${PROJECT_SOURCE_DIR}/src/Failure.cpp"
    "${PROJECT_SOURCE_DIR}/src/SimpleString.cpp"
    "${PROJECT_SOURCE_DIR}/src/Test.cpp"
    "${PROJECT_SOURCE_DIR}/src/TestDefaultConfig.cpp"
    "${PROJECT_SOURCE_DIR}/src/TestRegistry.cpp"
    "${PROJECT_SOURCE_DIR}/src/TestResult.cpp"
)

if(ENABLE_MEMORYLEAKWARN)
  include("${PROJECT_SOURCE_DIR}/cmake/util.cmake")
  getMemoryLeakType(type)
  target_sources(${PROJECT_NAME}
    PRIVATE
      "${PROJECT_SOURCE_DIR}/src/${type}MemoryLeakWarning.cpp"
  )
endif()

set_target_properties(${PROJECT_NAME}
  PROPERTIES
    VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

install(TARGETS ${PROJECT_NAME}
  EXPORT ${PROJECT_NAME}Targets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/${PROJECT_NAME}"
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.h"
)
install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
  DESTINATION "${CMAKE_INSTALL_DOCDIR}"
)

if(CPPUNITLITE_BUILD_LIGHT)
  add_subdirectory(light)
endif()

include(CMakePackageConfigHelpers)
configure_package_config_file(
  "${PROJECT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in"
  "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
  INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)
write_basic_package_version_file(
  "${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)
install(EXPORT ${PROJECT_NAME}Targets
  FILE ${PROJECT_NAME}Targets.cmake
  NAMESPACE ${PROJECT_NAME}::
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)
install(
  FILES
    "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
    "${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)

if(CPPUNITLITE_IS_TOP_LEVEL)
  if(BUILD_TESTING)
    add_subdirectory(tests)
  endif()

  include(InstallRequiredSystemLibraries)
  set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
  set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
  set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
  set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
  set(CPACK_SOURCE_IGNORE_FILES
    "~$"
    "^${PROJECT_SOURCE_DIR}/.DS_Store"
    "^${PROJECT_SOURCE_DIR}/.gitignore"
    "^${PROJECT_SOURCE_DIR}/.git/"
    "^${PROJECT_SOURCE_DIR}/build/"
  )
  include(CPack)
endif()

if(CPPUNITLITE_BUILD_EXAMPLES)
  add_subdirectory(example)
endif()
