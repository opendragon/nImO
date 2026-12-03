//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/BasicTypes/nImOstring.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for nImO string values.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2016 by OpenDragon.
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
//  Created:    2016-03-21
//
//--------------------------------------------------------------------------------------------------

#include <BasicTypes/nImOstring.h>

#include <Containers/nImOarray.h>
#include <Containers/nImOmessage.h>
#include <Containers/nImOstringBuffer.h>
#include <nImOcompareStrings.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for %nImO string values. */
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

nImO::String::String
    (void) :
        inherited{}
{
    ODL_ENTER(); //####
    ODL_EXIT_P(this); //####
} // nImO::String::String

nImO::String::String
    (CRef(std::string)  initialValue) :
        inherited{}, _value{initialValue}
{
    ODL_ENTER(); //####
    ODL_S1s(initialValue); //####
    ODL_EXIT_P(this); //####
} // nImO::String::String

nImO::String::String
    (CPtr(char) initialValue) :
        inherited{}, _value{initialValue}
{
    ODL_ENTER(); //####
    ODL_S1(initialValue); //####
    ODL_EXIT_P(this); //####
} // nImO::String::String

nImO::String::String
    (const char initialValue) :
        inherited{}, _value{1, initialValue}
{
    ODL_ENTER(); //####
    ODL_C1(initialValue); //####
    ODL_EXIT_P(this); //####
} // nImO::String::String

nImO::String::String
    (CRef(String)   other) :
        inherited{}, _value{other._value}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::String::String

nImO::String::String
    (String &&  other)
    noexcept :
        inherited{std::move(other)}, _value{std::move(other._value)}
{
    ODL_ENTER(); //####
    ODL_P1(&other); //####
    ODL_EXIT_P(this); //####
} // nImO::String::String

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

CPtr(nImO::String)
nImO::String::asString
    (void)
    const
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_P(this); //####
    return this;
} // nImO::String::asString

nImO::BasicType
nImO::String::basicType
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{BasicType::String};

    ODL_OBJEXIT_I(StaticCast(int, result)); //####
    return result;
} // nImO::String::basicType

bool
nImO::String::deeplyEqualTo
    (CRef(Value)    other,
     const bool     ignoreCase)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    ODL_B1(ignoreCase); //####
    bool    result{&other == this};

    if (! result)
    {
        if (auto otherPtr{other.asString()}; nullptr != otherPtr)
        {
            if (ignoreCase)
            {
                CompareStrings  comparator;

                result = ((! comparator(this, otherPtr)) && (! comparator(otherPtr, this)));
            }
            else
            {
                result = (_value == otherPtr->_value);
            }
        }
    }
    ODL_OBJEXIT_B(result); //####
    return result;
} // nImO::String::deeplyEqualTo

std::ostream &
nImO::String::describe
    (Ref(std::ostream)  output)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&output); //####
    output << "string";
    ODL_OBJEXIT_P(&output); //####
    return output;
} // nImO::String::describe

nImO::Enumerable
nImO::String::enumerationType
    (void)
    const
{
    ODL_OBJENTER(); //####
    auto    result{Enumerable::String};

    ODL_OBJEXIT_I(StaticCast(int, result)); //####
    return result;
} // nImO::String::enumerationType

nImO::ComparisonStatus
nImO::String::equalTo
    (CRef(Value)    other)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    ComparisonStatus    result;

    if (&other != this)
    {
        if (auto otherPtr{other.asString()}; nullptr == otherPtr)
        {
            if (nullptr == other.asContainer())
            {
                result.clear();
            }
            else
            {
                result = other.equalTo(*this);
            }
        }
        else
        {
            result = (_value == otherPtr->_value);
        }
    }
    ODL_EXIT_B(result.value()); //####
    return result;
} // nImO::String::equalTo

nImO::SpValue
nImO::String::extractValue
    (CRef(Message)  theMessage,
     const int      leadByte,
     Ref(size_t)    position,
     SpValue        parentValue)
{
    ODL_ENTER(); //####
    ODL_P3(&theMessage, &position, parentValue.get()); //####
    ODL_X1(leadByte); //####
    SpValue result;
    bool    atEnd;
    bool    isShort{DataKind::StringOrBlobShortLengthValue == (DataKind::StringOrBlobLengthMask & leadByte)};
    size_t  numBytes{0};

    ++position; // We will always accept the lead byte
    ODL_I1(position); //####
    if (isShort)
    {
        ODL_LOG("(isShort)"); //####
        numBytes = toUType(DataKind::StringOrBlobShortLengthMask & leadByte);
        ODL_I1(numBytes); //####
    }
    else
    {
        auto            size{StaticCast(size_t, toUType(DataKind::IntegerLongValueCountMask & leadByte) + 1)};
        NumberAsBytes   holder;
        bool            okSoFar{true};

        for (size_t ii{0}; okSoFar && (size > ii); ++ii)
        {
            auto    aByte{theMessage.getByte(position, atEnd)};

            if (atEnd)
            {
                ODL_LOG("(atEnd)"); //####
                okSoFar = false;
                ODL_B1(okSoFar); //####
            }
            else
            {
                holder[ii] = StaticCast(uint8_t, aByte);
                ++position;
                ODL_I1(position); //####
            }
        }
        if (okSoFar)
        {
            numBytes = B2I(holder, size);
            ODL_I1(numBytes); //####
        }
    }
    if (0 < numBytes)
    {
        auto    holder{std::make_unique<char[]>(numBytes + 1)};
        bool    okSoFar{nullptr != holder};

        for (size_t ii{0}; okSoFar && (numBytes > ii); ++ii)
        {
            auto    aByte{theMessage.getByte(position, atEnd)};

            if (atEnd)
            {
                ODL_LOG("(atEnd)"); //####
                result.reset();
                okSoFar = false;
                ODL_B1(okSoFar); //####
            }
            else
            {
                holder[ii] = StaticCast(char, aByte);
                ++position;
                ODL_I1(position); //####
            }
        }
        if (okSoFar)
        {
ODL_LOG("got here"); //####
            holder[numBytes] = kEndOfString;
ODL_LOG("got here"); //####
            result = std::make_shared<String>(holder.get());
            ODL_P1(result.get()); //####
        }
    }
    else
    {
        result = std::make_shared<String>();
    }
    if (result && (! result->asFlaw()))
    {
        ODL_LOG("(result && (! result->asFlaw()))"); //####
        addValueToParent(parentValue, result);
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::String::extractValue

nImO::Value::Extractor
nImO::String::getExtractionInfo
    (Ref(DataKind)  aByte,
     Ref(DataKind)  aMask)
{
    ODL_ENTER(); //####
    ODL_P2(&aByte, &aMask); //####
    aByte = (DataKind::StringOrBlob | DataKind::StringOrBlobStringValue);
    aMask = (DataKind::Mask | DataKind::StringOrBlobTypeMask);
    ODL_EXIT(); //####
    return extractValue;
} // nImO::String::getExtractionInfo

CPtr(char)
nImO::String::getInitialCharacters
    (void)
{
    ODL_ENTER(); //####
    static CPtr(char)   initialChars{"\"'"};

    ODL_EXIT_S(initialChars); //####
    return initialChars;
} // nImO::String::getInitialCharacters

nImO::DataKind
nImO::String::getTypeTag
    (void)
    const
{
    ODL_OBJENTER(); //####
    DataKind    result{DataKind::OtherMessageExpectedStringOrBlobValue};

    ODL_OBJEXIT_I(StaticCast(int, result)); //####
    return result;
} // nImO::String::getTypeTag

nImO::ComparisonStatus
nImO::String::greaterThan
    (CRef(Value)    other)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    ComparisonStatus    result;

    if (&other == this)
    {
        result = false;
    }
    else
    {
        if (auto otherPtr{other.asString()}; nullptr == otherPtr)
        {
            if (nullptr == other.asContainer())
            {
                result.clear();
            }
            else
            {
                result = other.lessThan(*this);
            }
        }
        else
        {
            result = (_value > otherPtr->_value);
        }
    }
    ODL_EXIT_B(result.value()); //####
    return result;
} // nImO::String::greaterThan

nImO::ComparisonStatus
nImO::String::greaterThanOrEqual
    (CRef(Value)    other)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    ComparisonStatus    result;

    if (&other != this)
    {
        if (auto otherPtr{other.asString()}; nullptr == otherPtr)
        {
            if (nullptr == other.asContainer())
            {
                result.clear();
            }
            else
            {
                result = other.lessThanOrEqual(*this);
            }
        }
        else
        {
            result = (_value >= otherPtr->_value);
        }
    }
    ODL_EXIT_B(result.value()); //####
    return result;
} // nImO::String::greaterThanOrEqual

nImO::ComparisonStatus
nImO::String::lessThan
    (CRef(Value)    other)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    ComparisonStatus    result;

    if (&other == this)
    {
        result = false;
    }
    else
    {
        if (auto otherPtr{other.asString()}; nullptr == otherPtr)
        {
            if (nullptr == other.asContainer())
            {
                result.clear();
            }
            else
            {
                result = other.greaterThan(*this);
            }
        }
        else
        {
            result = (_value < otherPtr->_value);
        }
    }
    ODL_EXIT_B(result.value()); //####
    return result;
} // nImO::String::lessThan

nImO::ComparisonStatus
nImO::String::lessThanOrEqual
    (CRef(Value)    other)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    ComparisonStatus    result;

    if (&other != this)
    {
        if (auto otherPtr{other.asString()}; nullptr == otherPtr)
        {
            if (nullptr == other.asContainer())
            {
                result.clear();
            }
            else
            {
                result = other.greaterThanOrEqual(*this);
            }
        }
        else
        {
            result = (_value <= otherPtr->_value);
        }
    }
    ODL_EXIT_B(result.value()); //####
    return result;
} // nImO::String::lessThanOrEqual

nImO::String &
nImO::String::operator=
    (String &&  other)
    noexcept
{
    ODL_OBJENTER(); //####
    ODL_P1(&other); //####
    if (this != &other)
    {
        inherited::operator=(std::move(other));
        _value = std::move(other._value);
    }
    ODL_OBJEXIT_P(this); //####
    return *this;
} // nImO::String::operator=

std::ostream &
nImO::String::operator<<
    (Ref(std::ostream)  out)
    const
{
    ODL_OBJENTER(); //####
    ODL_P1(&out); //####
    out << "\"" << _value << "\"";
    ODL_OBJEXIT_P(&out); //####
    return out;
} // nImO::String::operator<<

void
nImO::String::printToStringBuffer
    (Ref(StringBuffer)  outBuffer,
     const bool         squished)
    const
{
    NIMO_UNUSED_VAR_(squished);
    ODL_OBJENTER(); //####
    ODL_P1(&outBuffer); //####
    ODL_B1(squished); //####
    outBuffer.addString(_value, true);
    ODL_OBJEXIT(); //####
} // nImO::String::printToStringBuffer

void
nImO::String::printToStringBufferAsJSON
    (Ref(StringBuffer)  outBuffer,
     const bool         asKey,
     const bool         squished)
    const
{
    NIMO_UNUSED_VAR_(asKey);
    NIMO_UNUSED_VAR_(squished);
    ODL_OBJENTER(); //####
    ODL_P1(&outBuffer); //####
    ODL_B2(asKey, squished); //####
    outBuffer.addString(_value, true);
    ODL_OBJEXIT(); //####
} // nImO::String::printToStringBufferAsJSON

nImO::SpValue
nImO::String::readFromStringBuffer // cppcheck-suppress duplInheritedMember
    (CRef(StringBuffer) inBuffer,
     Ref(size_t)        position)
{
    ODL_ENTER(); //####
    ODL_P2(&inBuffer, &position); //####
    SpValue result;
    size_t  localIndex{position};
    bool    atEnd{false};
    auto    aChar{inBuffer.getChar(localIndex++, atEnd)};

    if ((! atEnd) && ((kSingleQuote == aChar) || (kDoubleQuote == aChar)))
    {
        enum class ScanState
        {
            Normal,
            SawEscape,
            SawEscapeOctal1,
            SawEscapeOctal2,
            SawEscapeSmallC,
            SawEscapeBigC,
            SawEscapeBigCminus,
            SawEscapeBigM,
            SawEscapeBigMminus,
            SawEscapeBigMminusEscape,
            SawEscapeBigMminusEscapeBigC,
            SawEscapeBigMminusEscapeBigCminus
        }; // ScanState

        bool                valid{false};
        auto                delimiter{StaticCast(char, aChar)};
        int                 octalSum;
        ScanState           state{ScanState::Normal};
        StringBuffer        holding;
        static CPtr(char)   standardEscapes{"abtnvfrs"};
        static CPtr(char)   standardEscapesActual{"\a\b\t\n\v\f\r "};

        for (bool done{false}; ! done; )
        {
            aChar = inBuffer.getChar(localIndex++, atEnd);
            if (atEnd)
            {
                ODL_LOG("(atEnd)"); //####
                done = true; // saw end of buffer before delimiter
            }
            else
            {
                switch (state)
                {
                    case ScanState::Normal :
                        if (delimiter == aChar)
                        {
                            valid = isLegalTerminator(inBuffer.getChar(localIndex, atEnd));
                            if (atEnd)
                            {
                                valid = true;
                            }
                            done = true; // possibly ready to use
                        }
                        else
                        {
                            if (kEscapeChar == aChar)
                            {
                                state = ScanState::SawEscape;
                            }
                            else
                            {
                                holding.appendChar(aChar);
                            }
                        }
                        break;

                    case ScanState::SawEscape :
                        if (delimiter == aChar)
                        {
                            holding.appendChar(aChar);
                            state = ScanState::Normal;
                        }
                        else
                        {
                            auto    whichEscape{strchr(standardEscapes, aChar)}; // cppcheck-suppress constVariablePointer

                            if (nullptr == whichEscape)
                            {
                                switch (aChar)
                                {
                                    case '0' :
                                    case '1' :
                                    case '2' :
                                    case '3' :
                                    case '4' :
                                    case '5' :
                                    case '6' :
                                    case '7' :
                                        octalSum = aChar - '0';
                                        state = ScanState::SawEscapeOctal1;
                                        break;

                                    case 'c' :
                                        state = ScanState::SawEscapeSmallC;
                                        break;

                                    case 'C' :
                                        state = ScanState::SawEscapeBigC;
                                        break;

                                    case 'M' :
                                        state = ScanState::SawEscapeBigM;
                                        break;

                                    default :
                                        ODL_LOG("default"); //####
                                        done = true; // unrecognized escape sequence
                                        break;

                                }
                            }
                            else
                            {
                                CPtr(char)  replacement{standardEscapesActual + (whichEscape - standardEscapes)};

                                holding.appendChar(*replacement);
                                state = ScanState::Normal;
                            }
                        }
                        break;

                    case ScanState::SawEscapeOctal1 :
                        switch (aChar)
                        {
                            case '0' :
                            case '1' :
                            case '2' :
                            case '3' :
                            case '4' :
                            case '5' :
                            case '6' :
                            case '7' :
                                octalSum *= 8;
                                octalSum += aChar - '0';
                                state = ScanState::SawEscapeOctal2;
                                break;

                            default :
                                ODL_LOG("default"); //####
                                done = true; // unrecognized escape sequence
                                break;

                        }
                        break;

                    case ScanState::SawEscapeOctal2 :
                        switch (aChar)
                        {
                            case '0' :
                            case '1' :
                            case '2' :
                            case '3' :
                            case '4' :
                            case '5' :
                            case '6' :
                            case '7' :
                                octalSum *= 8;
                                octalSum += aChar - '0';
                                holding.appendChar(StaticCast(char, octalSum));
                                state = ScanState::Normal;
                                break;

                            default :
                                ODL_LOG("default"); //####
                                done = true; // unrecognized escape sequence
                                break;

                        }
                        break;

                    case ScanState::SawEscapeSmallC :
                        aChar = toupper(aChar);
                        if (('@' <= aChar) && ('_' >= aChar))
                        {
                            holding.appendChar(aChar - '@');
                            state = ScanState::Normal;
                        }
                        else
                        {
                            ODL_LOG("! (('@' <= aChar) && ('_' >= aChar))"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    case ScanState::SawEscapeBigC :
                        if ('-' == aChar)
                        {
                            state = ScanState::SawEscapeBigCminus;
                        }
                        else
                        {
                            ODL_LOG("! ('-' == aChar)"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    case ScanState::SawEscapeBigCminus :
                        aChar = toupper(aChar);
                        if (('@' <= aChar) && ('_' >= aChar))
                        {
                            holding.appendChar(aChar - '@');
                            state = ScanState::Normal;
                        }
                        else
                        {
                            ODL_LOG("! (('@' <= aChar) && ('_' >= aChar))"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    case ScanState::SawEscapeBigM :
                        if ('-' == aChar)
                        {
                            state = ScanState::SawEscapeBigMminus;
                        }
                        else
                        {
                            ODL_LOG("! ('-' == aChar)"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    case ScanState::SawEscapeBigMminus :
                        if (kEscapeChar == aChar)
                        {
                            state = ScanState::SawEscapeBigMminusEscape;
                        }
                        else
                        {
                            holding.appendChar(aChar | 0x080);
                            state = ScanState::Normal;
                        }
                        break;

                    case ScanState::SawEscapeBigMminusEscape :
                        if ('C' == aChar)
                        {
                            state = ScanState::SawEscapeBigMminusEscapeBigC;
                        }
                        else
                        {
                            ODL_LOG("! ('C' == aChar)"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    case ScanState::SawEscapeBigMminusEscapeBigC :
                        if ('-' == aChar)
                        {
                            state = ScanState::SawEscapeBigMminusEscapeBigCminus;
                        }
                        else
                        {
                            ODL_LOG("! ('-' == aChar)"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    case ScanState::SawEscapeBigMminusEscapeBigCminus :
                        aChar = toupper(aChar);
                        if (('@' <= aChar) && ('_' >= aChar))
                        {
                            holding.appendChar((aChar - '@') | 0x080);
                            state = ScanState::Normal;
                        }
                        else
                        {
                            ODL_LOG("! (('@' <= aChar) && ('_' >= aChar))"); //####
                            done = true; // unrecognized escape sequence
                        }
                        break;

                    default :
                        ODL_LOG("default"); //####
                        done = true; // unrecognized sequence
                        break;

                }
            }
        }
        if (valid)
        {
            result = std::make_shared<String>(holding.getString());
            position = localIndex;
        }
        else
        {
            ODL_LOG("! (valid)"); //####
        }
    }
    else
    {
        ODL_LOG("! ((! atEnd) && ((kSingleQuote == aChar) || (kDoubleQuote == aChar)))"); //####
    }
    ODL_EXIT_P(result.get()); //####
    return result;
} // nImO::String::readFromStringBuffer

void
nImO::String::writeToMessage
    (Ref(Message)   outMessage)
    const
{
    ODL_ENTER(); //####
    ODL_P1(&outMessage); //####
    size_t theLength{_value.length()};

    if (0 < theLength)
    {
        ODL_LOG("(0 < theLength)"); //####
        if (kDataKindStringOrBlobShortLengthMaxValue < theLength)
        {
            ODL_LOG("(kDataKindStringOrBlobShortLengthMaxValue < theLength)"); //####
            NumberAsBytes   numBuff;
            size_t          numBytes{I2B(theLength, numBuff)};

            if (0 < numBytes)
            {
                ODL_LOG("(0 < numBytes)"); //####
                DataKind    stuff{DataKind::StringOrBlob | DataKind::StringOrBlobStringValue |
                                    DataKind::StringOrBlobLongLengthValue |
                                    (DataKind::StringOrBlobLongLengthMask &
                                     StaticCast(DataKind, numBytes - 1))};

                outMessage.appendBytes(&stuff, sizeof(stuff));
                outMessage.appendBytes(numBuff + sizeof(numBuff) - numBytes, numBytes);
            }
        }
        else
        {
            ODL_LOG("! (kDataKindStringOrBlobShortLengthMaxValue < theLength)"); //####
            DataKind    stuff{DataKind::StringOrBlob | DataKind::StringOrBlobStringValue |
                                DataKind::StringOrBlobShortLengthValue |
                                (DataKind::StringOrBlobShortLengthMask &
                                 StaticCast(DataKind, theLength))};

            outMessage.appendBytes(&stuff, sizeof(stuff));
        }
        for (size_t ii{0}; theLength > ii; ++ii)
        {
            auto    stuff{StaticCast(uint8_t, _value.at(ii))};

            outMessage.appendBytes(&stuff, sizeof(stuff));
        }
    }
    else
    {
        ODL_LOG("! (0 < theLength)"); //####
        DataKind    stuff{DataKind::StringOrBlob | DataKind::StringOrBlobStringValue |
                            DataKind::StringOrBlobShortLengthValue |
                            (DataKind::StringOrBlobShortLengthMask & 0)};

        outMessage.appendBytes(&stuff, sizeof(stuff));
    }
    ODL_EXIT(); //####
} // nImO::String::writeToMessage

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
