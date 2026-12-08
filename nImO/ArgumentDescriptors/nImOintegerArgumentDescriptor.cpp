//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/ArgumentDescriptors/nImOintegerArgumentDescriptor.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the minimal functionality required to represent an integer
//              command-line argument.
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

#include <ArgumentDescriptors/nImOintegerArgumentDescriptor.h>

#include <BasicTypes/nImOinteger.h>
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
 @brief The definition for the minimal functionality required to represent an integer command-line
 argument. */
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

nImO::IntegerArgumentDescriptor::IntegerArgumentDescriptor
    (CRef(std::string)  argName,
     CRef(std::string)  argDescription,
     const ArgumentMode argMode,
     const int          defaultValue,
     const bool         hasMinimumValue,
     const int          minimumValue,
     const bool         hasMaximumValue,
     const int          maximumValue) :
        inherited{argName, argDescription, argMode}, _defaultValue{defaultValue}, _hasMaximumValue{hasMaximumValue},
        _hasMinimumValue{hasMinimumValue}, _maximumValue{maximumValue}, _minimumValue{minimumValue}
{
    ODL_ENTER(); //####
    ODL_S2s(argName, argDescription); //####
    ODL_I1(argMode); //####
    ODL_I3(defaultValue, minimumValue, maximumValue); //####
    ODL_B2(hasMinimumValue, hasMaximumValue); //####
    ODL_EXIT_P(this); //####
} // nImO::IntegerArgumentDescriptor::IntegerArgumentDescriptor

nImO::IntegerArgumentDescriptor::IntegerArgumentDescriptor
    (CRef(IntegerArgumentDescriptor)    other) :
        inherited{other}, _currentValue{other._currentValue}, _defaultValue{other._defaultValue}, _hasMaximumValue{other._hasMaximumValue},
        _hasMinimumValue{other._hasMinimumValue}, _maximumValue{other._maximumValue}, _minimumValue{other._minimumValue}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::IntegerArgumentDescriptor::IntegerArgumentDescriptor

nImO::IntegerArgumentDescriptor::IntegerArgumentDescriptor
    (IntegerArgumentDescriptor &&   other)
    noexcept :
        inherited{std::move(other)}, _currentValue{std::exchange(other._currentValue, 0)}, _defaultValue{std::exchange(other._defaultValue, 0)},
        _hasMaximumValue{std::exchange(other._hasMaximumValue, false)}, _hasMinimumValue{std::exchange(other._hasMinimumValue, false)},
        _maximumValue{std::exchange(other._maximumValue, 0)}, _minimumValue{std::exchange(other._minimumValue, 0)}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::IntegerArgumentDescriptor::IntegerArgumentDescriptor

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
nImO::IntegerArgumentDescriptor::addFieldsToMap
    (SpMap  theMap)
{
    ODL_OBJENTER(); //####
    ODL_P1(theMap.get());
    inherited::addFieldsToMap(theMap);
    if (ArgumentTypeTag::IntegerTypeTag == getType())
    {
        theMap->addValue(std::make_shared<String>(kDefaultParameterKey), std::make_shared<Integer>(_defaultValue));
        theMap->addValue(std::make_shared<String>(kHasMaximumParameterKey), std::make_shared<Logical>(_hasMaximumValue));
        theMap->addValue(std::make_shared<String>(kHasMinimumParameterKey), std::make_shared<Logical>(_hasMinimumValue));
        theMap->addValue(std::make_shared<String>(kMaximumParameterKey), std::make_shared<Integer>(_maximumValue));
        theMap->addValue(std::make_shared<String>(kMinimumParameterKey), std::make_shared<Integer>(_minimumValue));
    }
    ODL_OBJEXIT(); //####
} // nImO::IntegerArgumentDescriptor::addFieldsToMap

nImO::UpBaseArgumentDescriptor
nImO::IntegerArgumentDescriptor::clone
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{std::make_unique<IntegerArgumentDescriptor>(*this)};

    ODL_OBJEXIT_P(result.get());
    return result;
} // nImO::IntegerArgumentDescriptor::clone

std::string
nImO::IntegerArgumentDescriptor::describe
    (void)
{
    ODL_OBJENTER(); //####
    std::string result{inherited::describe()};

    result += ", an integer with a default value of "s + getDefaultValue();
    if (_hasMinimumValue)
    {
        if (_hasMaximumValue)
        {
            result += " with a maximum of "s + std::to_string(_maximumValue) + " and a minimum of "s +
                        std::to_string(_minimumValue);
        }
        else
        {
            result += " and a minimum of "s + std::to_string(_minimumValue);
        }
    }
    else
    {
        if (_hasMaximumValue)
        {
            result += " and a maximum of "s + std::to_string(_maximumValue);
        }
    }
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::IntegerArgumentDescriptor::describe

std::string
nImO::IntegerArgumentDescriptor::getDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{std::to_string(_defaultValue)};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::IntegerArgumentDescriptor::getDefaultValue

std::string
nImO::IntegerArgumentDescriptor::getPrintableDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{getDefaultValue()};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::IntegerArgumentDescriptor::getPrintableDefaultValue

std::string
nImO::IntegerArgumentDescriptor::getProcessedValue
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{std::to_string(_currentValue)};

    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::IntegerArgumentDescriptor::getProcessedValue

nImO::ArgumentTypeTag
nImO::IntegerArgumentDescriptor::getType
    (void)
    const
{
    return ArgumentTypeTag::IntegerTypeTag;
} // nImO::IntegerArgumentDescriptor::getType

nImO::IntegerArgumentDescriptor &
nImO::IntegerArgumentDescriptor::operator=
    (CRef(IntegerArgumentDescriptor)    other)
{
    if (this != &other)
    {
        IntegerArgumentDescriptor   temp{other};

        swap(temp);
    }
    return *this;
} // nImO::IntegerArgumentDescriptor::operator=

nImO::IntegerArgumentDescriptor &
nImO::IntegerArgumentDescriptor::operator=
    (IntegerArgumentDescriptor &&   other)
    noexcept
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        inherited::operator=(std::move(other));
        _currentValue = std::exchange(other._currentValue, 0);
        _defaultValue = std::exchange(other._defaultValue, 0);
        _maximumValue = std::exchange(other._maximumValue, 0);
        _minimumValue = std::exchange(other._minimumValue, 0);
        _hasMaximumValue = std::exchange(other._hasMaximumValue, false);
        _hasMinimumValue = std::exchange(other._hasMinimumValue, false);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::IntegerArgumentDescriptor::operator=

nImO::SpBaseArgumentDescriptor
nImO::IntegerArgumentDescriptor::parseArgString // cppcheck-suppress duplInheritedMember
    (CRef(std::string)  inString)
{
    ODL_ENTER(); //####
    ODL_S1s(inString); //####
    SpBaseArgumentDescriptor    result;
    StdStringVector             inVector;
    std::string                 name;
    ArgumentMode                argMode;

    if (partitionString(inString, ArgumentTypeTag::IntegerTypeTag, 5, name, argMode, inVector))
    {
        bool    okSoFar{true};
        int     defaultValue{0};
        int     maxValue;
        int     minValue{0};
        auto    minValString{inVector[0]};
        auto    maxValString{inVector[1]};
        auto    defaultString{inVector[2]};
        auto    description{inVector[3]};

        if (defaultString.empty())
        {
            okSoFar = false;
            ODL_B1(okSoFar); //####
        }
        else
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
        if (okSoFar && (! minValString.empty()))
        {
            int64_t intValue;

            if (ConvertToInt64(minValString, intValue))
            {
                minValue = StaticCast(int, intValue);
            }
            else
            {
                okSoFar = false;
                ODL_B1(okSoFar); //####
            }
        }
        if (okSoFar && (! maxValString.empty()))
        {
            int64_t intValue;

            if (ConvertToInt64(maxValString, intValue))
            {
                maxValue = StaticCast(int, intValue);
            }
            else
            {
                okSoFar = false;
                ODL_B1(okSoFar); //####
            }
        }
        if (okSoFar)
        {
            bool    hasMaximumValue{! maxValString.empty()};
            bool    hasMinimumValue{! minValString.empty()};

            result = std::make_shared<IntegerArgumentDescriptor>(name, description, argMode, defaultValue, hasMinimumValue,
                                                                 hasMinimumValue ? minValue : 0, hasMaximumValue,
                                                                 hasMaximumValue ? maxValue : 0);
        }
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::IntegerArgumentDescriptor::parseArgString

void
nImO::IntegerArgumentDescriptor::setToDefaultValue
    (void)
{
    ODL_OBJENTER(); //####
    _currentValue = _defaultValue;
    ODL_I1(_currentValue); //####
    ODL_OBJEXIT(); //####
} // nImO::IntegerArgumentDescriptor::setToDefaultValue

void
nImO::IntegerArgumentDescriptor::swap
    (Ref(IntegerArgumentDescriptor) other)
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    inherited::swap(other);
    std::swap(_defaultValue, other._defaultValue);
    std::swap(_currentValue, other._currentValue);
    std::swap(_maximumValue, other._maximumValue);
    std::swap(_minimumValue, other._minimumValue);
    std::swap(_hasMaximumValue, other._hasMaximumValue);
    std::swap(_hasMinimumValue, other._hasMinimumValue);
    ODL_OBJEXIT(); //####
} // nImO::IntegerArgumentDescriptor::swap

std::string
nImO::IntegerArgumentDescriptor::toString
    (void)
{
    ODL_OBJENTER(); //####
    auto    result{prefixFields(ArgumentTypeTag::IntegerTypeTag) + kParameterSeparator};

    if (_hasMinimumValue)
    {
        result += std::to_string(_minimumValue);
    }
    result += kParameterSeparator;
    if (_hasMaximumValue)
    {
        result += std::to_string(_maximumValue);
    }
    result += suffixFields(getDefaultValue());
    ODL_OBJEXIT_s(result); //####
    return result;
} // nImO::IntegerArgumentDescriptor::toString

bool
nImO::IntegerArgumentDescriptor::validate
    (CRef(std::string)  value)
{
    ODL_OBJENTER(); //####
    ODL_S1s(value); //####
    int64_t intValue;

    if (ConvertToInt64(value, intValue))
    {
        setValidity(true);
        ODL_B1(isValid()); //####
        if (_hasMinimumValue && (intValue < _minimumValue))
        {
            setValidity(false);
            ODL_B1(isValid()); //####
        }
        if (_hasMaximumValue && (intValue > _maximumValue))
        {
            setValidity(false);
            ODL_B1(isValid()); //####
        }
    }
    else
    {
        setValidity(false);
        ODL_B1(isValid()); //####
    }
    if (isValid())
    {
        _currentValue = StaticCast(int, intValue);
        ODL_I1(_currentValue); //####
    }
    ODL_OBJEXIT_B(isValid()); //####
    return isValid();
} // nImO::IntegerArgumentDescriptor::validate

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
