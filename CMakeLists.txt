cmake_minimum_required(VERSION 3.20)
project(MenuStandalone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MenuStandalone WIN32
    main.cpp
    Menu.h
    Settings.h
    Overlay.h
)

target_compile_definitions(MenuStandalone PRIVATE UNICODE _UNICODE NOMINMAX)

if (MSVC)
    target_compile_options(MenuStandalone PRIVATE /W4 /permissive- /O2)
    set_property(TARGET MenuStandalone PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
else()
    target_compile_options(MenuStandalone PRIVATE -O2 -Wall -Wextra)
    target_link_options(MenuStandalone PRIVATE
        -static -static-libgcc -static-libstdc++ -mwindows)
endif()

target_link_libraries(MenuStandalone PRIVATE
    user32 gdi32 winmm shell32
)

# assets/ precisa estar ao lado do exe na execucao
add_custom_command(TARGET MenuStandalone POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:MenuStandalone>/assets"
)
