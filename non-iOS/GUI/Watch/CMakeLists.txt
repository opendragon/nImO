#--------------------------------------------------------------------------------------------------
#
#  File:       non-iOS/GUI/Watch/CMakeLists.txt
#
#  Project:    nImO
#
#  Contains:   The CMAKE definitions for the Watch application.
#
#  Written by: Norman Jaffe
#
#  Copyright:  (c) 2024 by OpenDragon.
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
#  Created:    2024-04-12
#
#--------------------------------------------------------------------------------------------------

include_directories("${nImO_SOURCE_DIR}")
set(THIS_SOURCE_DIR ${nImO_SOURCE_DIR}/GUI/Watch)

set(THIS_TARGET nImOwatch)

if(WIN32)
    set(VERS_RESOURCE ${THIS_TARGET}.rc)
    configure_file(${THIS_SOURCE_DIR}/${THIS_TARGET}.rc.in ${THIS_TARGET}.rc)
else()
    set(VERS_RESOURCE "")
endif()

# Note that 'extra' components are needed beyond the minimal...
find_package(Qt6 REQUIRED COMPONENTS Widgets Gui Core Pdf Svg VirtualKeyboard)

qt_standard_project_setup()

# Set up our program
qt_add_executable(${THIS_TARGET}
                    ${THIS_SOURCE_DIR}/nImOwatchFilterDialog.cpp
                    ${THIS_SOURCE_DIR}/nImOwatchMain.cpp
                    ${THIS_SOURCE_DIR}/nImOwatchThread.cpp
                    ${THIS_SOURCE_DIR}/nImOwatchWindow.cpp
                    ${VERS_RESOURCE})

if(APPLE)
    set(MACOSX_BUNDLE_BUNDLE_NAME "${THIS_TARGET}")
    set(MACOSX_BUNDLE_BUNDLE_VERSION "${nImO_VERSION}")
    set(MACOSX_BUNDLE_COPYRIGHT "Copyright 2026 ${nImO_COMPANY}")
    set(MACOSX_BUNDLE_GUI_IDENTIFIER, "<unknown>")
    #set(MACOSX_BUNDLE_ICON_FILE "")
    set(MACOSX_BUNDLE_INFO_STRING "${nImO_VERSION}, Copyright 2026 ${nImO_COMPANY}")
    set(MACOSX_BUNDLE_LONG_VERSION_STRING "${nImO_VERSION}")
    set(MACOSX_BUNDLE_SHORT_VERSION_STRING "${nImO_VERSION}")
endif()

# Note that the order of inclusion of libraries is critical in Linux, as they appear to only be
# processed once.
target_link_libraries(${THIS_TARGET}
                        PRIVATE
                        ${nImO_LINK_LIBRARIES}
                        Qt6::Widgets
                        Qt6::Gui
                        Qt6::Core
                        Qt6::Pdf
                        Qt6::Svg
                        Qt6::VirtualKeyboard)

set_target_properties(${THIS_TARGET}
                        PROPERTIES
                        WIN32_EXECUTABLE TRUE
                        MACOSX_BUNDLE TRUE)

#fix_dynamic_libs(${THIS_TARGET})

qt_policy(SET QTP0007 NEW)

if(APPLE)
    set(deploy_tool_options_arg "")
elseif(WIN32)
    set(deploy_tool_options_arg -no-compiler-runtime)
else()
    set(deploy_tool_options_arg "")
endif()

install(TARGETS
        ${THIS_TARGET}
        BUNDLE DESTINATION .
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDER}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

qt_generate_deploy_app_script(TARGET
                                ${THIS_TARGET}
                                OUTPUT_SCRIPT deploy_script
                                NO_UNSUPPORTED_PLATFORM_ERROR
                                DEPLOY_TOOL_OPTIONS ${deploy_tool_options_arg})

install(SCRIPT ${deploy_script})

fix_app_dynamic_libs("" ${THIS_TARGET})

enable_testing()
