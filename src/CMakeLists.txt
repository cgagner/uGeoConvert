#--------------------------------------------------------
# The CMakeLists.txt for:                     uGeoConvert
# Author(s): Christopher Gagner
#--------------------------------------------------------

SET(SRC
  main.cpp
)

ADD_EXECUTABLE(uGeoConvert ${SRC})

TARGET_LINK_LIBRARIES(uGeoConvert
   ${MOOSGeodesy_LIBRARIES}
   m
   pthread)

