//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/ArgumentDescriptors/nImOstringsArgumentDescriptor.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the minimal functionality required to represent a
//              string-type command-line argument that can have one of a set of values.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2020 by OpenDragon.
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
//  Created:    2020-03-07
//
//--------------------------------------------------------------------------------------------------

#include <ArgumentDescriptors/nImOstringsArgumentDescriptor.h>

#include <BasicTypes/nImOstring.h>
#include <Containers/nImOmap.h>
#include <Containers/nImOset.h>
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
 command-line argument that can have one of a set of values. */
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

nImO::StringsArgumentDescriptor::StringsArgumentDescriptor
    (CRef(std::string)  argName,
     CRef(std::string)  argDescription,
     const ArgumentMode argMode,
     CRef(std::string)  defaultValue,
     CRef(StdStringSet) allowedValues) :
        inherited{argName, argDescription, argMode}, _caseInsensitive{ArgumentMode::CaseInsensitive == (argMode & ArgumentMode::CaseInsensitive)},
        _defaultValue{defaultValue}
{
    ODL_ENTER(); //####
    ODL_S3s(argName, argDescription, defaultValue); //####
    ODL_I1(argMode); //####
    if (_caseInsensitive)
    {
        for (CRef(auto) walker : allowedValues)
        {
            _allowedValues.insert(ConvertToLowerCase(walker));
        }
    }
    else
    {
        _allowedValues = allowedValues;
    }
    ODL_EXIT_P(this); //####
} // nImO::StringsArgumentDescriptor::StringsArgumentDescriptor

nImO::StringsArgumentDescriptor::StringsArgumentDescriptor
    (CRef(StringsArgumentDescriptor)    other) :
        inherited{other}, _allowedValues{other._allowedValues}, _caseInsensitive{other._caseInsensitive}, _currentValue{other._currentValue},
        _defaultValue{other._defaultValue}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::StringsArgumentDescriptor::StringsArgumentDescriptor

nImO::StringsArgumentDescriptor::StringsArgumentDescriptor
    (StringsArgumentDescriptor &&   other)
    noexcept :
        inherited{std::move(other)}, _allowedValues{std::move(other._allowedValues)}, _caseInsensitive{std::exchange(other._caseInsensitive, false)},
        _currentValue{std::move(other._currentValue)}, _defaultValue{std::move(other._defaultValue)}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::StringsArgumentDescriptor::StringsArgumentDescriptor

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
nImO::StringsArgumentDescriptor::addFieldsToMap
    (SpMap  theMap)
{
    ODL_OBJENTER(); //####
    ODL_P1(theMap.get());
    inherited::addFieldsToMap(theMap);
    theMap->addValue(std::make_shared<String>(kDefaultParameterKey), std::make_shared<String>(getDefaultValue()));
    auto    allowed{std::make_shared<Set>()};

    for (auto walker{_allowedValues.begin()}; walker != _allowedValues.end(); ++walker)
    {
        allowed->addValue(std::make_shared<String>(*walker));
    }
    theMap->addValue(std::make_shared<String>(kAllowedValuesParameterKey), allowed);
    ODL_OBJEXIT(); //####
} // nImO::StringsArgumentDescriptor::addFieldsToMap

nImO::UpBaseArgumentDescriptor
nImO::StringsArgumentDescriptor::clone
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{std::make_unique<StringsArgumentDescriptor>(*this)};

    ODL_OBJEXIT_P(result.get());
    return result;
} // nImO::StringsArgumentDescriptor::clone

std::string
nImO::StringsArgumentDescriptor::describe
    (void)
{
    ODL_OBJENTER(); //####
    std::string result{inherited::describe()};
    int         count{0};
    const int   maxCount{4};

    result += ", a string with a default value of "s + getDefaultValue() + " that is found in the set {"s;
    for (CRef(auto) walker : _allowedValues)
    {
        result += " "s;
        if (maxCount < ++count)
        {
            result += "..."s;
            break;

        }
        result += walker;
    }
    result += " } of strings"s;
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringsArgumentDescriptor::describe

std::string
nImO::StringsArgumentDescriptor::getDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{_defaultValue};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringsArgumentDescriptor::getDefaultValue

std::string
nImO::StringsArgumentDescriptor::getPrintableDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{"\""s + getDefaultValue() + "\""s};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringsArgumentDescriptor::getPrintableDefaultValue

std::string
nImO::StringsArgumentDescriptor::getProcessedValue
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_s(_currentValue); //####
    return _currentValue;
} // nImO::StringsArgumentDescriptor::getProcessedValue

nImO::ArgumentTypeTag
nImO::StringsArgumentDescriptor::getType
    (void)
    const
{
    return ArgumentTypeTag::StringsTypeTag;
} // nImO::StringsArgumentDescriptor::getType

nImO::StringsArgumentDescriptor &
nImO::StringsArgumentDescriptor::operator=
    (CRef(StringsArgumentDescriptor)    other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        StringsArgumentDescriptor   temp{other};

        swap(temp);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::StringsArgumentDescriptor::operator=

nImO::StringsArgumentDescriptor &
nImO::StringsArgumentDescriptor::operator=
    (StringsArgumentDescriptor &&   other)
    noexcept
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        inherited::operator=(std::move(other));
        _caseInsensitive = std::exchange(other._caseInsensitive, false);
        _currentValue = std::move(other._currentValue);
        _defaultValue = std::move(other._defaultValue);
        _allowedValues = std::move(other._allowedValues);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::StringsArgumentDescriptor::operator=

nImO::SpBaseArgumentDescriptor
nImO::StringsArgumentDescriptor::parseArgString // cppcheck-suppress duplInheritedMember
    (CRef(std::string)  inString)
{
    ODL_ENTER(); //####
    ODL_S1s(inString); //####
    SpBaseArgumentDescriptor    result;
    StdStringVector             inVector;
    std::string                 name;
    ArgumentMode                argMode;

    if (partitionString(inString, ArgumentTypeTag::StringsTypeTag, 3, name, argMode, inVector, 4))
    {
        auto            defaultString{inVector[0]};
        auto            stringList{inVector[1]};
        auto            description{inVector[2]};
        StdStringSet    allowedValues;

        // We need to split the input into keys.
        for ( ; 0 < stringList.length(); )
        {
            size_t  indx{stringList.find(kParameterSeparator)};

            if (stringList.npos == indx)
            {
                // Make sure to strip off any trailing newlines!
                for (size_t ii{stringList.length()}; 0 < ii; --ii)
                {
                    if (kEndOfLine == stringList[ii - 1])
                    {
                        stringList = stringList.substr(0, ii - 1);
                    }
                    else
                    {
                        break;

                    }
                }
                allowedValues.insert(stringList);
                stringList = ""s;
            }
            else
            {
                allowedValues.insert(stringList.substr(0, indx));
                stringList = stringList.substr(indx + 1);
            }
        }
        result = std::make_shared<StringsArgumentDescriptor>(name, description, argMode, defaultString, allowedValues);
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::StringsArgumentDescriptor::parseArgString

void
nImO::StringsArgumentDescriptor::setToDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    _currentValue = _defaultValue;
    ODL_S1s(_currentValue); //####
    ODL_OBJEXIT(); //####
} // nImO::StringsArgumentDescriptor::setToDefaultValue

void
nImO::StringsArgumentDescriptor::swap
    (Ref(StringsArgumentDescriptor) other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    inherited::swap(other);
    std::swap(_caseInsensitive, other._caseInsensitive);
    std::swap(_currentValue, other._currentValue);
    std::swap(_defaultValue, other._defaultValue);
    std::swap(_allowedValues, other._allowedValues);
    ODL_OBJEXIT(); //####
} // nImO::StringsArgumentDescriptor::swap

std::string
nImO::StringsArgumentDescriptor::toString
    (void)
{
    ODL_OBJENTER(); //####
    auto        result{prefixFields(ArgumentTypeTag::StringsTypeTag) + kParameterSeparator};
    std::string scratch;

    for (CRef(auto) walker : _allowedValues)
    {
        scratch += walker;
    }
    char    delim{identifyDelimiter(scratch)};

    result += delim;
    for (auto walker{_allowedValues.begin()}; walker != _allowedValues.end(); ++walker)
    {
        if (walker != _allowedValues.begin())
        {
            result += kParameterSeparator;
        }
        result += *walker;
    }
    result += delim + suffixFields(_defaultValue);
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::StringsArgumentDescriptor::toString

bool
nImO::StringsArgumentDescriptor::validate
    (CRef(std::string)  value)
{
    ODL_OBJENTER(); //####
    ODL_S1s(value); //####
    if (_caseInsensitive)
    {
        setValidity(_allowedValues.find(ConvertToLowerCase(value)) != _allowedValues.end());
    }
    else
    {
        setValidity(_allowedValues.find(value) != _allowedValues.end());
    }
    ODL_B1(isValid()); //####
    if (isValid())
    {
        _currentValue = value;
        ODL_S1s(_currentValue); //####
    }
    ODL_OBJEXIT_B(isValid()); //####
    return isValid();
} // nImO::StringsArgumentDescriptor::validate

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
