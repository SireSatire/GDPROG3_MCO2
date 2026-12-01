# CMakeList.txt : CMake project for MCO2, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (MCO2 "MCO2.cpp" "MCO2.h" "Map.h" "Map.cpp" "Node.h" "Node.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET MCO2 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
