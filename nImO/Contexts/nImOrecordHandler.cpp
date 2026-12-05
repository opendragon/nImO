//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/Contexts/nImOrecordHandler.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for objects that process mDNS records.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2022 by OpenDragon.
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
//  Created:    2026-12-05
//
//--------------------------------------------------------------------------------------------------

#include <Contexts/nImOrecordHandler.h>

#include <Contexts/nImOsearchContext.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for objects that process mDNS records. */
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

nImO::RecordHandler::RecordHandler
    (Ref(nImO::SearchContext)   owner) :
        _owner(owner), _processing(false)
{
    ODL_ENTER(); //####
    ODL_P1(&owner); //####
    ODL_EXIT_P(this); //####
} // nImO::RecordHandler::RecordHandler

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

std::string
nImO::RecordHandler::firstPartOfPath
    (CRef(std::string)  inString)
{
    ODL_ENTER(); //####
    ODL_P1(&inString); //####
    std::string             outString;
    std::string::size_type  period{inString.find('.')};

    if (std::string::npos == period)
    {
        outString = inString;
    }
    else
    {
        outString = inString.substr(0, period - 1);
    }
    ODL_EXIT_s(outString); //####
    return outString;
} // nImO::RecordHandler::firstPartOfPath

void
nImO::RecordHandler::markDone
    (void)
{
    ODL_OBJENTER(); //####
    if (_processing)
    {
        _owner._havePort = _owner._haveAddress = _processing = false;
        ODL_B3(_owner._havePort, _owner._haveAddress, _processing); //####
    }
    ODL_OBJEXIT(); //####
} // nImO::RecordHandler::markDone

void
nImO::RecordHandler::processAData
    (CRef(mDNS::string_t)   entryData,
     CRef(mDNS::string_t)   aData)
    const
{
    NIMO_UNUSED_VAR_(entryData);
    NIMO_UNUSED_VAR_(aData);
    ODL_OBJENTER(); //####
    if (_processing)
    {
        // Note that the A records are ignored.
        _owner.report("A Data"s);
    }
    ODL_OBJEXIT(); //####
} // nImO::RecordHandler::processAData

void
nImO::RecordHandler::processAaaaData
    (CRef(mDNS::string_t)   entryData,
     CRef(mDNS::string_t)   aaaaData)
    const
{
    NIMO_UNUSED_VAR_(entryData);
    NIMO_UNUSED_VAR_(aaaaData);
    ODL_OBJENTER(); //####
    if (_processing)
    {
        // Note that the AAAA records are ignored.
        _owner.report("AAAA Data"s);
    }
    ODL_OBJEXIT(); //####
} // nImO::RecordHandler::processAaaaData

void
nImO::RecordHandler::processPtrData
    (CRef(mDNS::string_t)       entryData,
     const mDNS::entry_type_t   entry,
     CRef(mDNS::string_t)       ptrData)
{
    ODL_OBJENTER(); //####
    if (mDNS::kEntryTypeAnswer == entry)
    {
        auto    _entryData{mdns_string_to_std_string(entryData)};

        if (_owner.getRegistryServiceName() == _entryData)
        {
            _owner.report("PTR Data"s);
            _owner._registryTag = firstPartOfPath(mdns_string_to_std_string(ptrData));
            _owner._havePort = _owner._haveAddress = false;
            _processing = true;
            ODL_B3(_owner._havePort, _owner._haveAddress, _processing); //####
        }
        else
        {
            _processing = false;
            ODL_B1(_processing); //####
        }
    }
    else
    {
        _processing = false;
        ODL_B1(_processing); //####
    }
    ODL_OBJEXIT(); //####
} // nImO::RecordHandler::processPtrData

void
nImO::RecordHandler::processSrvData
    (const int  port)
{
    ODL_OBJENTER(); //####
    if (_processing)
    {
        _owner.report("SRV Data"s);
        _owner._registryPort = port;
        _owner._havePort = true;
        ODL_B1(_owner._havePort); //####
    }
    ODL_OBJEXIT(); //####
} // nImO::RecordHandler::processSrvData

void
nImO::RecordHandler::processTxtData
    (CRef(mDNS::string_t)   keyData,
     CRef(mDNS::string_t)   valueData)
{
    ODL_OBJENTER(); //####
    if (_processing)
    {
        auto    keyString{mdns_string_to_std_string(keyData)};

        if (kRegistryAddressKey == keyString)
        {
            _owner.report("TXT Data"s);
            _owner._registryPreferredAddress = mdns_string_to_std_string(valueData);
            _owner._haveAddress = true;
            ODL_B1(_owner._haveAddress); //####
        }
    }
    ODL_OBJEXIT(); //####
} // nImO::RecordHandler::processTxtData

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
