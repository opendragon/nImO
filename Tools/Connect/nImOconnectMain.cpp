//--------------------------------------------------------------------------------------------------
//
//  File:       nImOconnectMain.cpp
//
//  Project:    nImO
//
//  Contains:   A utility application to connect two nImO channels together.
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
//  Created:    2016-02-19
//
//--------------------------------------------------------------------------------------------------

#include <ArgumentDescriptors/nImOchannelArgumentDescriptor.h>
#include <ArgumentDescriptors/nImOstringsArgumentDescriptor.h>
#include <BasicTypes/nImOaddress.h>
#include <BasicTypes/nImOinteger.h>
#include <BasicTypes/nImOstring.h>
#include <Contexts/nImOutilityContext.h>
#include <nImOchannelName.h>
#include <nImOinputOutputCommands.h>
#include <nImOmainSupport.h>
#include <nImOregistryProxy.h>
#include <nImOrequestResponse.h>
#include <nImOstandardOptions.h>
#include <ResponseHandlers/nImOsetUpReceiverResponseHandler.h>
#include <ResponseHandlers/nImOsetUpSenderResponseHandler.h>
#include <ResponseHandlers/nImOstartReceiverResponseHandler.h>
#include <ResponseHandlers/nImOstartSenderResponseHandler.h>

#include <string>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief A utility application to connect two #nImO channels together. */

/*! @dir Connect
 @brief The set of files that implement the Connect application. */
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

/*! @brief Writes out a description of the 'mode' argument.
 @param[in,out] outStream The stream to write to. */
static void
helpForConnect
    (Ref(std::ostream)  outStream)
{
    nImO::StdStringSet  modes{nImO::ChannelName::transportNames()};

    outStream << "Available modes:\n";
    for (CRef(auto) walker : modes)
    {
        outStream << "  " << walker << "\n";
    }
} // helpForConnect

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)

/*! @brief The entry point for connecting two #nImO channels together.

 @param[in] argc The number of arguments in 'argv'.
 @param[in] argv The arguments to be used with the application.
 @return @c 0. */
int
main
    (const int      argc,
     Handle(char)   argv)
{
    std::string             progName{*argv};
    auto                    firstArg{std::make_shared<nImO::ChannelArgumentDescriptor>("from"s, "'Sending' channel"s,
                                                                                       nImO::ArgumentMode::Required, "/out"s)};
    auto                    secondArg{std::make_shared<nImO::ChannelArgumentDescriptor>("to"s, "'Receiving' channel"s,
                                                                                        nImO::ArgumentMode::Required, "/in"s)};
    auto                    thirdArg{std::make_shared<nImO::StringsArgumentDescriptor>("mode"s, "Transport mode"s,
                                                                                       nImO::ArgumentMode::Optional |
                                                                                       nImO::ArgumentMode::CaseInsensitive,
                                                                                       nImO::kProtocolAnyName, nImO::ChannelName::transportNames())};
    nImO::DescriptorVector  argumentList;
    nImO::StandardOptions   optionValues;
    int                     exitCode{0};

    ODL_INIT(progName.c_str(), kODLoggingOptionIncludeProcessID | //####
             kODLoggingOptionIncludeThreadID | kODLoggingOptionEnableThreadSupport | //####
             kODLoggingOptionWriteToStderr); //####
    ODL_ENTER(); //####
    nImO::Initialize();
    nImO::ReportVersions();
    argumentList.push_back(firstArg);
    argumentList.push_back(secondArg);
    argumentList.push_back(thirdArg);
    if (nImO::ProcessStandardOptions(argc, argv, argumentList, "Connect two channels"s, "nImOconnect service1/out service2/in udp"s, 2016, nImO::kCopyrightName, optionValues,
                                     helpForConnect, nImO::kSkipAutolaunchOption | nImO::kSkipExpandedOption | nImO::kSkipFlavoursOption | nImO::kSkipMachineOption))
    {
        nImO::LoadConfiguration(optionValues._configFilePath);
        try
        {
            nImO::SetSignalHandlers(nImO::CatchSignal);
            if (nImO::ForceLogging())
            {
                optionValues._logging = true;
            }
            auto                ourContext{std::make_shared<nImO::UtilityContext>("connect"s, optionValues._logging)};
            nImO::Connection    registryConnection;

            if (ourContext->asUtilityContext()->findTheRegistry(registryConnection))
            {
                auto        proxy{nImO::RegistryProxy::create(ourContext, registryConnection)};
                auto        fromChannel{firstArg->getCurrentValue()};
                auto        toChannel{secondArg->getCurrentValue()};
                auto        modeRequested{thirdArg->getCurrentValue()};
                auto        fromNode{fromChannel->getNode()};
                auto        fromPath{fromChannel->getPath()};
                auto        toNode{toChannel->getNode()};
                auto        toPath{toChannel->getPath()};
                std::string dataType;
                auto        statusWithBool{proxy->isChannelPresent(fromNode, fromPath)};
                bool        previousStateForFrom{false};
                bool        previousStateForTo{false};
                bool        needToRestoreFromState{false};
                bool        needToRestoreToState{false};

                if (statusWithBool.first.first)
                {
                    if (! statusWithBool.second)
                    {
                        ourContext->report("Channel '"s + fromNode + fromPath + "' not registered."s);
                        exitCode = 1;
                    }
                }
                else
                {
                    std::cerr << "Problem with 'isChannelPresent': " << statusWithBool.first.second << ".\n";
                    exitCode = 1;
                }
                if (0 == exitCode)
                {
                    statusWithBool = proxy->isChannelPresent(toNode, toPath);
                    if (statusWithBool.first.first)
                    {
                        if (! statusWithBool.second)
                        {
                            ourContext->report("Channel '"s + toNode + toPath + "' not registered."s);
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'isChannelPresent': " << statusWithBool.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    if (fromNode == toNode)
                    {
                        ourContext->report("Node '"s + toNode + "' cannot be connected directly to itself."s);
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    // Grab the 'from' channel.
                    statusWithBool = proxy->getChannelInUseAndSet(fromNode, fromPath);
                    if (statusWithBool.first.first)
                    {
                        previousStateForFrom = statusWithBool.second;
                        needToRestoreFromState = true;
                    }
                    else
                    {
                        std::cerr << "Problem with 'getChannelInUseAndSet': " << statusWithBool.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    // Grab the 'to' channel.
                    statusWithBool = proxy->getChannelInUseAndSet(toNode, toPath);
                    if (statusWithBool.first.first)
                    {
                        previousStateForTo = statusWithBool.second;
                        needToRestoreToState = true;
                    }
                    else
                    {
                        std::cerr << "Problem with 'getChannelInUseAndSet': " << statusWithBool.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    // Check if we now have exclusive access to the two channels.
                    if (previousStateForFrom)
                    {
                        ourContext->report("Channel '"s + fromNode + fromPath + "' is already connected."s);
                        exitCode = 1;
                    }
                    else
                    {
                        if (previousStateForTo)
                        {
                            ourContext->report("Channel '"s + toNode + toPath + "' is already connected."s);
                            exitCode = 1;
                        }
                    }
                }
                // We now 'own' the two channels, so we need to resolve if they can be connected.
                std::string         fromDataType;
                std::string         toDataType;
                nImO::TransportType fromModes{nImO::TransportType::kUnknown};
                nImO::TransportType toModes{nImO::TransportType::kUnknown};
                nImO::TransportType resolvedMode{nImO::TransportType::kUnknown};

                if (0 == exitCode)
                {
                    bool    fromIsOutput{false};
                    bool    toIsOutput{false};
                    auto    statusWithChannelInfo{proxy->getChannelInformation(fromNode, fromPath)};

                    if (statusWithChannelInfo.first.first)
                    {
                        if (statusWithChannelInfo.second._found)
                        {
                            fromIsOutput = statusWithChannelInfo.second._isOutput;
                            fromDataType = statusWithChannelInfo.second._dataType;
                            fromModes = statusWithChannelInfo.second._modes;
                        }
                        else
                        {
                            ourContext->report("Channel '"s + fromNode + fromPath + "' was not found."s);
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'getChannelInformation': " << statusWithChannelInfo.first.second << ".\n";
                        exitCode = 1;
                    }
                    if (0 == exitCode)
                    {
                        statusWithChannelInfo = proxy->getChannelInformation(toNode, toPath);
                        if (statusWithChannelInfo.first.first)
                        {
                            if (statusWithChannelInfo.second._found)
                            {
                                toIsOutput = statusWithChannelInfo.second._isOutput;
                                toDataType = statusWithChannelInfo.second._dataType;
                                toModes = statusWithChannelInfo.second._modes;
                            }
                            else
                            {
                                ourContext->report("Channel '"s + toNode + toPath + "' was not found."s);
                                exitCode = 1;
                            }
                        }
                        else
                        {
                            std::cerr << "Problem with 'getChannelInformation': " << statusWithChannelInfo.first.second << ".\n";
                            exitCode = 1;
                        }
                    }
                    if (0 == exitCode)
                    {
                        if (toIsOutput && (! fromIsOutput))
                        {
                            // Swap!
                            std::swap(fromIsOutput, toIsOutput);
                            std::swap(fromDataType, toDataType);
                            std::swap(fromModes, toModes);
                            std::swap(fromChannel, toChannel);
                            std::swap(fromNode, toNode);
                            std::swap(fromPath, toPath);
                        }
                        if (toIsOutput)
                        {
                            ourContext->report("Channel '"s + toNode + toPath + "' is an output."s);
                            exitCode = 1;
                        }
                        else
                        {
                            if (fromIsOutput)
                            {
                                // Do the data types match up? Set 'dataType'.
                                if (fromDataType.empty())
                                {
                                    if (! toDataType.empty())
                                    {
                                        ourContext->report("Channel '"s + fromNode + fromPath + " ("s + fromDataType + ")' cannot be connected to '"s  +
                                                           toNode + toPath + " ("s + toDataType + ")'."s);
                                        exitCode = 1;
                                    }
                                }
                                else
                                {
                                    if (toDataType.empty())
                                    {
                                        dataType = fromDataType;
                                    }
                                    else
                                    {
                                        if (nImO::ConvertToLowerCase(fromDataType) == nImO::ConvertToLowerCase(toDataType))
                                        {
                                            dataType = fromDataType;
                                        }
                                        else
                                        {
                                            ourContext->report("Channel '"s + fromNode + fromPath + " ("s + fromDataType + ")' does not match '"s  +
                                                               toNode + toPath + " ("s + toDataType + ")'."s);
                                            exitCode = 1;
                                        }
                                    }
                                }
                                if (0 == exitCode)
                                {
                                    // Do the modes match up? Set 'resolvedMode'.
                                    resolvedMode = nImO::ResolveTransport(fromModes, toModes);
                                    ODL_I1(resolvedMode); //####
                                    if (nImO::TransportType::kUnknown == resolvedMode)
                                    {
                                        ourContext->report("Channel '"s + fromNode + fromPath + "' has incompatible transport mode with '"s +
                                                           toNode + toPath + "'."s);
                                        exitCode = 1;
                                    }
                                }
                                if (0 == exitCode)
                                {
                                    // Do the modes match up? Set 'resolvedMode'.
                                    resolvedMode = nImO::ResolveTransport(resolvedMode, nImO::ChannelName::transportFromName(modeRequested));
                                    ODL_I1(resolvedMode); //####
                                    if (nImO::TransportType::kUnknown == resolvedMode)
                                    {
                                        ourContext->report("Requested transport mode is incompatible with '"s + fromNode + fromPath +
                                                           "' and '"s + toNode + toPath + "'."s);
                                        exitCode = 1;
                                    }
                                    else
                                    {
                                        if (nImO::TransportType::kAny == resolvedMode)
                                        {
                                            ourContext->report("Requested transport mode is ambiguous."s);
                                            exitCode = 1;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                ourContext->report("Channel '"s + fromNode + fromPath + "' is an input."s);
                                exitCode = 1;
                            }
                        }

                    }
                }
                if (0 == exitCode)
                {
                    // Everything is fine, record the connection!
                    statusWithBool = proxy->addConnection(fromNode, fromPath, toNode, toPath, dataType, resolvedMode);
                    if (statusWithBool.first.first)
                    {
                        if (! statusWithBool.second)
                        {
                            ourContext->report("Channel '"s + fromNode + fromPath + "' could not be connected to '"s  + toNode + toPath + "'."s);
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'addConnection': " << statusWithBool.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    nImO::Connection    fromConnection;
                    nImO::Connection    toConnection;
                    auto                statusWithNodeInfo{proxy->getNodeInformation(fromNode)};

                    if (statusWithNodeInfo.first.first)
                    {
                        if (statusWithNodeInfo.second._found)
                        {
                            fromConnection = statusWithNodeInfo.second._connection;
                        }
                        else
                        {
                            ourContext->report("Unknown node: '"s + fromNode + "'."s);
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'getNodeInformation': " << statusWithNodeInfo.first.second << ".\n";
                        exitCode = 1;
                    }
                    if (0 == exitCode)
                    {
                        statusWithNodeInfo = proxy->getNodeInformation(toNode);
                        if (statusWithNodeInfo.first.first)
                        {
                            if (statusWithNodeInfo.second._found)
                            {
                                toConnection = statusWithNodeInfo.second._connection;
                            }
                            else
                            {
                                ourContext->report("Unknown node: '"s + toNode + "'."s);
                                exitCode = 1;
                            }
                        }
                        else
                        {
                            std::cerr << "Problem with 'getNodeInformation': " << statusWithNodeInfo.first.second << ".\n";
                            exitCode = 1;
                        }
                    }
                    nImO::IPv4Address   receiverAddress;
                    nImO::IPv4Port      receiverPort;

                    if (0 == exitCode)
                    {
                        // Send 'setUpReceiver' command to the 'to' node.
                        auto    argArray{std::make_shared<nImO::Array>()};
                        auto    handler{std::make_unique<nImO::SetUpReceiverResponseHandler>()};

                        argArray->addValue(std::make_shared<nImO::String>(toPath));
                        argArray->addValue(std::make_shared<nImO::String>(toDataType));
                        argArray->addValue(std::make_shared<nImO::Integer>(StaticCast(int64_t, resolvedMode)));
                        auto    status{nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, toConnection, handler.get(), argArray.get(),
                                                                                         nImO::kSetUpReceiverRequest, nImO::kSetUpReceiverResponse)};

                        if (status.first)
                        {
                            nImO::AddressInfo   result{handler->result()};

                            receiverAddress = result._address;
                            receiverPort = result._port;
                        }
                        else
                        {
                            ourContext->report("Problem setting up the channel '"s + toNode + toPath + "': "s + status.second + "."s);
                            exitCode = 1;
                        }
                    }
                    nImO::IPv4Address   senderAddress;
                    nImO::IPv4Port      senderPort;

                    if (0 == exitCode)
                    {
                        // Send 'setUpSender' command to the 'from' node.
                        auto    argArray{std::make_shared<nImO::Array>()};
                        auto    handler{std::make_unique<nImO::SetUpSenderResponseHandler>()};

                        argArray->addValue(std::make_shared<nImO::String>(fromPath));
                        argArray->addValue(std::make_shared<nImO::Address>(receiverAddress));
                        argArray->addValue(std::make_shared<nImO::Integer>(receiverPort));
                        argArray->addValue(std::make_shared<nImO::String>(fromDataType));
                        argArray->addValue(std::make_shared<nImO::Integer>(StaticCast(int64_t, resolvedMode)));
                        auto    status{nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, fromConnection, handler.get(), argArray.get(),
                                                                                         nImO::kSetUpSenderRequest, nImO::kSetUpSenderResponse)};

                        if (status.first)
                        {
                            nImO::AddressInfo   result{handler->result()};

                            senderAddress = result._address;
                            senderPort = result._port;
                        }
                        else
                        {
                            ourContext->report("Problem setting up the channel '"s + fromNode + fromPath + "': "s + status.second + "."s);
                            exitCode = 1;
                        }
                    }
                    if (0 == exitCode)
                    {
                        // Send 'startReceiver' command to the 'to' node.
                        auto    argArray{std::make_shared<nImO::Array>()};
                        auto    handler{std::make_unique<nImO::StartReceiverResponseHandler>()};

                        argArray->addValue(std::make_shared<nImO::String>(toPath));
                        argArray->addValue(std::make_shared<nImO::Address>(senderAddress));
                        argArray->addValue(std::make_shared<nImO::Integer>(senderPort));
                        auto    status{nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, toConnection, handler.get(), argArray.get(),
                                                                                         nImO::kStartReceiverRequest, nImO::kStartReceiverResponse)};

                        if (! status.first)
                        {
                            ourContext->report("Problem starting the channel '"s + toNode + toPath + "': "s + status.second + "."s);
                            exitCode = 1;
                        }
                    }
                    if (0 == exitCode)
                    {
                        // Send 'startSender' command to the 'from' node.
                        auto    argArray{std::make_shared<nImO::Array>()};
                        auto    handler{std::make_unique<nImO::StartSenderResponseHandler>()};

                        argArray->addValue(std::make_shared<nImO::String>(fromPath));
                        auto    status{nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, fromConnection, handler.get(), argArray.get(),
                                                                                         nImO::kStartSenderRequest, nImO::kStartSenderResponse)};

                        if (! status.first)
                        {
                            ourContext->report("Problem starting the channel '"s + fromNode + fromPath + "': "s + status.second + "."s);
                            exitCode = 1;
                        }
                    }
                }
                if (0 != exitCode)
                {
                    if (needToRestoreFromState)
                    {
                        if (! previousStateForFrom)
                        {
                            statusWithBool = proxy->clearChannelInUse(fromNode, fromPath);
                            if (! statusWithBool.first.first)
                            {
                                std::cerr << "Problem with 'clearChannelInUse': " << statusWithBool.first.second << ".\n";
                            }
                        }
                    }
                    if (needToRestoreToState)
                    {
                        if (! previousStateForTo)
                        {
                            statusWithBool = proxy->clearChannelInUse(toNode, toPath);
                            if (! statusWithBool.first.first)
                            {
                                std::cerr << "Problem with 'clearChannelInUse': " << statusWithBool.first.second << ".\n";
                            }
                        }
                    }
                }
            }
            else
            {
                ourContext->report("Registry not found."s);
                exitCode = 2;
            }
            ourContext->report("Exiting."s, false);
        }
        catch (CRef(std::string) fault)
        {
            ODL_S1s(fault); //####
            std::cerr << "Exception: " << fault << "\n";
            exitCode = -1;
        }
        catch (CRef(std::exception) except)
        {
            ODL_S1(except.what()); //####
            std::cerr << "Exception: " << except.what() << '\n';
            exitCode = -1;
        }
        catch (...)
        {
            ODL_LOG("Exception caught"); //####
            exitCode = -1;
        }
    }
    ODL_EXIT_I(exitCode); //####
    return exitCode;
} // main
