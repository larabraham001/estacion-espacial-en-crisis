cmake_minimum_required(VERSION 3.16)
project(EstacionEnCrisis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(SFML)

file(GLOB_RECURSE FUENTES CONFIGURE_DEPENDS src/*.cpp)
add_executable(EstacionEnCrisis ${FUENTES})
target_compile_definitions(EstacionEnCrisis PRIVATE
    RUTA_ASSETS="${CMAKE_SOURCE_DIR}/assets/")
target_link_libraries(EstacionEnCrisis PRIVATE SFML::Graphics)
target_include_directories(EstacionEnCrisis PRIVATE src)