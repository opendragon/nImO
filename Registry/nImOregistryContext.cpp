//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/nImOregistryContext.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the nImO 'registry' execution context.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2023 by OpenDragon.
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
//  Created:    2023-04-01
//
//--------------------------------------------------------------------------------------------------

#include "nImOregistryContext.h"

#include <BasicTypes/nImOinteger.h>
#include <BasicTypes/nImOstring.h>
#include <nImOannounceServiceData.h>
#include <nImOmainSupport.h>
#include <nImOregistryCommands.h>
#include <nImOsendToMulticast.h>
#include <nImOstandardOptions.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wdeprecated-declarations"
#endif // defined(__APPLE__)
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for the 'utility' %nImO execution context. */
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Namespace references
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Private structures, constants and variables
#endif // defined(__APPLE__)

/*! @brief The Registry active message period value to be used if none is specified in the configuration file. */
constexpr int   kDefaultRegistryActivePeriod{10};

/*! @brief The key for the number of seconds between the 'Registry Active' messages. */
static const std::string    kRegistryActiveKey{"registry active period"};

/*! @brief Set to @c true to cause the announcer thread to terminate. */
static std::atomic_bool lAnnouncerThreadStop;

/*! @brief The buffer used to send replies for mDNS requests. */
static char lSendBuffer[1024];

#if defined(__APPLE__)
# pragma mark Global constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Local functions
#endif // defined(__APPLE__)

/*! @brief Handle received mDNS service requests. */
static bool
announcementServiceCallback
    (const int              sock,
     CRef(struct sockaddr)  from,
     const size_t           addrLen,
     mDNS::entry_type_t     entry,
     const uint16_t         queryId,
     const uint16_t         rType,
     const uint16_t         rClass,
     const uint32_t         ttl,
     CPtr(void)             data,
     const size_t           size,
     const size_t           nameOffset,
     const size_t           nameLength,
     const size_t           recordOffset,
     const size_t           recordLength,
     Ptr(void)              userData)
{
    ODL_ENTER(); //####
    ODL_I4(sock, addrLen, entry, queryId); //####
    ODL_I4(rType, rClass, ttl, size); //####
    ODL_I4(nameOffset, nameLength, recordOffset, recordLength); //####
    ODL_P2(data, userData); //####
    bool    result;

    NIMO_UNUSED_VAR_(ttl);
    NIMO_UNUSED_VAR_(nameLength);
    NIMO_UNUSED_VAR_(recordOffset);
    NIMO_UNUSED_VAR_(recordLength);
    if ((mDNS::kEntryTypeQuestion == entry) && (! lAnnouncerThreadStop))
    {
        const char  kDnsSd[]{"_services._dns-sd._udp.local."};
        auto        servicePtr{ReinterpretCast(CPtr(nImO::AnnounceServiceData), userData)};

        if (nullptr == servicePtr)
        {
            result = false;
        }
        else
        {
            CRef(nImO::AnnounceServiceData) serviceData{*servicePtr};
            size_t                          offset{nameOffset};
            mDNS::string_t                  name{mDNSP::string_extract(data, size, offset, nImO::SearchContext::gNameBuffer,
                                                                       sizeof(nImO::SearchContext::gNameBuffer))};

            if (((sizeof(kDnsSd) - 1) == name._length) && (0 == strncmp(name._str, kDnsSd, sizeof(kDnsSd) - 1)))
            {
                if ((mDNS::kRecordTypePTR == rType) || (mDNS::kRecordTypeANY == rType))
                {
                    // The PTR query was for the DNS-SD domain, send answer with a PTR record for the
                    // service name we advertise, typically on the "<_service-name>._tcp.local." format

                    // Answer PTR record reverse mapping "<_service-name>._tcp.local." to
                    // "<hostname>.<_service-name>._tcp.local."
                    mDNS::record_t  answer;
                    // Send the answer, unicast or multicast depending on flag in query
                    auto            unicast{0 != (rClass & MDNS_UNICAST_RESPONSE)};

                    answer._name.copy(name);
                    answer._type = mDNS::kRecordTypePTR;
                    answer._data._ptr._name.copy(serviceData._serviceName);
                    if (unicast)
                    {
                        mDNS::query_answer_unicast(sock, &from, addrLen, lSendBuffer, sizeof(lSendBuffer), queryId,
                                                   StaticCast(mDNS::record_type_t, rType), name._str, name._length,
                                                   answer, nullptr, 0, nullptr, 0);
                    }
                    else
                    {
                        mDNS::query_answer_multicast(sock, lSendBuffer, sizeof(lSendBuffer), answer, nullptr, 0,
                                                     nullptr, 0);
                    }
                }
            }
            else
            {
                if ((name._length == serviceData._serviceName._length) &&
                    (0 == strncmp(name._str, serviceData._serviceName._str, name._length)))
                {
                    if ((mDNS::kRecordTypePTR == rType) || (mDNS::kRecordTypeANY == rType))
                    {
                        // The PTR query was for our service (usually "<_service-name._tcp.local"), answer a PTR
                        // record reverse mapping the queried service name to our service instance name
                        // (typically on the "<hostname>.<_service-name>._tcp.local." format), and add
                        // additional records containing the SRV record mapping the service instance name to our
                        // qualified hostname (typically "<hostname>.local.") and port, as well as any IPv4/IPv6
                        // address for the hostname as A/AAAA records, and two test TXT records

                        // Answer PTR record reverse mapping "<_service-name>._tcp.local." to
                        // "<hostname>.<_service-name>._tcp.local."
                        mDNS::record_t  answer;
                        mDNS::record_t  additional[nImO::kNumTxtRecords + 3];
                        size_t          additionalCount{0};

                        // SRV record mapping "<hostname>.<_service-name>._tcp.local." to
                        // "<hostname>.local." with port. Set weight & priority to 0.
                        answer.copy(serviceData._recordPTR);
                        memset(&additional, 0, sizeof(additional));
                        additional[additionalCount++].copy(serviceData._recordSRV);
                        // A/AAAA records mapping "<hostname>.local." to IPv4/IPv6 addresses
                        if (AF_INET == serviceData._addressIpv4.sin_family)
                        {
                            additional[additionalCount++].copy(serviceData._recordA);
                        }
                        if (AF_INET6 == serviceData._addressIpv6.sin6_family)
                        {
                            additional[additionalCount++].copy(serviceData._recordAAAA);
                        }
                        // Add TXT records for our service instance name, will be coalesced into
                        // one record with both key-value pair strings by the library
                        for (size_t ii{0}; ii < nImO::kNumTxtRecords; ++ii, ++additionalCount)
                        {
                            additional[additionalCount].copy(serviceData._recordTXT[ii]);
                        }
                        // Send the answer, unicast or multicast depending on flag in query
                        auto    unicast{0 != (rClass & MDNS_UNICAST_RESPONSE)};

                        // Send the answer, unicast or multicast depending on flag in query
                        if (unicast)
                        {
                            mDNS::query_answer_unicast(sock, &from, addrLen, lSendBuffer, sizeof(lSendBuffer), queryId,
                                                       StaticCast(mDNS::record_type_t, rType), name._str, name._length,
                                                       answer, nullptr, 0, additional, additionalCount);
                        }
                        else
                        {
                            mDNS::query_answer_multicast(sock, lSendBuffer, sizeof(lSendBuffer), answer, nullptr, 0,
                                                         additional, additionalCount);
                        }
                    }
                }
                else
                {
                    if ((name._length == serviceData._serviceInstance._length) &&
                        (0 == strncmp(name._str, serviceData._serviceInstance._str, name._length)))
                    {
                        if ((mDNS::kRecordTypeSRV == rType) || (mDNS::kRecordTypeANY == rType))
                        {
                            // The SRV query was for our service instance (usually
                            // "<hostname>.<_service-name._tcp.local"), answer a SRV record mapping the service
                            // instance name to our qualified hostname (typically "<hostname>.local.") and port, as
                            // well as any IPv4/IPv6 address for the hostname as A/AAAA records, and two test TXT
                            // records

                            // Answer PTR record reverse mapping "<_service-name>._tcp.local." to
                            // "<hostname>.<_service-name>._tcp.local."
                            mDNS::record_t  answer;
                            mDNS::record_t  additional[nImO::kNumTxtRecords + 3];
                            size_t          additionalCount{0};

                            // A/AAAA records mapping "<hostname>.local." to IPv4/IPv6 addresses
                            answer.copy(serviceData._recordSRV);
                            memset(&additional, 0, sizeof(additional));
                            if (AF_INET == serviceData._addressIpv4.sin_family)
                            {
                                additional[additionalCount++].copy(serviceData._recordA);
                            }
                            if (AF_INET6 == serviceData._addressIpv6.sin6_family)
                            {
                                additional[additionalCount++].copy(serviceData._recordAAAA);
                            }
                            // Add TXT records for our service instance name, will be coalesced into
                            // one record with both key-value pair strings by the library
                            for (size_t ii{0}; ii < nImO::kNumTxtRecords; ++ii, ++additionalCount)
                            {
                                additional[additionalCount].copy(serviceData._recordTXT[ii]);
                            }
                            // Send the answer, unicast or multicast depending on flag in query
                            auto    unicast{0 != (rClass & MDNS_UNICAST_RESPONSE)};

                            if (unicast)
                            {
                                mDNS::query_answer_unicast(sock, &from, addrLen, lSendBuffer, sizeof(lSendBuffer), queryId,
                                                           StaticCast(mDNS::record_type_t, rType), name._str, name._length,
                                                           answer, nullptr, 0, additional, additionalCount);
                            }
                            else
                            {
                                mDNS::query_answer_multicast(sock, lSendBuffer, sizeof(lSendBuffer), answer, nullptr, 0,
                                                             additional, additionalCount);
                            }
                        }
                    }
                    else
                    {
                        if ((name._length == serviceData._hostNameQualified._length) &&
                            (0 == strncmp(name._str, serviceData._hostNameQualified._str, name._length)))
                        {
                            if (((mDNS::kRecordTypeA == rType) || (mDNS::kRecordTypeANY == rType)) &&
                                (AF_INET == serviceData._addressIpv4.sin_family))
                            {
                                // The A query was for our qualified hostname (typically "<hostname>.local.") and we
                                // have an IPv4 address, answer with an A record mapping the hostname to an IPv4
                                // address, as well as any IPv6 address for the hostname, and two test TXT records

                                // Answer A records mapping "<hostname>.local." to IPv4 address
                                mDNS::record_t  answer;
                                mDNS::record_t  additional[nImO::kNumTxtRecords + 3];
                                size_t          additionalCount{0};

                                // AAAA record mapping "<hostname>.local." to IPv6 addresses
                                answer.copy(serviceData._recordA);
                                memset(&additional, 0, sizeof(additional));
                                if (AF_INET6 == serviceData._addressIpv6.sin6_family)
                                {
                                    additional[additionalCount++].copy(serviceData._recordAAAA);
                                }
                                // Add TXT records for our service instance name, will be coalesced into
                                // one record with both key-value pair strings by the library
                                for (size_t ii{0}; ii < nImO::kNumTxtRecords; ++ii, ++additionalCount)
                                {
                                    additional[additionalCount].copy(serviceData._recordTXT[ii]);
                                }
                                // Send the answer, unicast or multicast depending on flag in query
                                auto    unicast{0 != (rClass & MDNS_UNICAST_RESPONSE)};

                                if (unicast)
                                {
                                    mDNS::query_answer_unicast(sock, &from, addrLen, lSendBuffer, sizeof(lSendBuffer), queryId,
                                                               StaticCast(mDNS::record_type_t, rType), name._str, name._length,
                                                               answer, nullptr, 0, additional, additionalCount);
                                }
                                else
                                {
                                    mDNS::query_answer_multicast(sock, lSendBuffer, sizeof(lSendBuffer), answer, nullptr, 0,
                                                                 additional, additionalCount);
                                }
                            }
                            else
                            {
                                if (((mDNS::kRecordTypeAAAA == rType) || (mDNS::kRecordTypeANY == rType)) &&
                                    (AF_INET6 == serviceData._addressIpv6.sin6_family))
                                {
                                    // The AAAA query was for our qualified hostname (typically "<hostname>.local.") and we
                                    // have an IPv6 address, answer with an AAAA record mappiing the hostname to an IPv6
                                    // address, as well as any IPv4 address for the hostname, and two test TXT records

                                    // Answer AAAA records mapping "<hostname>.local." to IPv6 address
                                    mDNS::record_t  answer;
                                    mDNS::record_t  additional[nImO::kNumTxtRecords + 3];
                                    size_t          additionalCount{0};

                                    // A record mapping "<hostname>.local." to IPv4 addresses
                                    answer.copy(serviceData._recordAAAA);
                                    memset(&additional, 0, sizeof(additional));
                                    if (AF_INET == serviceData._addressIpv4.sin_family)
                                    {
                                        additional[additionalCount++].copy(serviceData._recordA);
                                    }
                                    // Add TXT records for our service instance name, will be coalesced into
                                    // one record with both key-value pair strings by the library
                                    for (size_t ii{0}; ii < nImO::kNumTxtRecords; ++ii, ++additionalCount)
                                    {
                                        additional[additionalCount].copy(serviceData._recordTXT[ii]);
                                    }
                                    // Send the answer, unicast or multicast depending on flag in query
                                    bool    unicast{0 != (rClass & MDNS_UNICAST_RESPONSE)};

                                    if (unicast)
                                    {
                                        mDNS::query_answer_unicast(sock, &from, addrLen, lSendBuffer, sizeof(lSendBuffer), queryId,
                                                                   StaticCast(mDNS::record_type_t, rType), name._str, name._length,
                                                                   answer, nullptr, 0, additional, additionalCount);
                                    }
                                    else
                                    {
                                        mDNS::query_answer_multicast(sock, lSendBuffer, sizeof(lSendBuffer), answer, nullptr, 0,
                                                                     additional, additionalCount);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            result = true;
        }
    }
    else
    {
        result = false;
    }
    ODL_EXIT_B(result); //####
    return result;
} // announcementServiceCallback

#if defined(__APPLE__)
# pragma mark Class methods
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Constructors and Destructors
#endif // defined(__APPLE__)

nImO::RegistryContext::RegistryContext
    (const int          argc,
     Handle(char)       argv,
     CRef(std::string)  tagForLogging,
     const bool         logging,
     const bool         startAnnouncer) :
        inherited{argc, argv, tagForLogging, logging, true}, _startAnnouncer{startAnnouncer}
{
    ODL_ENTER(); //####
    ODL_S1s(tagForLogging); //####
    ODL_B2(logging, startAnnouncer); //####
    try
    {
        auto    retValue{GetConfiguredValue(kRegistryActiveKey)};

        if (retValue)
        {
            SpValue actualValue{*retValue};

            if (auto asInteger{actualValue->asInteger()}; nullptr == asInteger)
            {
                std::cerr << "Invalid registry active period (" << kRegistryActiveKey << ") in configuration file; using default.\n";
                _registryActiveMessagePeriod = kDefaultRegistryActivePeriod;
            }
            else
            {
                auto    tempValue{StaticCast(int, asInteger->getIntegerValue())};

                if (0 <= tempValue)
                {
                    _registryActiveMessagePeriod = tempValue;
                }
                else
                {
                    std::cerr << "Invalid registry active period (" << kRegistryActiveKey << ") in configuration file; using default.\n";
                    _registryActiveMessagePeriod = kDefaultRegistryActivePeriod;
                }
            }
        }
        else
        {
            _registryActiveMessagePeriod = kDefaultRegistryActivePeriod;
        }
    }
    catch (CRef(std::exception) except)
    {
        ODL_S1(except.what()); //####
        std::cerr << "Exception: " << except.what() << '\n';
        throw;

    }
    catch (...)
    {
        ODL_LOG("Exception caught"); //####
        throw;
        
    }
    ODL_EXIT_P(this); //####
} // nImO::RegistryContext::RegistryContext

nImO::RegistryContext::~RegistryContext
    (void)
{
    ODL_OBJENTER(); //####
    removeAnnouncement();
    ODL_OBJEXIT(); //####
} // nImO::RegistryContext::~RegistryContext

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
nImO::RegistryContext::executeAnnouncer
    (Ref(RegistryContext)   owner)
{
    ODL_ENTER(); //####
    ODL_P1(&owner); //####
    struct timeval timeout;

    timeout.tv_sec = 2;
    timeout.tv_usec = 0;
    owner.report("Announcer thread starting."s);
    for ( ; ; )
    {
        if (lAnnouncerThreadStop)
        {
            break;

        }
        int     nfds{0};
        fd_set  readfs;

        FD_ZERO(&readfs);
        for (int isock{0}; isock < owner._numSockets; ++isock)
        {
            if (lAnnouncerThreadStop)
            {
                break;

            }
            if (owner._sockets[isock] >= nfds)
            {
                nfds = owner._sockets[isock] + 1;
            }
#if (! MAC_OR_LINUX_OR_BSD_)
# pragma option push -w-csu
#endif /* not MAC_OR_LINUX_OR_BSD_ */
            FD_SET(owner._sockets[isock], &readfs);
#if (! MAC_OR_LINUX_OR_BSD_)
# pragma option pop
#endif /* not MAC_OR_LINUX_OR_BSD_ */
        }
        if (! lAnnouncerThreadStop)
        {
            auto    res{select(nfds, &readfs, nullptr, nullptr, &timeout)};

            if (res >= 0)
            {
                for (int isock{0}; (0 < res) && (isock < owner._numSockets); ++isock)
                {
                    if (lAnnouncerThreadStop)
                    {
                        break;

                    }
                    if (FD_ISSET(owner._sockets[isock], &readfs))
                    {
                        mDNS::socket_listen(owner._sockets[isock], owner._buffer, kBufferCapacity,
                                            announcementServiceCallback, owner._announceData.get());
                    }
#if (! MAC_OR_LINUX_OR_BSD_)
# pragma option push -w-csu
#endif /* not MAC_OR_LINUX_OR_BSD_ */
                    FD_SET(owner._sockets[isock], &readfs);
#if (! MAC_OR_LINUX_OR_BSD_)
# pragma option pop
#endif /* not MAC_OR_LINUX_OR_BSD_ */
                }
            }
            else
            {
                break;

            }
        }
    }
    owner.report("Announcer thread terminating."s);
    ODL_EXIT(); //####
} // nImO::RegistryContext::executeAnnouncer

bool
nImO::RegistryContext::makePortAnnouncement
    (const IPv4Port     port,
     CRef(std::string)  serviceName,
     CRef(std::string)  hostName,
     CRef(std::string)  dataKey)
{
    ODL_OBJENTER(); //####
    ODL_I1(port); //####
    ODL_S3s(serviceName, hostName, dataKey); //####
    bool    okSoFar;

    _announceData.reset();
    if (_startAnnouncer)
    {
        char        addressBuffer[64];
        std::string hostAddress;

        lAnnouncerThreadStop = false;
        ODL_B1(lAnnouncerThreadStop); //####
        _announceData = std::make_unique<AnnounceServiceData>(gServiceAddressIpv4, gServiceAddressIpv6);
        ODL_P1(_announceData.get()); //####
        _announcerThread = new boost::thread([this]
                                            (void)
                                            {
                                                ODL_LOG("announcer thread started"); //####
                                                executeAnnouncer(*this);
                                                ODL_LOG("announcer thread ended"); //####
                                            });
        ODL_P1(_announcerThread); //####
        addCustomThread(_announcerThread);
        if (nImO::NetworkingContext::gHasIpv4)
        {
            mDNS::string_t  addressString{Ipv4AddressToMdnsString(addressBuffer, sizeof(addressBuffer),
                                                                  nImO::NetworkingContext::gServiceAddressIpv4,
                                                                  sizeof(nImO::NetworkingContext::gServiceAddressIpv4))};

            hostAddress = addressString._str;
            release_mdns_string(addressString);
        }
        else
        {
            if (nImO::NetworkingContext::gHasIpv6)
            {
                mDNS::string_t  addressString{Ipv6AddressToMdnsString(addressBuffer, sizeof(addressBuffer),
                                                                      nImO::NetworkingContext::gServiceAddressIpv6,
                                                                      sizeof(nImO::NetworkingContext::gServiceAddressIpv6))};

                hostAddress = addressString._str;
                release_mdns_string(addressString);
            }
            else
            {
                hostAddress = kSelfAddressIpAddress;
            }
        }
        okSoFar = _announceData->setServiceData(port, serviceName, hostName, dataKey, hostAddress);
        ODL_B1(okSoFar); //####
        if (okSoFar)
        {
            // Send an announcement on startup of service
            mDNS::record_t    additional[kNumTxtRecords + 3];
            size_t            additionalCount{0};

            memset(additional, 0, sizeof(additional));
            additional[additionalCount++].copy(_announceData->_recordSRV);
            if (AF_INET == _announceData->_addressIpv4.sin_family)
            {
                additional[additionalCount++].copy(_announceData->_recordA);
            }
            if (AF_INET6 == _announceData->_addressIpv6.sin6_family)
            {
                additional[additionalCount++].copy(_announceData->_recordAAAA);
            }
            for (size_t ii{0}; ii < kNumTxtRecords; ++ii, ++additionalCount)
            {
                additional[additionalCount].copy(_announceData->_recordTXT[ii]);
            }
            for (int isock{0}; isock < _numSockets; ++isock)
            {
                mDNS::announce_multicast(_sockets[isock], _buffer, kBufferCapacity, _announceData->_recordPTR, nullptr,
                                         0, additional, additionalCount);
            }
            report("mDNS announcements sent."s);
        }
    }
    else
    {
        okSoFar = false;
        ODL_B1(okSoFar); //####
    }
    ODL_OBJEXIT_B(okSoFar); //####
    return okSoFar;
} // nImO::RegistryContext::makePortAnnouncement

void
nImO::RegistryContext::processMulticastMessages
    (void)
{
    ODL_OBJENTER(); //####
    if (RegistryMode::kMulticast == (RegistryMode::kMulticast & _registrySearchMode))
    {
        if (_receiveQueue.hasMessage() && gKeepRunning)
        {
            auto    nextData{_receiveQueue.getNextMessage()};

            if (nImO::gKeepRunning && nextData)
            {
                auto    contents{nextData->_receivedMessage};

                if (contents)
                {
                    if (auto asString{contents->asString()}; nullptr != asString)
                    {
                        auto            received{asString->getValue()};
                        StdStringVector pieces;

                        boost::algorithm::split(pieces, received, boost::is_any_of(kStatusSeparator));
                        if ((1 == pieces.size()) && (kRegistryRequest == pieces[0]))
                        {
                            char        addressBuffer[64];
                            std::string hostAddress;

                            if (gHasIpv4)
                            {
                                mDNS::string_t  addressString{Ipv4AddressToMdnsString(addressBuffer, sizeof(addressBuffer),
                                                                                      gServiceAddressIpv4,
                                                                                      sizeof(gServiceAddressIpv4))};

                                hostAddress = addressString._str;
                                release_mdns_string(addressString);
                            }
                            else
                            {
                                if (gHasIpv6)
                                {
                                    mDNS::string_t  addressString{Ipv6AddressToMdnsString(addressBuffer, sizeof(addressBuffer),
                                                                                          gServiceAddressIpv6,
                                                                                          sizeof(gServiceAddressIpv6))};

                                    hostAddress = addressString._str;
                                    release_mdns_string(addressString);
                                }
                                else
                                {
                                    hostAddress = kSelfAddressIpAddress;
                                }
                            }
                            _registrySendPort->sendValue(std::make_shared<String>(kRegistryResponse + kStatusSeparator + hostAddress +
                                                                                  kStatusSeparator + std::to_string(getCommandPort())));
                        }
                    }
                }
            }
        }
    }
    ODL_OBJEXIT(); //####
} // nImO::RegistryContext::processMulticastMessages

void
nImO::RegistryContext::removeAnnouncement
    (void)
{
    ODL_OBJENTER(); //####
    if (_startAnnouncer)
    {
        if (nullptr != _announceData)
        {
            // Send a goodbye on end of service
            mDNS::record_t    additional[kNumTxtRecords + 3];
            size_t            additionalCount{0};

            memset(additional, 0, sizeof(additional));
            additional[additionalCount++].copy(_announceData->_recordSRV);
            if (AF_INET == _announceData->_addressIpv4.sin_family)
            {
                additional[additionalCount++].copy(_announceData->_recordA);
            }
            if (AF_INET6 == _announceData->_addressIpv6.sin6_family)
            {
                additional[additionalCount++].copy(_announceData->_recordAAAA);
            }
            for (size_t ii{0}; ii < kNumTxtRecords; ++ii, ++additionalCount)
            {
                additional[additionalCount].copy(_announceData->_recordTXT[ii]);
            }
            report("mDNS 'goodbyes' sent."s);
            for (int isock{0}; isock < _numSockets; ++isock)
            {
                mDNS::goodbye_multicast(_sockets[isock], _buffer, kBufferCapacity, _announceData->_recordPTR, 0, 0,
                                        additional, additionalCount);
            }
        }
        if (nullptr != _announcerThread)
        {
            lAnnouncerThreadStop = true;
            ODL_B1(lAnnouncerThreadStop); //####
            _announcerThread->join();
            _announcerThread = nullptr;
        }
    }
    ODL_OBJEXIT(); //####
} // nImO::RegistryContext::removeAnnouncement

void
nImO::RegistryContext::restartQueue
    (void)
{
    ODL_OBJENTER(); //####
    _receiveQueue.restart();
    ODL_OBJEXIT(); //####
} // nImO::RegistryContext::restartQueue

void
nImO::RegistryContext::sendPeriodicActiveMessages
    (TimerSet & timers)
{
    ODL_OBJENTER(); //####
    if (gKeepRunning && (0 < _registryActiveMessagePeriod))
    {
        sendStatusReport(kRegistryActiveStatus);
        auto    aTimer{std::make_shared<BAS_t>(*getService())};

        timers.insert(aTimer);
        aTimer->expires_after(std::chrono::seconds(_registryActiveMessagePeriod));
        aTimer->async_wait([this, &timers, aTimer]
                            (CRef(BSErr)    error)
                            {
                                NIMO_UNUSED_VAR_(error);
                                sendPeriodicActiveMessages(timers);
                            });
    }
    ODL_OBJEXIT(); //####
} // nImO::RegistryContext::sendPeriodicActiveMessages

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
