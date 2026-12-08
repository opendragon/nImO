//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/ArgumentDescriptors/nImOchannelArgumentDescriptor.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the minimal functionality required to represent a
//              channel-type command-line argument.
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
//  Created:    2015-05-15
//
//--------------------------------------------------------------------------------------------------

#include <ArgumentDescriptors/nImOchannelArgumentDescriptor.h>

#include <BasicTypes/nImOstring.h>
#include <Containers/nImOmap.h>
#include <nImOargumentParameterKeys.h>
#include <nImOchannelName.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The definition for the minimal functionality required to represent a channel-type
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

nImO::ChannelArgumentDescriptor::ChannelArgumentDescriptor
    (CRef(std::string)  argName,
     CRef(std::string)  argDescription,
     const ArgumentMode argMode,
     CRef(std::string)  defaultValue) :
        inherited{argName, argDescription, argMode}, _defaultValue{defaultValue}
{
    ODL_ENTER(); //####
    ODL_S3s(argName, argDescription, defaultValue); //####
    ODL_I1(argMode); //####
    ODL_EXIT_P(this); //####
} // nImO::ChannelArgumentDescriptor::ChannelArgumentDescriptor

nImO::ChannelArgumentDescriptor::ChannelArgumentDescriptor
    (CRef(ChannelArgumentDescriptor)    other) :
        inherited{other}, _currentValue{other._currentValue}, _defaultValue{other._defaultValue}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::ChannelArgumentDescriptor::ChannelArgumentDescriptor

nImO::ChannelArgumentDescriptor::ChannelArgumentDescriptor
    (ChannelArgumentDescriptor &&   other)
    noexcept :
        inherited{std::move(other)}, _currentValue{std::move(other._currentValue)},
        _defaultValue{std::move(other._defaultValue)}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::ChannelArgumentDescriptor::ChannelArgumentDescriptor

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
nImO::ChannelArgumentDescriptor::addFieldsToMap
    (SpMap  theMap)
{
    ODL_OBJENTER(); //####
    ODL_P1(theMap.get());
    inherited::addFieldsToMap(theMap);
    theMap->addValue(std::make_shared<String>(kDefaultParameterKey), std::make_shared<String>(getDefaultValue()), true);
    ODL_OBJEXIT(); //####
} // nImO::ChannelArgumentDescriptor::addFieldsToMap

nImO::UpBaseArgumentDescriptor
nImO::ChannelArgumentDescriptor::clone
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{std::make_unique<ChannelArgumentDescriptor>(*this)};

    ODL_OBJEXIT_P(result.get());
    return result;
} // nImO::ChannelArgumentDescriptor::clone

std::string
nImO::ChannelArgumentDescriptor::describe
    (void)
{
    ODL_OBJENTER(); //####
    std::string result{inherited::describe()};

    result += ", a channel with a default value of "s + getDefaultValue();
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::ChannelArgumentDescriptor::describe

std::string
nImO::ChannelArgumentDescriptor::getDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{_defaultValue};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::ChannelArgumentDescriptor::getDefaultValue

std::string
nImO::ChannelArgumentDescriptor::getPrintableDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{_defaultValue};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::ChannelArgumentDescriptor::getPrintableDefaultValue

std::string
nImO::ChannelArgumentDescriptor::getProcessedValue
    (void)
{
    ODL_OBJENTER(); //####
    std::string result;

    if (_currentValue)
    {
        result = _currentValue->getName();
    }
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::ChannelArgumentDescriptor::getProcessedValue

nImO::ArgumentTypeTag
nImO::ChannelArgumentDescriptor::getType
    (void)
    const
{
    return ArgumentTypeTag::ChannelTypeTag;
} // nImO::ChannelArgumentDescriptor::getType

nImO::ChannelArgumentDescriptor &
nImO::ChannelArgumentDescriptor::operator=
    (CRef(ChannelArgumentDescriptor)    other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        ChannelArgumentDescriptor   temp{other};

        swap(temp);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::ChannelArgumentDescriptor::operator=

nImO::ChannelArgumentDescriptor &
nImO::ChannelArgumentDescriptor::operator=
    (ChannelArgumentDescriptor &&   other)
    noexcept
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        inherited::operator=(std::move(other));
        _currentValue = std::move(other._currentValue);
        _defaultValue = std::move(other._defaultValue);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::ChannelArgumentDescriptor::operator=

nImO::SpBaseArgumentDescriptor
nImO::ChannelArgumentDescriptor::parseArgString // cppcheck-suppress duplInheritedMember
    (CRef(std::string)  inString)
{
    ODL_ENTER(); //####
    ODL_S1s(inString); //####
    SpBaseArgumentDescriptor    result;
    StdStringVector             inVector;
    std::string                 name;
    ArgumentMode                argMode;

    if (partitionString(inString, ArgumentTypeTag::ChannelTypeTag, 3, name, argMode, inVector))
    {
        auto        defaultString{inVector[0]};
        auto        description{inVector[1]};
        std::string failReason;

        if (ChannelName::parse(defaultString, failReason))
        {
            result = std::make_shared<ChannelArgumentDescriptor>(name, description, argMode, defaultString);
        }
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::ChannelArgumentDescriptor::parseArgString

void
nImO::ChannelArgumentDescriptor::setToDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    if (_defaultValue.empty())
    {
        _currentValue.reset();
    }
    else
    {
        std::string failReason;

        _currentValue = ChannelName::parse(_defaultValue, failReason);
    }
    ODL_P1(_currentValue.get()); //####
    ODL_OBJEXIT(); //####
} // nImO::ChannelArgumentDescriptor::setToDefaultValue

void
nImO::ChannelArgumentDescriptor::swap
    (Ref(ChannelArgumentDescriptor) other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    inherited::swap(other);
    std::swap(_currentValue, other._currentValue);
    std::swap(_defaultValue, other._defaultValue);
    ODL_OBJEXIT(); //####
} // nImO::ChannelArgumentDescriptor::swap

std::string
nImO::ChannelArgumentDescriptor::toString
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{prefixFields(ArgumentTypeTag::ChannelTypeTag) + suffixFields(getDefaultValue())};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::ChannelArgumentDescriptor::toString

bool
nImO::ChannelArgumentDescriptor::validate
    (CRef(std::string)  value)
{
    ODL_OBJENTER(); //####
    ODL_S1s(value); //####
    std::string failReason;
    auto        trialValue{ChannelName::parse(value, failReason)};

    setValidity(nullptr != trialValue);
    ODL_B1(isValid()); //####
    if (isValid())
    {
        _currentValue = trialValue;
        ODL_S1s(_currentValue->getName()); //####
    }
    ODL_OBJEXIT_B(isValid()); //####
    return isValid();
} // nImO::ChannelArgumentDescriptor::validate

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
