cmake_minimum_required(VERSION 3.10)
project(PerformanceThingy)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL2 REQUIRED)

add_executable(PerformanceThingy
    src/main.cpp
    src/App.cpp
    src/SystemInfo.cpp
)

target_include_directories(PerformanceThingy PRIVATE
  ${SDL2_INCLUDE_DIRS}
  src
)

target_link_libraries(PerformanceThingy
  ${SDL2_LIBRARIES}
)

