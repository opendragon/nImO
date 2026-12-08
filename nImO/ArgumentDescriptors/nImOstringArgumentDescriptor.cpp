//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/ArgumentDescriptors/nImOstringArgumentDescriptor.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the minimal functionality required to represent a
//              string-type command-line argument.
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

#include <ArgumentDescriptors/nImOstringArgumentDescriptor.h>

#include <BasicTypes/nImOstring.h>
#include <Containers/nImOmap.h>
#include <nImOargumentParameterKeys.h>

#include <string>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The definition for the minimal functionality required to represent a string-type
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

nImO::StringArgumentDescriptor::StringArgumentDescriptor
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
} // nImO::StringArgumentDescriptor::StringArgumentDescriptor

nImO::StringArgumentDescriptor::StringArgumentDescriptor
    (CRef(StringArgumentDescriptor) other) :
        inherited{other}, _currentValue{other._currentValue}, _defaultValue{other._defaultValue}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::StringArgumentDescriptor::StringArgumentDescriptor

nImO::StringArgumentDescriptor::StringArgumentDescriptor
    (StringArgumentDescriptor &&    other)
    noexcept :
        inherited{std::move(other)}, _currentValue{std::move(other._currentValue)},
        _defaultValue{std::move(other._defaultValue)}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::StringArgumentDescriptor::StringArgumentDescriptor

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
nImO::StringArgumentDescriptor::addFieldsToMap
    (SpMap  theMap)
{
    ODL_OBJENTER(); //####
    ODL_P1(theMap.get());
    inherited::addFieldsToMap(theMap);
    if (ArgumentTypeTag::StringTypeTag == getType())
    {
        theMap->addValue(std::make_shared<String>(kDefaultParameterKey), std::make_shared<String>(getDefaultValue()));
    }
    ODL_OBJEXIT(); //####
} // nImO::StringArgumentDescriptor::addFieldsToMap

nImO::UpBaseArgumentDescriptor
nImO::StringArgumentDescriptor::clone
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{std::make_unique<StringArgumentDescriptor>(*this)};

    ODL_OBJEXIT_P(result.get());
    return result;
} // nImO::StringArgumentDescriptor::clone

std::string
nImO::StringArgumentDescriptor::describe
    (void)
{
    ODL_OBJENTER(); //####
    std::string result{inherited::describe()};

    result += ", a string with a default value of "s + getDefaultValue();
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringArgumentDescriptor::describe

std::string
nImO::StringArgumentDescriptor::getDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{_defaultValue};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringArgumentDescriptor::getDefaultValue

std::string
nImO::StringArgumentDescriptor::getPrintableDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{"\""s + getDefaultValue() + "\""s};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringArgumentDescriptor::getPrintableDefaultValue

std::string
nImO::StringArgumentDescriptor::getProcessedValue
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_s(_currentValue); //####
    return _currentValue;
} // nImO::StringArgumentDescriptor::getProcessedValue

nImO::ArgumentTypeTag
nImO::StringArgumentDescriptor::getType
    (void)
    const
{
    return ArgumentTypeTag::StringTypeTag;
} // nImO::StringArgumentDescriptor::getType

nImO::StringArgumentDescriptor &
nImO::StringArgumentDescriptor::operator=
    (CRef(StringArgumentDescriptor) other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        StringArgumentDescriptor    temp{other};

        swap(temp);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::StringArgumentDescriptor::operator=

nImO::StringArgumentDescriptor &
nImO::StringArgumentDescriptor::operator=
    (StringArgumentDescriptor &&   other)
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
} // nImO::StringArgumentDescriptor::operator=

nImO::SpBaseArgumentDescriptor
nImO::StringArgumentDescriptor::parseArgString
    (CRef(std::string)  inString)
{
    ODL_ENTER(); //####
    ODL_S1s(inString); //####
    SpBaseArgumentDescriptor    result;
    StdStringVector             inVector;
    std::string                 name;
    ArgumentMode                argMode;

    if (partitionString(inString, ArgumentTypeTag::StringTypeTag, 3, name, argMode, inVector))
    {
        auto    defaultString{inVector[0]};
        auto    description{inVector[1]};

        result = std::make_shared<StringArgumentDescriptor>(name, description, argMode, defaultString);
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::StringArgumentDescriptor::parseArgString

void
nImO::StringArgumentDescriptor::setCurrentValue
    (CRef(std::string)    newValue)
{
    ODL_OBJENTER(); //####
    ODL_S1s(newValue); //####
    _currentValue = newValue;
    ODL_OBJEXIT(); //####
} // nImO::StringArgumentDescriptor::setCurrentValue

void
nImO::StringArgumentDescriptor::setDefaultValue
    (CRef(std::string)  newValue)
{
    ODL_OBJENTER(); //####
    ODL_S1s(newValue); //####
    _defaultValue = newValue;
    ODL_OBJEXIT(); //####
} // nImO::StringArgumentDescriptor::setDefaultValue

void
nImO::StringArgumentDescriptor::setToDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    _currentValue = _defaultValue;
    ODL_S1s(_currentValue); //####
    ODL_OBJEXIT(); //####
} // nImO::StringArgumentDescriptor::setToDefaultValue

void
nImO::StringArgumentDescriptor::swap
    (Ref(StringArgumentDescriptor)  other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    inherited::swap(other);
    std::swap(_currentValue, other._currentValue);
    std::swap(_defaultValue, other._defaultValue);
    ODL_OBJEXIT(); //####
} // nImO::StringArgumentDescriptor::swap

std::string
nImO::StringArgumentDescriptor::toString
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{prefixFields(ArgumentTypeTag::StringTypeTag)};

    result += suffixFields(_defaultValue);
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringArgumentDescriptor::toString

bool
nImO::StringArgumentDescriptor::validate
    (CRef(std::string)  value)
{
    ODL_OBJENTER(); //####
    ODL_S1s(value); //####
    setValidity(true);
    ODL_B1(isValid()); //####
    if (isValid())
    {
        _currentValue = value;
        ODL_S1s(_currentValue); //####
    }
    ODL_OBJEXIT_B(isValid()); //####
    return isValid();
} // nImO::StringArgumentDescriptor::validate

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
