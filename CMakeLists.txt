cmake_minimum_required(VERSION 3.24)
project(VirageRIP VERSION 0.1.0 LANGUAGES C)

add_executable(viragerip src/main.c)
target_compile_features(viragerip PRIVATE c_std_99)

if(WIN32)
  set(PAPPL_SOURCE_DIR "" CACHE PATH "PAPPL 1.4.13 source tree with a Release x64 build")
  find_path(PAPPL_INCLUDE_DIR pappl/pappl.h HINTS "${PAPPL_SOURCE_DIR}" REQUIRED)
  file(STRINGS "${PAPPL_SOURCE_DIR}/vcnet/config.h" PAPPL_VERSION_LINE
    REGEX "^#define PAPPL_VERSION ")
  string(REGEX MATCH "[0-9]+[.][0-9]+[.][0-9]+" PAPPL_VERSION "${PAPPL_VERSION_LINE}")
  if(NOT PAPPL_VERSION OR PAPPL_VERSION VERSION_LESS "1.4.13")
    message(FATAL_ERROR "PAPPL 1.4.13 or newer required, found '${PAPPL_VERSION}'")
  endif()
  find_path(CUPS_INCLUDE_DIR cups/cups.h
    HINTS "${PAPPL_SOURCE_DIR}/vcnet/packages/libcups2_native.2.4.20/build/native/include"
    REQUIRED)
  set(PAPPL_RUNTIME_DIR "${PAPPL_SOURCE_DIR}/vcnet/x64/Release")
  find_library(PAPPL_LIBRARY NAMES libpappl1 HINTS "${PAPPL_RUNTIME_DIR}" REQUIRED)
  target_include_directories(viragerip PRIVATE "${PAPPL_INCLUDE_DIR}" "${CUPS_INCLUDE_DIR}")
  target_link_libraries(viragerip PRIVATE "${PAPPL_LIBRARY}")
  set(NUGET_BIN "${PAPPL_SOURCE_DIR}/vcnet/packages")
  add_custom_command(TARGET viragerip POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
      "${PAPPL_RUNTIME_DIR}/libpappl1.dll"
      "${NUGET_BIN}/libcups2_native.redist.2.4.20/build/native/bin/x64/Release/libcups2.dll"
      "${NUGET_BIN}/libcups2_native.redist.2.4.20/build/native/bin/x64/Release/regex.dll"
      "${NUGET_BIN}/libjpeg-turbo-v142.2.0.4.3/build/native/bin/x64/v142/Release/jpeg62.dll"
      "${NUGET_BIN}/libpng_native.redist.1.6.30/build/native/bin/x64/Release/libpng16.dll"
      "${NUGET_BIN}/libressl_native.redist.3.7.3/build/native/bin/x64/Release/crypto.dll"
      "${NUGET_BIN}/libressl_native.redist.3.7.3/build/native/bin/x64/Release/ssl.dll"
      "${NUGET_BIN}/zlib_native.redist.1.2.11/build/native/bin/x64/Release/zlib.dll"
      "$<TARGET_FILE_DIR:viragerip>"
    VERBATIM)
else()
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(PAPPL REQUIRED IMPORTED_TARGET pappl>=1.4.13)
  target_link_libraries(viragerip PRIVATE PkgConfig::PAPPL)
endif()

include(CTest)
if(BUILD_TESTING)
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  add_test(NAME pappl-web
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/web_smoke.py"
      "$<TARGET_FILE:viragerip>" "${CMAKE_CURRENT_SOURCE_DIR}/web")
endif()
