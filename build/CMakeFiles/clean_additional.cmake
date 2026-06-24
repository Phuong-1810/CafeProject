# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\CafeProjectQt_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\CafeProjectQt_autogen.dir\\ParseCache.txt"
  "CafeProjectQt_autogen"
  )
endif()
