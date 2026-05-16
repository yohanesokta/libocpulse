set(SOURCES main.cpp)

add_executable(ocpulse-example ${SOURCES})

target_link_libraries(ocpulse-example PRIVATE ocpulse-visualizer)
