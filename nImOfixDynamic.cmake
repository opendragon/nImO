#
#  nImOfixDynamic.cmake
#  ----------------------------------
#
#  Project     nImO
#  Created by  Norman Jaffe on 2026/11/27
#
#  Copyright:  (c) 2026 by OpenDragon.
#
#  All rights reserved. Redistribution and use in source and binary forms, with or
#  without modification, are permitted provided that the following conditions are met:
#  * Redistributions of source code must retain the above copyright notice, this list
#  of conditions and the following disclaimer.
#  * Redistributions in binary form must reproduce the above copyright notice, this
#  list of conditions and the following disclaimer in the documentation and / or
#  other materials provided with the distribution.
#  * Neither the name of the copyright holders nor the names of its contributors may
#  be used to endorse or promote products derived from this software without
#  specific prior written permission.
#
#  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
#  EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
#  OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
#  SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
#  INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
#  TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
#  BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
#  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
#  ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
#  DAMAGE.

if(APPLE)
    function(fix_dynamic_libs target)
        add_custom_command(TARGET ${target} POST_BUILD COMMAND install_name_tool -change
                            libnImOcommon.dylib "@rpath/libnImOcommon.dylib" ${target})

        add_custom_command(TARGET ${target} POST_BUILD COMMAND install_name_tool -change
                            ${odl_LIBRARY_ROOT} "@rpath/${odl_LIBRARY_ROOT}" ${target})

    endfunction()
    function(fix_app_dynamic_libs path target)
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            mkdir -p ${path}${target}.app/Contents/Frameworks)
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            cp ${odl_LIBRARY} ${nImO_LIBRARY} ${path}${target}.app/Contents/Frameworks)
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            install_name_tool -change libnImOcommon.dylib
                            @executable_path/../Frameworks/libnImOcommon.dylib ${path}${target}.app/Contents/MacOS/${target})
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            install_name_tool -change ${odl_LIBRARY_ROOT}
                            @executable_path/../Frameworks/${odl_LIBRARY_ROOT} ${path}${target}.app/Contents/MacOS/${target})
        add_custom_command(TARGET ${target}
                            POST_BUILD COMMAND
                            install_name_tool -change "@rpath/${odl_LIBRARY_ROOT}"
                            @executable_path/../Frameworks/${odl_LIBRARY_ROOT} ${path}${target}.app/Contents/MacOS/${target})
    endfunction()
elseif(UNIX)
    function(fix_dynamic_libs target)
    endfunction()
    function(fix_app_dynamic_libs path target)
    endfunction()
else()
# Do nothing
    function(fix_dynamic_libs target)
    endfunction()
    function(fix_app_dynamic_libs path target)
    endfunction()
endif()
