set(SOURCES
    visualizer_core.cpp
    renderer_sdl.cpp
)

if (UNIX AND NOT APPLE)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(PULSE REQUIRED libpulse libpulse-simple)
    pkg_check_modules(SDL2 REQUIRED sdl2)
    
    list(APPEND SOURCES audio_pulseaudio.cpp)
    
    add_library(ocpulse-visualizer SHARED ${SOURCES})
    
    target_link_libraries(ocpulse-visualizer PRIVATE ${PULSE_LIBRARIES} ${SDL2_LIBRARIES})
    target_include_directories(ocpulse-visualizer PRIVATE ${PULSE_INCLUDE_DIRS} ${SDL2_INCLUDE_DIRS})
    
elseif (WIN32)
    find_package(SDL2 REQUIRED)
    list(APPEND SOURCES audio_wasapi.cpp)
    
    add_library(ocpulse-visualizer SHARED ${SOURCES})
    
    target_link_libraries(ocpulse-visualizer PRIVATE SDL2::SDL2 ole32 avrt)
endif()

target_include_directories(ocpulse-visualizer PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_include_directories(ocpulse-visualizer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
