cmake_minimum_required(VERSION 3.20)
project(GalaxyDefender)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Galaxy Defender: Last Hope
#
# macOS build notes (CLion):
#   Install dependencies once via Homebrew:
#       brew install freeglut glew
#
#   CMake will find them automatically via find_package/find_library below.
#   OpenGL / GLUT / GLU are provided by the macOS system frameworks.
# ---------------------------------------------------------------------------

if(APPLE)
    # Use the system OpenGL/GLUT frameworks, but prefer Homebrew's freeglut
    # if present (macOS's built-in GLUT is deprecated but still linkable).
    find_path(FREEGLUT_INCLUDE_DIR GL/freeglut.h
        PATHS /opt/homebrew/include /usr/local/include)
    find_library(FREEGLUT_LIBRARY glut
        PATHS /opt/homebrew/lib /usr/local/lib)

    find_path(GLEW_INCLUDE_DIR GL/glew.h
        PATHS /opt/homebrew/include /usr/local/include)
    find_library(GLEW_LIBRARY GLEW
        PATHS /opt/homebrew/lib /usr/local/lib)

    find_package(OpenGL REQUIRED)
else()
    find_package(OpenGL REQUIRED)
    find_package(GLUT REQUIRED)
    find_package(GLEW REQUIRED)
endif()

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(GalaxyDefender ${SOURCES})

target_include_directories(GalaxyDefender PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${FREEGLUT_INCLUDE_DIR}
    ${GLEW_INCLUDE_DIR}
)

if(APPLE)
    target_link_libraries(GalaxyDefender
        ${FREEGLUT_LIBRARY}
        ${GLEW_LIBRARY}
        OpenGL::GL
        OpenGL::GLU
        "-framework Cocoa"
    )
else()
    target_link_libraries(GalaxyDefender
        GLUT::GLUT
        GLEW::GLEW
        OpenGL::GL
        OpenGL::GLU
    )
endif()

# Copy assets next to the built binary so relative paths ("assets/...") work
add_custom_command(TARGET GalaxyDefender POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:GalaxyDefender>/assets
)
