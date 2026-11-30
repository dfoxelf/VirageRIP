cmake_minimum_required(VERSION 3.24)
project(VirageRIP VERSION 0.1.0 LANGUAGES C)

add_executable(viragerip src/main.c)
target_compile_features(viragerip PRIVATE c_std_99)

if(WIN32)
  set(PAPPL_SOURCE_DIR "" CACHE PATH "PAPPL source tree with a Release x64 build")
  find_path(PAPPL_INCLUDE_DIR pappl/pappl.h HINTS "${PAPPL_SOURCE_DIR}" REQUIRED)
  find_path(CUPS_INCLUDE_DIR cups/cups.h
    HINTS "${PAPPL_SOURCE_DIR}/vcnet/packages/libcups2_native.2.4.20/build/native/include"
    REQUIRED)
  set(PAPPL_RUNTIME_DIR "${PAPPL_SOURCE_DIR}/vcnet/x64/Release")
  find_library(PAPPL_LIBRARY NAMES libpappl1 HINTS "${PAPPL_RUNTIME_DIR}" REQUIRED)
  target_include_directories(viragerip PRIVATE "${PAPPL_INCLUDE_DIR}" "${CUPS_INCLUDE_DIR}")
  target_link_libraries(viragerip PRIVATE "${PAPPL_LIBRARY}")
  file(GLOB PAPPL_RUNTIME_DLLS CONFIGURE_DEPENDS "${PAPPL_RUNTIME_DIR}/*.dll")
  if(PAPPL_RUNTIME_DLLS)
    add_custom_command(TARGET viragerip POST_BUILD
      COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${PAPPL_RUNTIME_DLLS} "$<TARGET_FILE_DIR:viragerip>"
      VERBATIM)
  endif()
else()
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(PAPPL REQUIRED IMPORTED_TARGET pappl>=1.4.12)
  target_link_libraries(viragerip PRIVATE PkgConfig::PAPPL)
endif()

include(CTest)
if(BUILD_TESTING)
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  add_test(NAME pappl-web
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/web_smoke.py"
      "$<TARGET_FILE:viragerip>" "${CMAKE_CURRENT_SOURCE_DIR}/web")
endif()
