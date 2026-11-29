cmake_minimum_required(VERSION 3.28 FATAL_ERROR)

project(wx_cmake_fetchcontent_template LANGUAGES CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(wxBUILD_SHARED OFF)

message(STATUS "Fetching wxWidgets...")

FetchContent_Declare(
   wxWidgets
   GIT_REPOSITORY https://github.com/wxWidgets/wxWidgets.git
   GIT_TAG v3.2.11
   GIT_SHALLOW ON
)
FetchContent_MakeAvailable(wxWidgets)

set(SRCS 
   src/main.cpp
)

set(MODULES 
   src/modules/database/connection.cppm
   src/modules/common/defines.cppm
)

add_executable(main WIN32 ${SRCS})

target_sources(main
   PRIVATE
      FILE_SET CXX_MODULES FILES
         ${MODULES}
      )
target_link_libraries(main PRIVATE wxcore wxnet)