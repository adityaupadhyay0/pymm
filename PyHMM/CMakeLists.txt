# Minimum CMake version
cmake_minimum_required(VERSION 3.12)

# Project name and language
project(PyHMM LANGUAGES CXX)

# Set C++ standard to 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Find Dependencies ---

# Find pybind11
find_package(pybind11 REQUIRED)

# Find or Fetch Eigen
find_package(Eigen3 3.3 QUIET)
if(NOT Eigen3_FOUND)
    message(STATUS "Eigen3 not found. Fetching from source...")
    include(FetchContent)
    FetchContent_Declare(
        Eigen3
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_TAG 3.4.0
    )
    FetchContent_MakeAvailable(Eigen3)
    message(STATUS "Eigen3 fetched and configured.")
else()
    message(STATUS "Found Eigen3: ${Eigen3_VERSION_STRING}")
endif()

# Find OpenMP for parallelization
find_package(OpenMP)
if(OpenMP_FOUND)
    message(STATUS "OpenMP found, enabling parallelization.")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
else()
    message(WARNING "OpenMP not found. The project will be built without parallelization.")
endif()


# --- Core C++ Library ---

# Add the cpp_core include directory
include_directories(cpp_core/include)

# Gather all source files for the core library
file(GLOB CORE_SOURCES "cpp_core/src/*.cpp")

# Define the core library as a STATIC library
add_library(cpp_core STATIC ${CORE_SOURCES})
set_target_properties(cpp_core PROPERTIES CXX_VISIBILITY_PRESET hidden)

# Link cpp_core against Eigen and OpenMP
target_link_libraries(cpp_core PRIVATE Eigen3::Eigen)
if(OpenMP_FOUND)
    target_link_libraries(cpp_core PRIVATE OpenMP::OpenMP_CXX)
endif()

# --- Python API Bindings ---

# Define the pybind11 module
# The first argument is the module name, which is what you'll import in Python
pybind11_add_module(pyhmm_core python_api/bindings.cpp)

# Link the Python module to our core C++ library
target_link_libraries(pyhmm_core PRIVATE cpp_core)

# Add pybind11's include directories to the module
target_include_directories(pyhmm_core PRIVATE ${pybind11_INCLUDE_DIRS})
