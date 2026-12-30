message(STATUS "'external' dependencies mode selected for Jinja2Cpp. All dependencies are treated as external")

find_package(expected-lite CONFIG REQUIRED)
find_package(variant-lite CONFIG REQUIRED)
find_package(optional-lite CONFIG REQUIRED)
find_package(string-view-lite CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(RapidJSON CONFIG REQUIRED)

set(JINJA2CPP_NONSTD_TARGETS nonstd::expected-lite nonstd::variant-lite nonstd::optional-lite nonstd::string-view-lite)
set(JINJA2CPP_FMT_TARGET fmt::fmt)

# RapidJSON is header-only: used to build the library, and nothing to export.
add_library(RapidJson INTERFACE)
target_include_directories(RapidJson INTERFACE $<BUILD_INTERFACE:${RapidJSON_INCLUDE_DIRS}>)

if(JINJA2CPP_INSTALL)
    install(TARGETS RapidJson EXPORT InstallTargets)
endif()
