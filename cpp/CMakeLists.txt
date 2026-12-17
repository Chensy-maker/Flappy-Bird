cmake_minimum_required(VERSION 3.20)
project(FlappyBirdCpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)

add_library(flappy_core src/Game.cpp src/Physics.cpp src/ScoreStore.cpp)
target_include_directories(flappy_core PUBLIC include)

add_library(flappy_platform src/Input.cpp src/Renderer.cpp src/Audio.cpp)
target_link_libraries(flappy_platform PUBLIC flappy_core PkgConfig::SDL2
    PkgConfig::SDL2_IMAGE PkgConfig::SDL2_MIXER)
target_compile_definitions(flappy_platform PUBLIC SDL_MAIN_HANDLED)

add_executable(flappy_bird_cpp src/main.cpp)
target_link_libraries(flappy_bird_cpp PRIVATE flappy_platform)

foreach(target flappy_core flappy_platform flappy_bird_cpp)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

# 每次构建同步素材，程序无需从源码目录启动。
add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:flappy_bird_cpp>/assets"
    VERBATIM)
add_dependencies(flappy_bird_cpp copy_assets)

include(CTest)
if(BUILD_TESTING)
    add_executable(core_tests tests/core_tests.cpp)
    target_link_libraries(core_tests PRIVATE flappy_core)
    add_test(NAME core COMMAND core_tests)

    add_executable(platform_tests tests/platform_tests.cpp)
    target_link_libraries(platform_tests PRIVATE flappy_platform)
    add_dependencies(platform_tests copy_assets)
    add_test(NAME platform COMMAND platform_tests "$<TARGET_FILE_DIR:flappy_bird_cpp>/assets")
    set_tests_properties(platform PROPERTIES ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
    add_test(NAME audio_unavailable COMMAND platform_tests "$<TARGET_FILE_DIR:flappy_bird_cpp>/assets" silent)
    set_tests_properties(audio_unavailable PROPERTIES
        ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=unavailable")
endif()

set(CPACK_PACKAGE_NAME "flappy-bird-cpp")
set(CPACK_SOURCE_GENERATOR "TGZ;ZIP")
set(CPACK_SOURCE_IGNORE_FILES "/build[^/]*/;/[.]git/;/[.]vscode/;/[.]idea/;[.]tmp$;[.]zip$;[.]tar[.]gz$")
include(CPack)
