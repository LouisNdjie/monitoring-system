
cmake_minimum_required(VERSION 3.25)

# ============================================================
# 1. PROJECT CONFIGURATION
# ============================================================

project(monitoring-system
    VERSION 1.0.0
    DESCRIPTION "monitoring-system resource monitoring application"
    LANGUAGES C CXX
)

# Active les extensions Linux/GNU (getline, DT_DIR, etc.) pour tout le projet
add_compile_definitions(_GNU_SOURCE)

# ============================================================
# 2. LANGUAGE CONFIGURATION
# ============================================================

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ============================================================
# 3. BUILD OPTIONS
# ============================================================

option(MONITORING_SYSTEM_BUILD_GUI
    "Build the graphical interface"
    OFF
)

option(MONITORING_SYSTEM_BUILD_TESTS
    "Build unit and integration tests"
    ON
)

include(CTest)

option(MONITORING_SYSTEM_ENABLE_WARNINGS
    "Enable compiler warnings"
    ON
)

# ============================================================
# 4. PLATFORM REQUIREMENTS
# ============================================================

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR
        "monitoring-system currently supports Linux only."
    )
endif()

find_package(Threads REQUIRED)

# ============================================================
# 5. COMPILER WARNINGS
# ============================================================

if(MONITORING_SYSTEM_ENABLE_WARNINGS)

    add_compile_options(
        $<$<COMPILE_LANGUAGE:C>:-Wall>
        $<$<COMPILE_LANGUAGE:C>:-Wextra>
        $<$<COMPILE_LANGUAGE:C>:-Wpedantic>

        $<$<COMPILE_LANGUAGE:CXX>:-Wall>
        $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
        $<$<COMPILE_LANGUAGE:CXX>:-Wpedantic>
    )

endif()

# ============================================================
# 6. INTERNAL LIBRARY
# ============================================================

add_library(monitoring_system_core STATIC

    # Collectors
    src/collectors/cpu.c
    src/collectors/disk.c
    src/collectors/memory.c
    src/collectors/network.c
    src/collectors/process.c
    src/collectors/system.c

    # Core
    src/core/metrics.c
    src/core/monitor.c
    src/core/scheduler.c

    # Engines
    src/engine/collector_engine.c
    src/engine/metrics_engine.c

    # IPC
    src/ipc/connection_manager.c
    src/ipc/protocol.c
    src/ipc/server_socket.c

    # Process management
    src/process_manager/process_control.c

    # Security
    src/security/authentication.c
    src/security/authorization.c

    # Storage
    src/storage/database.c
)

target_include_directories(monitoring_system_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(monitoring_system_core
    PUBLIC
        Threads::Threads
)

# ============================================================
# 7. DAEMON EXECUTABLE
# ============================================================

add_executable(monitoring-system-daemon

    src/daemon/main.c
    src/daemon/daemon.c
)

target_link_libraries(monitoring-system-daemon
    PRIVATE
        monitoring_system_core
)

# ============================================================
# 8. CLI EXECUTABLE
# ============================================================

add_executable(monitoring-system-cli

    src/cli/main.c
)

target_link_libraries(monitoring-system-cli
    PRIVATE
        monitoring_system_core
)

# ============================================================
# 9. GUI DEPENDENCIES
# ============================================================

if(MONITORING_SYSTEM_BUILD_GUI)

    # SDL3
    if(NOT EXISTS "${PROJECT_SOURCE_DIR}/third_party/SDL/CMakeLists.txt")
        message(FATAL_ERROR
            "SDL3 source not found in third_party/SDL"
        )
    endif()

    add_subdirectory(
        third_party/SDL
        EXCLUDE_FROM_ALL
    )

    # Dear ImGui
    set(IMGUI_DIR
        "${PROJECT_SOURCE_DIR}/third_party/imgui"
    )

    if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
        message(FATAL_ERROR
            "Dear ImGui source not found in third_party/imgui"
        )
    endif()

    add_library(imgui STATIC

        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp

        ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
        ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp
    )

    target_include_directories(imgui
        PUBLIC
            ${IMGUI_DIR}
            ${IMGUI_DIR}/backends
    )

    target_link_libraries(imgui
        PUBLIC
            SDL3::SDL3
    )

    # GUI executable
    add_executable(monitoring-system-gui
        src/gui/main.cpp
    )

    target_link_libraries(monitoring-system-gui
        PRIVATE
            monitoring_system_core
            imgui
            SDL3::SDL3
    )

endif()

# ============================================================
# 10. TEST CONFIGURATION
# ============================================================

if(MONITORING_SYSTEM_BUILD_TESTS)

   include(CTest)

   enable_testing()

   find_package(cmocka REQUIRED)

function(add_unit_test name_test source_path)
    add_executable(${name_test} ${source_path})

    target_link_libraries(${name_test} PRIVATE monitoring_system_core ${CMOCKA_LIBRARIES})
    target_include_directories(${name_test} PRIVATE ${CMOCKA_INCLUDE_DIR})
    add_test(NAME ${name_test} COMMAND ${name_test})
endfunction()


# Déclaration de notre test unitaire réseau 
add_unit_test(test_network tests/unit/collectors/test_network.c)
add_unit_test(test_cpu tests/unit/collectors/test_cpu.c)
add_unit_test(test_system tests/unit/collectors/test_system.c)
add_unit_test(test_disk tests/unit/collectors/test_disk.c)
add_unit_test(test_memory tests/unit/collectors/test_memory.c)
add_unit_test(test_process tests/unit/collectors/test_process.c)
add_unit_test(test_metrics_engine tests/unit/engine/test_metrics_engine.c)
add_unit_test(test_metrics tests/unit/core/test_metrics.c)
add_unit_test(test_daemon tests/unit/daemon/test_daemon.c)
target_sources(test_daemon PRIVATE src/daemon/daemon.c)
endif()



if(BUILD_TESTING)

    if(EXISTS "${PROJECT_SOURCE_DIR}/tests/CMakeLists.txt")
        add_subdirectory(tests)
    endif()

endif()

# ============================================================
# 11. BUILD INFORMATION
# ============================================================

message(STATUS "======================================")
message(STATUS " monitoring-system configuration")
message(STATUS "======================================")

message(STATUS "Version       : ${PROJECT_VERSION}")
message(STATUS "C Standard    : C${CMAKE_C_STANDARD}")
message(STATUS "C++ Standard  : C++${CMAKE_CXX_STANDARD}")
message(STATUS "GUI           : ${MONITORING_SYSTEM_BUILD_GUI}")
message(STATUS "Tests         : ${MONITORING_SYSTEM_BUILD_TESTS}")
message(STATUS "======================================")
