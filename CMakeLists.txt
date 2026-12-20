
cmake_minimum_required(VERSION 3.20)

project(Totosafio
    VERSION 1.0.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)

add_executable(Totosafio
    src/main.c

    src/ui/window.c
    src/ui/header.c
    src/ui/user_card.c
    src/ui/settings.c
    src/ui/console.c
    src/ui/effects.c
    src/ui/progress.c
)

target_include_directories(Totosafio
    PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(Totosafio
    PRIVATE
    PkgConfig::GTK4
)

file(COPY
    ${CMAKE_SOURCE_DIR}/assets
    DESTINATION ${CMAKE_BINARY_DIR}
)
