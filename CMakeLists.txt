# Require at least version 3.2 of cmake
cmake_minimum_required(VERSION 3.28 FATAL_ERROR)

# Name of the project
project(Test_Project)

# Geant4 package is required for this project
find_package(Geant4 REQUIRED ui_all vis_all)

include(${Geant4_USE_FILE})

# Later will use the include and src directories in the project
include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)

file(GLOB MACRO_FILES "macros/*.mac")
file(COPY ${MACRO_FILES} DESTINATION ${CMAKE_BINARY_DIR})

# Name of the executable
add_executable(sim sim.cc ${sources})
target_link_libraries(sim ${Geant4_LIBRARIES})

add_custom_target(Test_Project DEPENDS sim)