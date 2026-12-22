cmake_minimum_required(VERSION 3.22)
project(ParcelPanic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Help CMake locate SFML 3.1 on Windows if installed in C:/SFML-3.1.0
if(WIN32 AND NOT CMAKE_PREFIX_PATH AND EXISTS "C:/SFML-3.1.0")
    list(APPEND CMAKE_PREFIX_PATH "C:/SFML-3.1.0")
endif()

find_package(SFML 3 COMPONENTS Graphics Window Audio System REQUIRED)

set(SOURCES
    main.cpp
    Game.cpp
    Player.cpp
    Vehicle.cpp
    Traffic.cpp
    Obstacle.cpp
    Package.cpp
    Road.cpp
    HUD.cpp
    SoundManager.cpp
)

set(HEADERS
    Constants.h
    Game.h
    Player.h
    Vehicle.h
    Traffic.h
    Obstacle.h
    Package.h
    Road.h
    HUD.h
    SoundManager.h
)

add_executable(ParcelPanic ${SOURCES} ${HEADERS})

target_link_libraries(ParcelPanic PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::Audio
    SFML::System
)

# Copy assets, sounds, and high-score file beside the built executable
add_custom_command(TARGET ParcelPanic POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:ParcelPanic>/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/sounds"
        "$<TARGET_FILE_DIR:ParcelPanic>/sounds"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/scores.txt"
        "$<TARGET_FILE_DIR:ParcelPanic>/scores.txt"
)

# Copy SFML runtime DLLs next to the executable on Windows
if(WIN32 AND TARGET SFML::Graphics)
    add_custom_command(TARGET ParcelPanic POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ParcelPanic>
            $<TARGET_FILE_DIR:ParcelPanic>
        COMMAND_EXPAND_LISTS
    )
endif()
