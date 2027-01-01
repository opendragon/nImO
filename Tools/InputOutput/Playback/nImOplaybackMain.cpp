//--------------------------------------------------------------------------------------------------
//
//  File:       nImOplaybackMain.cpp
//
//  Project:    nImO
//
//  Contains:   A utility application to playback from a file to a nImO channel.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2024 by OpenDragon.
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
//  Created:    2024-10-17
//
//--------------------------------------------------------------------------------------------------

#include <ArgumentDescriptors/nImOlogicalArgumentDescriptor.h>
#include <ArgumentDescriptors/nImOdoubleArgumentDescriptor.h>
#include <ArgumentDescriptors/nImOfilePathArgumentDescriptor.h>
#include <Containers/nImOarray.h>
#include <Containers/nImOstringBuffer.h>
#include <Contexts/nImOsourceContext.h>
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
 @brief A utility application to playback to a #nImO channel. */

/*! @dir Playback
 @brief The set of files that implement the Playback application. */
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

#if defined(__APPLE__)
# pragma mark Global constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Local functions
#endif // defined(__APPLE__)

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
    auto                    firstArg{std::make_shared<nImO::FilePathArgumentDescriptor>("input"s, "File to read from"s, nImO::ArgumentMode::Required)};
    auto                    secondArg{std::make_shared<nImO::DoubleArgumentDescriptor>("interval"s, "Number of seconds between messages"s,
                                                                                       nImO::ArgumentMode::Optional | nImO::ArgumentMode::Mutable, 1.0, true, 0.0, false, 0.0)};
    auto                    thirdArg{std::make_shared<nImO::LogicalArgumentDescriptor>("loop"s, "Repeat sending the file contents"s,
                                                                                       nImO::ArgumentMode::Optional | nImO::ArgumentMode::Mutable, false)};
    nImO::DescriptorVector  argumentList;
    nImO::ServiceOptions    optionValues;
    int                     exitCode{0};

    ODL_INIT(progName.c_str(), kODLoggingOptionIncludeProcessID | //####
             kODLoggingOptionIncludeThreadID | kODLoggingOptionEnableThreadSupport | //####
             kODLoggingOptionPlaybackToStderr); //####
    ODL_ENTER(); //####
    nImO::Initialize();
    nImO::ReportVersions();
    argumentList.push_back(firstArg);
    argumentList.push_back(secondArg);
    argumentList.push_back(thirdArg);
    if (nImO::ProcessServiceOptions(argc, argv, argumentList, "Playback from a file to a channel"s, "nImOplayback recording.txt"s, 2024, nImO::kCopyrightName,
                                    optionValues, nImO::kSkipExpandedOption | nImO::kSkipInTypeOption | nImO::kSkipMissingOption))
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
            std::string         thisService{"Playback"s};
            auto                nodeName{nImO::ConstructNodeName(optionValues._node, optionValues._randomNodeName, thisService, optionValues._tag,
                                                                 ! optionValues._suppressStandardSuffix)};
            auto                ourContext{std::make_shared<nImO::SourceContext>(argc, argv, thisService, optionValues._logging, nodeName)};
            nImO::Connection    registryConnection;
            auto                longName{progName + " ["s + nodeName + "]"s};
            auto                cleanup{new nImO::StopInputCallback{ourContext.get()}};

            nImO::SetBreakHandler(cleanup);
            ourContext->setChannelLimits(0, 1);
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
                                bool        outValid{false};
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
                                    std::string workingPath{firstArg->getCurrentValue()};

#if MAC_OR_LINUX_OR_BSD_
                                    if (0 == access(workingPath.c_str(), R_OK))
#else // not MAC_OR_LINUX_OR_BSD_
                                    if (0 == _access(workingPath.c_str(), 4))
#endif // not MAC_OR_LINUX_OR_BSD_
                                    {
                                        std::ifstream   inStream{workingPath};

                                        if (inStream)
                                        {
                                            auto    outChannel{ourContext->getOutputChannel(outChannelPath)};

                                            if (outChannel)
                                            {
                                                nImO::StringBuffer  inBuffer;
                                                std::string         inLine;
                                                nImO::Array         inValues;

                                                std::cout << progName << " ready.\n";
                                                std::cout.flush();
                                                // Collect the file as a sequence of objects.
                                                for ( ; getline(inStream, inLine); )
                                                {
                                                    inBuffer.addString("\n" + inLine);
                                                    if (auto readValue{inBuffer.convertToValue()}; readValue)
                                                    {
                                                        inBuffer.reset();
                                                        inValues.addValue(readValue);
                                                    }
                                                }
                                                if (optionValues._waitForConnections)
                                                {
                                                    std::cout << "Waiting for connection.\n";
                                                    std::cout.flush();
                                                    ourContext->report("Waiting for connection."s);
                                                    for ( ; nImO::gKeepRunning; )
                                                    {
                                                        boost::this_thread::yield();
                                                        if (outChannel->isConnected())
                                                        {
                                                            break;

                                                        }
                                                    }
                                                }
                                                nImO::ServiceContext::TimerSet  timers;

                                                for ( ; nImO::gKeepRunning; )
                                                {
                                                    auto    numMilliseconds{StaticCast(int, 1000.0 * secondArg->getCurrentValue())};
                                                    auto    repeatValues{thirdArg->getCurrentValue()};

                                                    for (size_t ii{0}; nImO::gKeepRunning && (ii < inValues.size()); ++ii)
                                                    {
                                                        if (! outChannel->send(inValues[ii]))
                                                        {
                                                            ourContext->report("Problem sending to '"s + outChannelPath + "'."s);
                                                            std::cerr << "Problem sending to " << outChannelPath << ".\n";
                                                            exitCode = 1;
                                                            break;

                                                        }
                                                        // delay
                                                        if (0 < numMilliseconds)
                                                        {
                                                            bool    doneFlag{false};
                                                            auto    aTimer{std::make_shared<BAS_t>(*ourContext->getService())};

                                                            timers.insert(aTimer);
                                                            aTimer->expires_after(std::chrono::milliseconds(numMilliseconds));
                                                            aTimer->async_wait([&doneFlag, aTimer]
                                                                               (CRef(BSErr) error)
                                                                               {
                                                                                    NIMO_UNUSED_VAR_(error);
                                                                                    doneFlag = true;
                                                                                });
                                                            for ( ; nImO::gKeepRunning; )
                                                            {
                                                                // Do something to use up a bit of time...
                                                                boost::this_thread::yield();
                                                                if (doneFlag)
                                                                {
                                                                    break;

                                                                }
                                                            }
                                                        }
                                                    }
                                                    if ((0 != exitCode) || (! repeatValues))
                                                    {
                                                        break;

                                                    }
                                                }
                                                for (CRef(auto) walker : timers)
                                                {
                                                    walker->cancel();
                                                }
                                                if (! nImO::gPendingStop)
                                                {
                                                    bool    alreadyReported{false};

                                                    nImO::gKeepRunning = true; // So that the call to 'removeConnection' won't fail...
                                                    nImO::CloseConnection(ourContext, nodeName, proxy, outChannelPath, true, alreadyReported);
                                                }
                                                std::cout << progName << " done.\n";
                                                std::cout.flush();
                                            }
                                        }
                                        else
                                        {
                                            std::cerr << "Input file could not be read.\n";
                                            exitCode = 1;
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Input file could not be found.\n";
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
