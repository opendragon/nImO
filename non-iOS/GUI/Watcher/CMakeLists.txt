cmake_minimum_required(VERSION 3.21)

if(THIS_SOURCE_DIR)
    set(THIS_SOURCE_DIR ${THIS_SOURCE_DIR}/Watcher)
else()
    set(THIS_SOURCE_DIR ".")
endif()
set(THIS_TARGET nImOwatcher)
set(THIS_RESOURCE_DIR "${THIS_SOURCE_DIR}/Resource")
set(THIS_SOURCE_DIR "${THIS_SOURCE_DIR}/Source")

project(${THIS_TARGET} VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(WIN32)
    set(VERS_RESOURCE ${THIS_TARGET}.rc)
    configure_file(${THIS_SOURCE_DIR}/${THIS_TARGET}.rc.in ${THIS_TARGET}.rc)
else()
    set(VERS_RESOURCE "")
endif()

include(FetchContent)

FetchContent_Declare(JUCE
                    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
                    GIT_TAG 9.0.0
                    GIT_SHALLOW TRUE)

FetchContent_MakeAvailable(JUCE)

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

# The following is to help CMake find nImO...
if(WIN32)
    set(nImO_DIR "C:/Program Files/nImO/lib")
else()
    set(nImO_DIR "/opt/nImO/lib")
endif()
find_package(nImO 1.0.0 REQUIRED)
if(nImO_FOUND)
    include_directories(${nImO_INCLUDE_DIRS})
    include(${nImO_DIR}/nImOfixDynamic.cmake NO_POLICY_SCOPE)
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

set(DONT_SET_USING_JUCE_NAMESPACE)

juce_add_gui_app(${THIS_TARGET}
                PRODUCT_NAME "${THIS_TARGET}"
                COMPANY_NAME "OpenDragon"
                COMPANY_WEBSITE "http://www.opendragon.com"
                COMPANY_COPYRIGHT "Copyright (c) 2026 by OpenDragon"
                FOLDER "${THIS_SOURCE_DIR}"
                ICON_BIG "${THIS_RESOURCE_DIR}/watcherIconBig.jpg"
                #LOCAL_NETWORK_PERMISSION_ENABLED TRUE
                #LOCAL_NETWORK_PERMISSION_TEXT "${THIS_TARGET} needs local network access in order to connect to nImO services."
                NETWORK_MULTICAST_ENABLED TRUE)

juce_generate_juce_header(${THIS_TARGET})

target_sources(${THIS_TARGET} PRIVATE
                ${THIS_SOURCE_DIR}/WatcherApplication.cpp
                ${THIS_SOURCE_DIR}/WatcherBreakHandler.cpp
                ${THIS_SOURCE_DIR}/WatcherFilterComponent.cpp
                ${THIS_SOURCE_DIR}/WatcherMain.cpp
                ${THIS_SOURCE_DIR}/WatcherMainComponent.cpp
                ${THIS_SOURCE_DIR}/WatcherMainWindow.cpp
                ${THIS_SOURCE_DIR}/WatcherMenuBar.cpp
                ${THIS_SOURCE_DIR}/WatcherThread.cpp
                ${VERS_RESOURCE})

target_include_directories(${THIS_TARGET} PRIVATE ${THIS_SOURCE_DIR})

target_link_libraries(${THIS_TARGET} PRIVATE
                        juce::juce_core
                        juce::juce_data_structures
                        juce::juce_events
                        juce::juce_graphics
                        juce::juce_gui_basics
                        juce::juce_gui_extra
                        ${Boost_LIBRARIES}
                        ${nImO_LIBRARY}
                        ${odl_LIBRARY})

set_target_properties(${THIS_TARGET}
                        PROPERTIES
                        MACOSX_BUNDLE TRUE
                        MACOSX_BUNDLE_INFO_PLIST ${THIS_SOURCE_DIR}/Info-app.plist
                        EXCLUDE_FROM_ALL TRUE)

fix_app_dynamic_libs("${THIS_TARGET}_artefacts/${CMAKE_BUILD_TYPE}/" ${THIS_TARGET})
