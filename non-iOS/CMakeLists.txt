#--------------------------------------------------------------------------------------------------
#
#  File:       non-iOS/CMakeLists.txt
#
#  Project:    nImO
#
#  Contains:   The common CMAKE definitions for the nImO project.
#
#  Written by: Norman Jaffe
#
#  Copyright:  (c) 2016 by OpenDragon.
#
#              All rights reserved. Redistribution and use in source and binary forms, with or
#              without modification, are permitted provided that the following conditions are met:
#                * Redistributions of source code must retain the above copyright notice, this list
#                  of conditions and the following disclaimer.
#                * Redistributions in binary form must reproduce the above copyright notice, this
#                  list of conditions and the following disclaimer in the documentation and / or
#                  other materials provided with the distribution.
#                * Neither the name of the copyright holders nor the names of its contributors may
#                  be used to endorse or promote products derived from this software without
#                  specific prior written permission.
#
#              THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
#              EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
#              OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
#              SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
#              INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
#              TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
#              BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
#              CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
#              ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
#              DAMAGE.
#
#  Created:    2016-02-18
#
#--------------------------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.12 FATAL_ERROR)

set(PROJECT_NAME "nImO")

project(${PROJECT_NAME}
        HOMEPAGE_URL "https://github.com/opendragon/nImO"
        LANGUAGES C CXX)

if(WIN32)
    set(CMAKE_CONFIGURATION_TYPES Debug Release CACHE INTERNAL "" FORCE)
endif()

if(APPLE)
    execute_process(COMMAND uname -m
                    OUTPUT_VARIABLE CPU_TYPE
                    OUTPUT_STRIP_TRAILING_WHITESPACE)
    execute_process(COMMAND sw_vers -productVersion
                    OUTPUT_VARIABLE SYS_VERSION
                    OUTPUT_STRIP_TRAILING_WHITESPACE)

    set(CMAKE_OSX_ARCHITECTURES ${CPU_TYPE} CACHE STRING "Build architectures for Mac OSX")
    set(CMAKE_OSX_DEPLOYMENT_TARGET ${SYS_VERSION} CACHE STRING "Deployment target for Mac OSX")
endif()

include(../nImOcommonSettings.cmake NO_POLICY_SCOPE)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Make some flags to control the build flags visibilities
mark_as_advanced(CLEAR BUILD_SHARED_LIBS)
mark_as_advanced(SET CMAKE_INSTALL_RPATH)
mark_as_advanced(SET CMAKE_BUILD_WITH_INSTALL_RPATH)

if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    set(LINUX ON)
    if(CMAKE_HOST_SYSTEM_PROCESSOR STREQUAL "unknown")
        set(UNKNOWN_CPU ON)
    else()
        set(UNKNOWN_CPU OFF)
    endif()
else()
    set(LINUX OFF)
    set(UNKNOWN_CPU OFF)
endif()

if(WIN32)
    set(CMAKE_INSTALL_PREFIX "C:/Program Files/nImO" CACHE STRING "Fixes install path for nImO" FORCE)
else()
    set(CMAKE_INSTALL_PREFIX "/opt/nImO" CACHE STRING "Fixes install path for nImO" FORCE)
endif()

set(CMAKE_CXX_FLAGS "-DNCURSES_NOMACROS -Wno-unknown-warning-option -fPIC -Wall -Wextra -Wno-deprecated-builtins" CACHE STRING "Fixes linking error for nImO" FORCE)
set(E_PATH "@executable_path")
if(APPLE)
    set(CMAKE_EXE_LINKER_FLAGS "-headerpad_max_install_names" CACHE STRING "Increases link limit"
        FORCE)
    set(CMAKE_INSTALL_RPATH
"${E_PATH}/../lib;${E_PATH}/../nImO;${E_PATH}/../odl;${E_PATH}/../../nImO;${E_PATH}/../../odl;${CMAKE_INSTALL_PREFIX}/lib;${CMAKE_INSTALL_PREFIX}/../odl/lib"
        CACHE STRING "Fixes rpath" FORCE)
    set(CMAKE_BUILD_WITH_INSTALL_RPATH ON CACHE BOOL "Make sure to use rpath")
elseif(LINUX)
    set(CMAKE_INSTALL_RPATH
"${E_PATH}/../lib;${E_PATH}/../nImO;${E_PATH}/../odl;${E_PATH}/../../nImO;${E_PATH}/../../odl;${CMAKE_INSTALL_PREFIX}/lib;${CMAKE_INSTALL_PREFIX}/../odl/lib"
        CACHE STRING "Fixes rpath" FORCE)
    set(CMAKE_BUILD_WITH_INSTALL_RPATH ON CACHE BOOL "Make sure to use rpath")
elseif(UNIX)
    set(CMAKE_INSTALL_RPATH
"${E_PATH}/../lib;${E_PATH}/../nImO;${E_PATH}/../odl;${E_PATH}/../../nImO;${E_PATH}/../../odl;${CMAKE_INSTALL_PREFIX}/lib;${CMAKE_INSTALL_PREFIX}/../odl/lib"
        CACHE STRING "Fixes rpath" FORCE)
    set(CMAKE_BUILD_WITH_INSTALL_RPATH ON CACHE BOOL "Make sure to use rpath")
else()
    if(NOT ("${CMAKE_EXE_LINKER_FLAGS}" MATCHES ".*NODEFAULTLIB:libcmt.*"))
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /NODEFAULTLIB:libcmt" CACHE STRING
            "Flags used by the linker." FORCE)
    endif()
endif()
set(CMAKE_USE_RELATIVE_PATHS ON CACHE BOOL "Always set file paths as relative")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32)
    option(WIN64 "Build 64-bit binaries" ON)
else()
    set(WIN64 OFF)
endif()

option(nImO_BuildGUIApps "Build the GUI applications" ON)
option(nImO_BuildProgrammableServices "Build the programmable services" ON)
option(nImO_ChattyStart "Report the version numbers when launching an executable" OFF)

option(nImO_ChattyTcpUdpLogging "Log the TCP/IP and UDP/IP operations" OFF)
mark_as_advanced(nImO_ChattyTcpUdpLogging)

option(nImO_DO_SWIG "Build the SWIG files" OFF)

# Add the nImO target path so that nImO can be found
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_INSTALL_PREFIX}")

# Find SWIG
if(nImO_DO_SWIG)
    find_package(SWIG REQUIRED)
    include(${SWIG_USE_FILE})
    set(CMAKE_SWIG_FLAGS "")
endif()

set(Boost_USE_MULTITHREADED ON)
set(Boost_USE_DEBUG_LIBS OFF)
set(Boost_USE_RELEASE_LIBS ON)
if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.30")
    cmake_policy(SET CMP0167 NEW)
endif()
find_package(Boost 1.71 REQUIRED COMPONENTS atomic exception filesystem thread OPTIONAL_COMPONENTS process)
if(Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIRS})
    link_directories(${Boost_LIBRARY_DIRS})
endif()

list(APPEND CMAKE_PREFIX_PATH $ENV{CMAKE_PREFIX_PATH})

set(nImO_SQLITE_DIR "${PROJECT_SOURCE_DIR}/../SQLite")
set(nImO_THIRD_PARTY_DIR "${PROJECT_SOURCE_DIR}/../ThirdParty")

if(WIN32)
    set(nImO_RUN_CONFIG_DIR_ "C:/nImO/")
else()
    set(nImO_RUN_CONFIG_DIR_ "/etc/nImO/")
endif()

configure_file("${nImO_SOURCE_DIR}/nImO/nImOconfig.h.in" "${nImO_SOURCE_DIR}/nImO/nImOconfig.h")
configure_file(${nImO_CONFIG_DIR}/nImOConfigVersion.cmake.in
                ${CMAKE_CURRENT_BINARY_DIR}/nImOConfigVersion.cmake @ONLY)

include_directories("${nImO_SOURCE_DIR}/nImO"
                    "${nImO_THIRD_PARTY_DIR}")

if(WIN32)
    set(BONJOUR_DIR "C:/Program Files/Bonjour SDK")
    if(WIN64)
        set(BONJOUR_LIB "${BONJOUR_DIR}/Lib/x64/dnssd.lib")
    else()
        set(BONJOUR_LIB "${BONJOUR_DIR}/Lib/Win32/dnssd.lib")
    endif()
    include_directories("${BONJOUR_DIR}/Include")
else()
    set(BONJOUR_LIB "")
endif()

# The following is to help CMake find ODL...
if(WIN32)
    set(odl_DIR "C:/Program Files/ODL/lib")
else()
    set(odl_DIR "/opt/odl/lib")
endif()
find_package(odl 1.0.0 REQUIRED)
if(odl_FOUND)
    include_directories(${odl_INCLUDE_DIRS})
endif()

# The following is to help CMake find mdns_plusplus...
if(WIN32)
    set(mdns_plusplus_DIR "C:/Program Files/mdns_plusplus/lib")
else()
    set(mdns_plusplus_DIR "/opt/mdns_plusplus/lib")
endif()
find_package(mdns_plusplus 1.0.0 REQUIRED)
if(mdns_plusplus_FOUND)
    include_directories(${mdns_plusplus_INCLUDE_DIRS})
endif()

set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)

if(WIN32)
    set(OTHER_LIBS "ws2_32.lib")
else()
    set(OTHER_LIBS "")
endif()

if(LINUX)
    set(DL_LIB "dl")
else()
    set(DL_LIB "")
endif()

set(nImO_LINK_LIBRARIES nImOcommon ${odl_LIBRARY} ${BONJOUR_LIB} ${Boost_LIBRARIES} ${OTHER_LIBS} Threads::Threads ${DL_LIB})

if(LINUX)
#    set(nImO_LINK_LIBRARIES ${nImO_LINK_LIBRARIES} dns_sd)
endif()

if(APPLE)
    function(fix_dynamic_libs target)
        add_custom_command(TARGET ${target} POST_BUILD COMMAND install_name_tool -change
                            libnImOcommon.dylib "@rpath/libnImOcommon.dylib" ${target})

        add_custom_command(TARGET ${target} POST_BUILD COMMAND install_name_tool -change
                            ${odl_LIBRARY_ROOT} "@rpath/${odl_LIBRARY_ROOT}" ${target})

    endfunction()
    function(fix_app_dynamic_libs target)
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            mkdir -p ${target}.app/Contents/Frameworks)
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            cp ${odl_LIBRARY} ../../nImO/libnImOcommon.dylib ${target}.app/Contents/Frameworks)
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            install_name_tool -change libnImOcommon.dylib
                            @executable_path/../Frameworks/libnImOcommon.dylib ${target}.app/Contents/MacOS/${target})
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            install_name_tool -change ${odl_LIBRARY_ROOT}
                            @executable_path/../Frameworks/${odl_LIBRARY_ROOT} ${target}.app/Contents/MacOS/${target})
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            install_name_tool -change "@rpath/${odl_LIBRARY_ROOT}"
                            @executable_path/../Frameworks/${odl_LIBRARY_ROOT} ${target}.app/Contents/MacOS/${target})
    endfunction()
elseif(UNIX)
    function(fix_dynamic_libs target)
    endfunction()
    function(fix_app_dynamic_libs target)
    endfunction()
else()
# Do nothing
    function(fix_dynamic_libs target)
    endfunction()
    function(fix_app_dynamic_libs target)
    endfunction()
endif()

install(FILES
        ${nImO_CONFIG_DIR}/nImOConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/nImOConfigVersion.cmake
        DESTINATION ${LIB_DEST}
        COMPONENT scripts)

install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/nimo-config.txt
        ${CMAKE_CURRENT_BINARY_DIR}/nimo-services.txt
        DESTINATION ${nImO_RUN_CONFIG_DIR_}
        COMPONENT configurations)

install(PROGRAMS
        ${CMAKE_CURRENT_BINARY_DIR}/nimo.sh
        DESTINATION bin
        COMPONENT applications
        RENAME nimo)

install(EXPORT ${PROJECT_NAME}
        DESTINATION ${LIB_DEST})

add_subdirectory(nImO)
add_subdirectory(CPack)
add_subdirectory(examples)
if(nImO_BuildGUIApps)
    add_subdirectory(GUI)
endif()
add_subdirectory(Launcher)
if(nImO_BuildProgrammableServices)
    add_subdirectory(ProgrammableServices)
endif()
add_subdirectory(Registry)
add_subdirectory(Signals)
add_subdirectory(Tests)
add_subdirectory(Tools)
add_subdirectory(Wiring)

enable_testing()
