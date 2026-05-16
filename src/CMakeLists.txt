set(SOURCES
    visualizer_core.cpp
    renderer_sdl.cpp
    cava_wrapper.cpp
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

add_library(ocpulse-visualizer SHARED ${SOURCES})

target_link_libraries(ocpulse-visualizer PRIVATE ${SDL2_LIBRARIES})
target_include_directories(ocpulse-visualizer PRIVATE ${SDL2_INCLUDE_DIRS})

target_include_directories(ocpulse-visualizer PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_include_directories(ocpulse-visualizer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
