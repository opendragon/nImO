//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/ArgumentDescriptors/nImOportArgumentDescriptor.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the minimal functionality required to represent a port
//              number command-line argument.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2015 by OpenDragon.
//
//              All rights reserved. Redistribution and use in source and binary forms, with or
//              without modification, are permitted provided that the following conditions are met:
//                * Redistributions of source code must retain the above copyright notice, this list
//                  of conditions and the following disclaimer.
//                * Redistributions in binary form must reproduce the above copyright notice, this
//                  list of conditions and the following disclaimer in the documentation and / or
//                  other materials provided with the distribution.
//                * Neither the name of the copyright holders nor the names of its contributors may
//                  be used to endorse or promote products derived from this software without
//                  specific prior written permission.
//
//              THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
//              EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
//              OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
//              SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
//              INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
//              TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
//              BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//              CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
//              ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
//              DAMAGE.
//
//  Created:    2015-05-21
//
//--------------------------------------------------------------------------------------------------

#include <ArgumentDescriptors/nImOportArgumentDescriptor.h>

#include <BasicTypes/nImOlogical.h>
#include <BasicTypes/nImOstring.h>
#include <Containers/nImOmap.h>
#include <nImOargumentParameterKeys.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The definition for the minimal functionality required to represent a port number
 command-line argument. */
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Namespace references
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Private structures, constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Global constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Local functions
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Class methods
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Constructors and Destructors
#endif // defined(__APPLE__)

nImO::PortArgumentDescriptor::PortArgumentDescriptor
    (CRef(std::string)  argName,
     CRef(std::string)  argDescription,
     const ArgumentMode argMode,
     const int          defaultValue,
     const bool         isSystemPort) :
        inherited{argName, argDescription, argMode, defaultValue, true,
                    isSystemPort ? 0 : kMinimumPortAllowed, true, kMaximumPortAllowed},
        _isSystemPort{isSystemPort}
{
    ODL_ENTER(); //####
    ODL_S2s(argName, argDescription); //####
    ODL_I2(StaticCast(int64_t, argMode), defaultValue); //####
    ODL_B1(isSystemPort); //####
    ODL_EXIT_P(this); //####
} // nImO::PortArgumentDescriptor::PortArgumentDescriptor

nImO::PortArgumentDescriptor::PortArgumentDescriptor
    (CRef(PortArgumentDescriptor)   other) :
        inherited{other}, _isSystemPort{other._isSystemPort}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::PortArgumentDescriptor::PortArgumentDescriptor

nImO::PortArgumentDescriptor::PortArgumentDescriptor
    (PortArgumentDescriptor &&  other)
    noexcept :
        inherited{std::move(other)}, _isSystemPort{std::exchange(other._isSystemPort, false)}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::PortArgumentDescriptor::PortArgumentDescriptor

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
nImO::PortArgumentDescriptor::addFieldsToMap
    (SpMap  theMap)
{
    ODL_OBJENTER(); //####
    ODL_P1(theMap.get());
    inherited::addFieldsToMap(theMap);
    theMap->addValue(std::make_shared<String>(kDefaultParameterKey), std::make_shared<String>(getDefaultValue()));
    theMap->addValue(std::make_shared<String>(kIsSystemPortParameterKey), std::make_shared<Logical>(_isSystemPort));
    ODL_OBJEXIT(); //####
} // nImO::PortArgumentDescriptor::addFieldsToMap

nImO::UpBaseArgumentDescriptor
nImO::PortArgumentDescriptor::clone
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{std::make_unique<PortArgumentDescriptor>(*this)};

    ODL_OBJEXIT_P(result.get());
    return result;
} // nImO::PortArgumentDescriptor::clone

std::string
nImO::PortArgumentDescriptor::describe
    (void)
{
    ODL_OBJENTER(); //####
    std::string result{BaseArgumentDescriptor::describe()};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::PortArgumentDescriptor::describe

nImO::ArgumentTypeTag
nImO::PortArgumentDescriptor::getType
    (void)
    const
{
    return ArgumentTypeTag::PortTypeTag;
} // nImO::PortArgumentDescriptor::getType

nImO::PortArgumentDescriptor &
nImO::PortArgumentDescriptor::operator=
    (CRef(PortArgumentDescriptor)   other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        PortArgumentDescriptor  temp{other};

        swap(temp);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::PortArgumentDescriptor::operator=

nImO::PortArgumentDescriptor &
nImO::PortArgumentDescriptor::operator=
    (PortArgumentDescriptor &&   other)
    noexcept
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        inherited::operator=(std::move(other));
        _isSystemPort = std::exchange(other._isSystemPort, false);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::PortArgumentDescriptor::operator=

nImO::SpBaseArgumentDescriptor
nImO::PortArgumentDescriptor::parseArgString // cppcheck-suppress duplInheritedMember
    (CRef(std::string)  inString)
{
    ODL_ENTER(); //####
    ODL_S1s(inString); //####
    SpBaseArgumentDescriptor    result;
    StdStringVector             inVector;
    std::string                 name;
    ArgumentMode                argMode;

    if (partitionString(inString, ArgumentTypeTag::PortTypeTag, 4, name, argMode, inVector))
    {
        bool    okSoFar{true};
        bool    isSystemPort{false};
        int     defaultValue{0};
        auto    portClass{inVector[0]};
        auto    defaultString{inVector[1]};
        auto    description{inVector[2]};

        if ("s" == portClass)
        {
            isSystemPort = true;
        }
        else
        {
            if ("r" != portClass)
            {
                okSoFar = false;
                ODL_B1(okSoFar); //####
            }
        }
        if (okSoFar && (! defaultString.empty()))
        {
            int64_t intValue;

            if (ConvertToInt64(defaultString, intValue))
            {
                defaultValue = StaticCast(int, intValue);
            }
            else
            {
                okSoFar = false;
                ODL_B1(okSoFar); //####
            }
        }
        if (okSoFar)
        {
            result = std::make_shared<PortArgumentDescriptor>(name, description, argMode, defaultValue, isSystemPort);
        }
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::PortArgumentDescriptor::parseArgString

void
nImO::PortArgumentDescriptor::swap
    (Ref(PortArgumentDescriptor)    other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    inherited::swap(other);
    std::swap(_isSystemPort, other._isSystemPort);
    ODL_OBJEXIT(); //####
} // nImO::PortArgumentDescriptor::swap

std::string
nImO::PortArgumentDescriptor::toString
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{prefixFields(ArgumentTypeTag::PortTypeTag) + kParameterSeparator + (_isSystemPort ? "s"s : "r"s) +
                    suffixFields(getDefaultValue())};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::PortArgumentDescriptor::toString

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
