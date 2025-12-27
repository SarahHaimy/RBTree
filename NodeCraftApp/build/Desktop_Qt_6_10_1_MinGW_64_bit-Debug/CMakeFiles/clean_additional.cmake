# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
<<<<<<< HEAD
  "CMakeFiles\\MyApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MyApp_autogen.dir\\ParseCache.txt"
  "CMakeFiles\\NodeCraftApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\NodeCraftApp_autogen.dir\\ParseCache.txt"
  "MyApp_autogen"
=======
  "CMakeFiles\\NodeCraftApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\NodeCraftApp_autogen.dir\\ParseCache.txt"
>>>>>>> fcac033c291d49fff5b20a566860f46ae53723c3
  "NodeCraftApp_autogen"
  )
endif()
