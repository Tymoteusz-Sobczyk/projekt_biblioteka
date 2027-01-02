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
 
set(PostgreSQL_ROOT "C:/PostgreSQL/19")
set(PostgreSQL_LIBRARY "C:/PostgreSQL/19/lib/libpq.lib" CACHE FILEPATH "" FORCE)
set(SKIP_BUILD_TEST ON CACHE BOOL "" FORCE)

message(STATUS "Fetching libpqxx...")

FetchContent_Declare(
   libpqxx
   GIT_REPOSITORY https://github.com/jtv/libpqxx.git
   GIT_TAG 8.0.0
   GIT_SHALLOW ON
)
FetchContent_MakeAvailable(libpqxx)

# silence a build failing warning
target_compile_options(pqxx PRIVATE -Wno-c++11-narrowing)

set(SRCS 
   src/main.cpp
)

set(MODULES 
   src/modules/login/connection.cppm
   src/modules/login/stream_handle.cppm
   src/modules/common/defines.cppm
   src/modules/common/table.cppm
   src/modules/common/exception_handler.cppm
   src/modules/main/mainFrame.cppm
   src/modules/main/booksNote.cppm
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
   add_executable(main WIN32 ${SRCS})
else()
   add_executable(main ${SRCS})
endif()

target_sources(main
   PRIVATE
      FILE_SET CXX_MODULES FILES
         ${MODULES}
)
      
target_link_libraries(main PRIVATE wxcore wxnet pqxx)

file(GLOB PG_DLLS "C:/PostgreSQL/19/bin/*.dll")

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${PG_DLLS}
        $<TARGET_FILE_DIR:main>
)