//--------------------------------------------------------------------------------------------------
//
//  File:       nImOtalkMain.cpp
//
//  Project:    nImO
//
//  Contains:   A utility application to talk to a nImO channel.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2036 by OpenDragon.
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
//  Created:    2026-07-03
//
//--------------------------------------------------------------------------------------------------

#include <Containers/nImOstringBuffer.h>
#include <Contexts/nImOfilterContext.h>
#include <nImOcallbackWithVoid.h>
#include <nImOchannelName.h>
#include <nImOmainSupport.h>
#include <nImOregistryProxy.h>
#include <nImOserviceOptions.h>
#include <nImOstandardErrorCallback.h>
#include <nImOstopInputCallback.h>

#include <chrono>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief A utility application to talk to a #nImO channel while listening on another. */

/*! @dir Talk
 @brief The set of files that implement the Talk application. */
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Namespace references
#endif // defined(__APPLE__)

using namespace std::chrono_literals;

#if defined(__APPLE__)
# pragma mark Private structures, constants and variables
#endif // defined(__APPLE__)

/*! @brief Used to indicate that there is some received text. */
static std::condition_variable lReceivedCondition;

/*! @brief Used to protect the received text. */
static std::mutex  lReceivedLock;

#if defined(__APPLE__)
# pragma mark Global constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Local functions
#endif // defined(__APPLE__)

/*! @brief Handle console input.
 @param[out] outLine where to place the received text. */
static void
gatherLines
    (Ref(std::string)   outLine)
{
    std::string inLine;

    for ( ; nImO::gKeepRunning; )
    {
        boost::this_thread::yield();
        if (getline(std::cin, inLine))
        {
            {
                std::lock_guard<std::mutex>  lock{lReceivedLock};

                outLine = inLine;
            }
            lReceivedCondition.notify_one();
        }
    }
    lReceivedCondition.notify_one();
} // gatherLines

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)

/*! @brief The entry point for writing to a #nImO channel.

 @param[in] argc The number of arguments in 'argv'.
 @param[in] argv The arguments to be used with the application.
 @return @c 0. */
int
main
    (const int      argc,
     Handle(char)   argv)
{
    std::string             progName{*argv};
    nImO::DescriptorVector  argumentList;
    nImO::ServiceOptions    optionValues;
    int                     exitCode{0};

    ODL_INIT(progName.c_str(), kODLoggingOptionIncludeProcessID | //####
             kODLoggingOptionIncludeThreadID | kODLoggingOptionEnableThreadSupport | //####
             kODLoggingOptionTalkToStderr); //####
    ODL_ENTER(); //####
    nImO::Initialize();
    nImO::ReportVersions();
    if (nImO::ProcessServiceOptions(argc, argv, argumentList, "Talk to a channel and listen on another"s, "nImOtalk"s, 2026, nImO::kCopyrightName, optionValues,
                                    nImO::kSkipExpandedOption | nImO::kSkipMissingOption))
    {
        try
        {
            nImO::CheckArgumentDescriptions(argumentList);
            nImO::LoadConfiguration(optionValues._configFilePath);
            if (optionValues._suppressTerminalKill)
            {
                nImO::SetSignalHandlers(nImO::IgnoreSignal);
            }
            else
            {
                nImO::SetSignalHandlers(nImO::CatchSignal);
            }
            if (nImO::ForceLogging())
            {
                optionValues._logging = true;
            }
            std::string         thisService{"Talk"s};
            auto                nodeName{nImO::ConstructNodeName(optionValues._node, optionValues._randomNodeName, thisService, optionValues._tag,
                                                                 ! optionValues._suppressStandardSuffix)};
            auto                ourContext{std::make_shared<nImO::FilterContext>(argc, argv, optionValues._missingMode, thisService, optionValues._logging, nodeName)};
            nImO::Connection    registryConnection;
            auto                longName{progName + " ["s + nodeName + "]"s};
            auto                cleanup{new nImO::StopInputCallback{ourContext.get()}};

            nImO::SetBreakHandler(cleanup);
            ourContext->setChannelLimits(1, 1);
            if (optionValues._autoLaunch)
            {
                ourContext->findAndLaunchTheRegistry(new nImO::StandardErrorCallback);
            }
            nImO::AddInputOutputHandlers(ourContext, argumentList, false, cleanup);
            if (ourContext->findTheRegistry(registryConnection))
            {
                auto    proxy{nImO::RegistryProxy::create(ourContext, registryConnection)};
                auto    statusWithBool{proxy->isNodePresent(nodeName)};

                if (statusWithBool.first.first)
                {
                    if (statusWithBool.second)
                    {
                        ourContext->report(nodeName + " already running."s);
                        std::cerr << nodeName << " already running.\n";
                        exitCode = 1;
                    }
                    else
                    {
                        statusWithBool = proxy->addNode(nodeName, argc, argv, nImO::ServiceType::InputService,
                                                        ourContext->getCommandConnection());
                        if (statusWithBool.first.first)
                        {
                            if (statusWithBool.second)
                            {
                                bool        inValid{false};
                                bool        outValid{false};
                                std::string inChannelPath;
                                std::string outChannelPath;
                                auto        basePath{optionValues._base};

                                if (! basePath.empty())
                                {
                                    if ('/' != basePath[0])
                                    {
                                        basePath = "/"s + basePath;
                                    }
                                }
                                if (nImO::ChannelName::generatePath(basePath, nImO::ChannelName::ChannelType::Output, 1, 1, outChannelPath))
                                {
                                    statusWithBool = proxy->addChannel(nodeName, outChannelPath, true, optionValues._outType,
                                                                       nImO::TransportType::kAny);
                                    if (statusWithBool.first.first)
                                    {
                                        if (statusWithBool.second)
                                        {
                                            ourContext->addOutputChannel(outChannelPath);
                                            outValid = true;
                                        }
                                        else
                                        {
                                            ourContext->report(outChannelPath + " already registered."s);
                                            std::cerr << outChannelPath << " already registered.\n";
                                            exitCode = 1;
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Problem with 'addChannel': " << statusWithBool.first.second << ".\n";
                                        exitCode = 1;
                                    }
                                }
                                else
                                {
                                    std::cerr << "Invalid channel path '" << basePath << "'.\n";
                                    exitCode = 1;
                                }
                                if (0 == exitCode)
                                {
                                    if (nImO::ChannelName::generatePath(basePath, nImO::ChannelName::ChannelType::Input, 1, 1, inChannelPath))
                                    {
                                        statusWithBool = proxy->addChannel(nodeName, inChannelPath, false, optionValues._inType,
                                                                           nImO::TransportType::kAny);
                                        if (statusWithBool.first.first)
                                        {
                                            if (statusWithBool.second)
                                            {
                                                ourContext->addInputChannel(inChannelPath);
                                                inValid = true;
                                            }
                                            else
                                            {
                                                ourContext->report(inChannelPath + " already registered."s);
                                                std::cerr << inChannelPath << " already registered.\n";
                                                exitCode = 1;
                                            }
                                        }
                                        else
                                        {
                                            std::cerr << "Problem with 'addChannel': " << statusWithBool.first.second << ".\n";
                                            exitCode = 1;
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Invalid channel path '" << basePath << "'.\n";
                                        exitCode = 1;
                                    }

                                }
                                if (0 == exitCode)
                                {
                                    auto    inChannel{ourContext->getInputChannel(inChannelPath)};
                                    auto    outChannel{ourContext->getOutputChannel(outChannelPath)};

                                    if (inChannel && outChannel)
                                    {
                                        auto    isInSignal{nImO::kSignalType == optionValues._inType};
                                        auto    isOutSignal{nImO::kSignalType == optionValues._outType};

                                        if (optionValues._waitForConnections)
                                        {
                                            std::cout << "Waiting for connections.\n";
                                            ourContext->report("Waiting for connections."s);
                                            std::cout.flush();
                                            for ( ; nImO::gKeepRunning; )
                                            {
                                                boost::this_thread::yield();
                                                if (inChannel->isConnected() && outChannel->isConnected())
                                                {
                                                    break;

                                                }
                                            }
                                        }
                                        ourContext->report("Waiting for input."s);
                                        nImO::StringBuffer  inBuffer;
                                        std::string         inLine;
                                        auto                aThread{new boost::thread([&inLine]
                                                                                        (void)
                                                                                        {
                                                                                            gatherLines(inLine);
                                                                                        })};

                                        ODL_P1(aThread); //####
                                        aThread->detach();
                                        std::cout << longName << " ready.\n";
                                        std::cout.flush();
                                        for ( ; nImO::gKeepRunning; )
                                        {
                                            nImO::SpReceivedData    nextData;

                                            {
                                                // Check for text.
                                                std::unique_lock<std::mutex>    lock{lReceivedLock};

                                                for ( ; nImO::gKeepRunning && inLine.empty(); )
                                                {
                                                    boost::this_thread::yield();
                                                    lReceivedCondition.wait_for(lock, 10ms,
                                                                                  []
                                                                                  (void)
                                                                                  {
                                                                                    return (! nImO::gKeepRunning);
                                                                                  });
                                                    if (ourContext->hasMessage())
                                                    {
                                                        nextData = ourContext->getNextMessage();
                                                        break;

                                                    }
                                                }
                                            }
                                            if (nImO::gKeepRunning)
                                            {
                                                if (nextData)
                                                {
                                                    auto                contents{nextData->_receivedMessage};
                                                    bool                okSoFar;
                                                    nImO::StringBuffer  buff;

                                                    contents->printToStringBuffer(buff);
                                                    auto    valString{buff.getString()};

                                                    if (isInSignal)
                                                    {
                                                        okSoFar = ((nullptr != contents->asNumber()) || (nullptr != contents->asLogical()));
                                                    }
                                                    else
                                                    {
                                                        okSoFar = true;
                                                    }
                                                    if (okSoFar)
                                                    {
                                                        std::cout << valString << "\n";
                                                    }
                                                    else
                                                    {
                                                        std::cout << "Non-numeric or non-logical seen '" << valString << "'.\n";
                                                    }
                                                }
                                                if (! inLine.empty())
                                                {
                                                    inBuffer.addString("\n" + inLine);
                                                    inLine.clear();
                                                    if (auto readValue{inBuffer.convertToValue()}; readValue)
                                                    {
                                                        inBuffer.reset();
                                                        if (nImO::gKeepRunning)
                                                        {
                                                            bool    okToSend;

                                                            if (isOutSignal)
                                                            {
                                                                if (nullptr == readValue->asNumber())
                                                                {
                                                                    if (nullptr == readValue->asLogical())
                                                                    {
                                                                        nImO::StringBuffer  buff;

                                                                        readValue->printToStringBuffer(buff);
                                                                        auto    valString{buff.getString()};

                                                                        ourContext->report("Value '"s + valString + "' cannot be used with SIGNAL channels; ignored."s);
                                                                        std::cerr << "Value '" << valString << "' cannot be used with SIGNAL channels; ignored.\n";
                                                                        okToSend = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        okToSend = true;
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    okToSend = true;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                okToSend = true;
                                                            }
                                                            if (okToSend)
                                                            {
                                                                if (! outChannel->send(readValue))
                                                                {
                                                                    ourContext->report("Problem sending to '"s + outChannelPath + "'."s);
                                                                    std::cerr << "Problem sending to " << outChannelPath << ".\n";
                                                                    exitCode = 1;
                                                                    break;

                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        if (! nImO::gPendingStop)
                                        {
                                            bool    alreadyReported{false};

                                            nImO::gKeepRunning = true; // So that the call to 'removeConnection' won't fail...
                                            nImO::CloseConnection(ourContext, nodeName, proxy, outChannelPath, true, alreadyReported);
                                            nImO::CloseConnection(ourContext, nodeName, proxy, inChannelPath, false, alreadyReported);
                                        }
                                        std::cout << longName << " done.\n";
                                        std::cout.flush();
                                    }
                                }
                                if (inValid)
                                {
                                    nImO::gKeepRunning = true; // So that the call to 'removeChannel' won't fail...
                                    statusWithBool = proxy->removeChannel(nodeName, inChannelPath);
                                    if (statusWithBool.first.first)
                                    {
                                        if (! statusWithBool.second)
                                        {
                                            ourContext->report(inChannelPath + " already unregistered."s);
                                            std::cerr << inChannelPath << " already unregistered.\n";
                                            exitCode = 1;
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Problem with 'removeChannel': " << statusWithBool.first.second << ".\n";
                                        exitCode = 1;
                                    }
                                }
                                if (outValid)
                                {
                                    nImO::gKeepRunning = true; // So that the call to 'removeChannel' won't fail...
                                    statusWithBool = proxy->removeChannel(nodeName, outChannelPath);
                                    if (statusWithBool.first.first)
                                    {
                                        if (! statusWithBool.second)
                                        {
                                            ourContext->report(outChannelPath + " already unregistered."s);
                                            std::cerr << outChannelPath << " already unregistered.\n";
                                            exitCode = 1;
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Problem with 'removeChannel': " << statusWithBool.first.second << ".\n";
                                        exitCode = 1;
                                    }
                                }
                                if (! nImO::gPendingStop)
                                {
                                    nImO::gKeepRunning = true; // So that the call to 'removeNode' won't fail...
                                    statusWithBool = proxy->removeNode(nodeName);
                                    if (statusWithBool.first.first)
                                    {
                                        if (! statusWithBool.second)
                                        {
                                            ourContext->report(nodeName + " already unregistered."s);
                                            std::cerr << nodeName << " already unregistered.\n";
                                            exitCode = 1;
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Problem with 'removeNode': " << statusWithBool.first.second << ".\n";
                                        exitCode = 1;
                                    }
                                }
                            }
                            else
                            {
                                ourContext->report(nodeName + " already registered."s);
                                std::cerr << nodeName << " already registered.\n";
                                exitCode = 1;
                            }
                        }
                        else
                        {
                            std::cerr << "Problem with 'addNode': " << statusWithBool.first.second << ".\n";
                            exitCode = 1;
                        }
                    }
                }
                else
                {
                    std::cerr << "Problem with 'isNodePresent': " << statusWithBool.first.second << ".\n";
                    exitCode = 1;
                }
            }
            else
            {
                ourContext->report("Registry not found."s);
                exitCode = 2;
            }
            ourContext->report("Exiting."s);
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
