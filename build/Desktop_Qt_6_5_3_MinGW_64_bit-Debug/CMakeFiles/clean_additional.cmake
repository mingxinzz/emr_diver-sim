# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\diver-sim_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\diver-sim_autogen.dir\\ParseCache.txt"
  "diver-sim_autogen"
  )
endif()
