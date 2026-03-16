cmake_minimum_required(VERSION 3.15)

cmake_policy(SET CMP0091 NEW)

project(EMPTY LANGUAGES CXX)

# ======================================================================
# EMPTY - Template Tool
# Shares USB I/O code with AM3XVS project
# Build with: cmake -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release ..
# ======================================================================

if(NOT MSVC)
    message(FATAL_ERROR "This project requires MSVC compiler.")
endif()

# Path to AM3XVS shared source (sibling folder)
set(AM3XVS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../AM3XVS")

if(NOT EXISTS "${AM3XVS_DIR}/usb_io.cpp")
    message(FATAL_ERROR "Cannot find AM3XVS project at: ${AM3XVS_DIR}")
endif()

# Use static CRT (/MT)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Use static MFC
set(CMAKE_MFC_FLAG 1)

add_definitions(
    -D_WIN32_WINNT=0x0601
    -DWINVER=0x0601
    -D_MBCS
    -D_CRT_SECURE_NO_WARNINGS
    -D_WINDOWS
    -DHOST_BASED
)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W3 /EHsc /MP /wd4819")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od /Zi /D_DEBUG")

# ---- Source files ----
set(SOURCES
    EMPTY.cpp
    EMPTYDlg.cpp
    StdAfx.cpp
    debug_stub.cpp
    file.cpp
)

# Shared sources from AM3XVS
set(AM3XVS_SHARED_SOURCES
    ${AM3XVS_DIR}/usb_io.cpp
    ${AM3XVS_DIR}/OSUtil.cpp
    ${AM3XVS_DIR}/biosWindows.cpp
    ${AM3XVS_DIR}/tslog.cpp
    ${AM3XVS_DIR}/tsmutex.cpp
    ${AM3XVS_DIR}/tssemaphore.cpp
    ${AM3XVS_DIR}/tsthread.cpp
    ${AM3XVS_DIR}/tswindows.cpp
    ${AM3XVS_DIR}/tsmsgq.cpp
)

set(HEADERS
    EMPTY.h
    EMPTYDlg.h
    AM3XTEST.h
    Resource.h
    StdAfx.h
)

set(RESOURCE_FILE EMPTY.rc)

add_executable(${PROJECT_NAME} WIN32
    ${SOURCES}
    ${AM3XVS_SHARED_SOURCES}
    ${HEADERS}
    ${RESOURCE_FILE}
)

# EMPTY dir FIRST so local AM3XTEST.h takes priority
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${AM3XVS_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    version.lib
    setupapi.lib
    winmm.lib
    ws2_32.lib
    winspool.lib
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin/Debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin/Release"
)

message(STATUS "EMPTY configured successfully.")
message(STATUS "  AM3XVS dir: ${AM3XVS_DIR}")
