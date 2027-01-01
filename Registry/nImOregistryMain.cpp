//--------------------------------------------------------------------------------------------------
//
//  File:       nImOregistryMain.cpp
//
//  Project:    nImO
//
//  Contains:   A utility application to provide a central registry for nImO.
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
//  Created:    2022-07-24
//
//--------------------------------------------------------------------------------------------------

#include "CommandHandlers/nImOaddAppToListCommandHandler.h"
#include "CommandHandlers/nImOaddChannelCommandHandler.h"
#include "CommandHandlers/nImOaddConnectionCommandHandler.h"
#include "CommandHandlers/nImOaddNodeCommandHandler.h"
#include "CommandHandlers/nImOclearAppListForLauncherCommandHandler.h"
#include "CommandHandlers/nImOclearChannelInUseCommandHandler.h"
#include "CommandHandlers/nImOgetChannelInformationCommandHandler.h"
#include "CommandHandlers/nImOgetChannelInUseAndSetCommandHandler.h"
#include "CommandHandlers/nImOgetChannelInUseCommandHandler.h"
#include "CommandHandlers/nImOgetConnectionInformationCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllApplicationsCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllApplicationsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllChannelsCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllChannelsOnMachineCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllChannelsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllConnectionsCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllConnectionsOnMachineCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllConnectionsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllMachinesCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllNodesCommandHandler.h"
#include "CommandHandlers/nImOgetInformationForAllNodesOnMachineCommandHandler.h"
#include "CommandHandlers/nImOgetKeysForAllUnconnectedChannelsCommandHandler.h"
#include "CommandHandlers/nImOgetKeysForAllUnconnectedChannelsOnMachineCommandHandler.h"
#include "CommandHandlers/nImOgetKeysForAllUnconnectedChannelsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetLaunchDetailsCommandHandler.h"
#include "CommandHandlers/nImOgetMachineInformationCommandHandler.h"
#include "CommandHandlers/nImOgetNamesOfMachinesCommandHandler.h"
#include "CommandHandlers/nImOgetNamesOfNodesCommandHandler.h"
#include "CommandHandlers/nImOgetNamesOfNodesOnMachineCommandHandler.h"
#include "CommandHandlers/nImOgetNodeInformationCommandHandler.h"
#include "CommandHandlers/nImOgetNodesWithApplicationCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfApplicationsCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfApplicationsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfChannelsCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfChannelsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfConnectionsCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfInputChannelsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfMachinesCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfNodesCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfNodesOnMachineCommandHandler.h"
#include "CommandHandlers/nImOgetNumberOfOutputChannelsOnNodeCommandHandler.h"
#include "CommandHandlers/nImOisChannelPresentCommandHandler.h"
#include "CommandHandlers/nImOisMachinePresentCommandHandler.h"
#include "CommandHandlers/nImOisNodePresentCommandHandler.h"
#include "CommandHandlers/nImOremoveChannelCommandHandler.h"
#include "CommandHandlers/nImOremoveChannelsForNodeCommandHandler.h"
#include "CommandHandlers/nImOremoveConnectionCommandHandler.h"
#include "CommandHandlers/nImOremoveNodeCommandHandler.h"
#include "CommandHandlers/nImOsetChannelInUseCommandHandler.h"
#include "nImOregistry.h"
#include "nImOregistryContext.h"

#include <Contexts/nImOserviceContext.h>
#include <nImOmainSupport.h>
#include <nImOregistryCommands.h>
#include <nImOserviceOptions.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief A service application to register #nImO entities. */

/*! @dir Registry
 @brief The set of files that implement the Register application. */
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
# pragma mark Global functions
#endif // defined(__APPLE__)

/*! @brief The entry point for the #nImO Registry.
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
             kODLoggingOptionWriteToStderr); //####
    ODL_ENTER(); //####
    nImO::Initialize();
    nImO::ReportVersions();
    if (nImO::ProcessServiceOptions(argc, argv, argumentList, "Maintain a registry of services"s, "nImOregistry", 2022, nImO::kCopyrightName, optionValues,
                                    nImO::kSkipAutolaunchOption | nImO::kSkipBaseOption | nImO::kSkipDescribeOption | nImO::kSkipExpandedOption |
                                    nImO::kSkipInTypeOption | nImO::kSkipMissingOption | nImO::kSkipNodeOption | nImO::kSkipOutTypeOption |
                                    nImO::kSkipRandomNodeOption | nImO::kSkipSignalOption | nImO::kSkipTagOption | nImO::kSkipWaitOption))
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
            nImO::DisableWaitForRegistry(true);
            std::string thisService{"Registry"s};
            auto        ourContext{std::make_shared<nImO::RegistryContext>(argc, argv, thisService + "-"s, optionValues._logging, true)};

            ourContext->setTag(thisService + "-"s + ourContext->getRegistryName());
            nImO::ServiceContext::addStandardHandlers(ourContext, true);
            if (ourContext->findTheRegistry())
            {
                ourContext->report("Registry already running."s);
                std::cerr << "Registry already running.\n";
            }
            else
            {
                auto    theRegistry{std::make_shared<nImO::Registry>(ourContext, optionValues._logging)};

                if (theRegistry)
                {
                    auto    asRegistryContext{ReinterpretCast(Ptr(nImO::RegistryContext), ourContext.get())};

                    asRegistryContext->addHandler(nImO::kAddAppToListRequest,
                                                  std::make_shared<nImO::AddAppToListCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kAddChannelRequest,
                                                  std::make_shared<nImO::AddChannelCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kAddConnectionRequest,
                                                  std::make_shared<nImO::AddConnectionCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kAddNodeRequest,
                                                  std::make_shared<nImO::AddNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kClearAppListForLauncherRequest,
                                                  std::make_shared<nImO::ClearAppListForLauncherCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kClearChannelInUseRequest,
                                                  std::make_shared<nImO::ClearChannelInUseCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetChannelInformationRequest,
                                                  std::make_shared<nImO::GetChannelInformationCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetChannelInUseAndSetRequest,
                                                  std::make_shared<nImO::GetChannelInUseAndSetCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetChannelInUseRequest,
                                                  std::make_shared<nImO::GetChannelInUseCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetConnectionInformationRequest,
                                                  std::make_shared<nImO::GetConnectionInformationCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllApplicationsOnNodeRequest,
                                                  std::make_shared<nImO::GetInformationForAllApplicationsOnNodeCommandHandler>(ourContext,
                                                                                                                               theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllApplicationsRequest,
                                                  std::make_shared<nImO::GetInformationForAllApplicationsCommandHandler>(ourContext,
                                                                                                                         theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllChannelsOnMachineRequest,
                                                  std::make_shared<nImO::GetInformationForAllChannelsOnMachineCommandHandler>(ourContext,
                                                                                                                              theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllChannelsOnNodeRequest,
                                                  std::make_shared<nImO::GetInformationForAllChannelsOnNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllChannelsRequest,
                                                  std::make_shared<nImO::GetInformationForAllChannelsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllConnectionsOnMachineRequest,
                                                  std::make_shared<nImO::GetInformationForAllConnectionsOnMachineCommandHandler>(ourContext,
                                                                                                                                 theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllConnectionsOnNodeRequest,
                                                  std::make_shared<nImO::GetInformationForAllConnectionsOnNodeCommandHandler>(ourContext,
                                                                                                                              theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllConnectionsRequest,
                                                  std::make_shared<nImO::GetInformationForAllConnectionsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllMachinesRequest,
                                                  std::make_shared<nImO::GetInformationForAllMachinesCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllNodesOnMachineRequest,
                                                  std::make_shared<nImO::GetInformationForAllNodesOnMachineCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetInformationForAllNodesRequest,
                                                  std::make_shared<nImO::GetInformationForAllNodesCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetKeysForAllUnconnectedChannelsOnMachineRequest,
                                                  std::make_shared<nImO::GetKeysForAllUnconnectedChannelsOnMachineCommandHandler>(ourContext,
                                                                                                                                  theRegistry));
                    asRegistryContext->addHandler(nImO::kGetKeysForAllUnconnectedChannelsOnNodeRequest,
                                                  std::make_shared<nImO::GetKeysForAllUnconnectedChannelsOnNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetKeysForAllUnconnectedChannelsRequest,
                                                  std::make_shared<nImO::GetKeysForAllUnconnectedChannelsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetLaunchDetailsRequest,
                                                  std::make_shared<nImO::GetLaunchDetailsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetMachineInformationRequest,
                                                  std::make_shared<nImO::GetMachineInformationCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNamesOfMachinesRequest,
                                                  std::make_shared<nImO::GetNamesOfMachinesCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNamesOfNodesOnMachineRequest,
                                                  std::make_shared<nImO::GetNamesOfNodesOnMachineCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNamesOfNodesRequest,
                                                  std::make_shared<nImO::GetNamesOfNodesCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNodeInformationRequest,
                                                  std::make_shared<nImO::GetNodeInformationCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNodesWithApplicationRequest,
                                                  std::make_shared<nImO::GetNodesWithApplicationCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfApplicationsOnNodeRequest,
                                                  std::make_shared<nImO::GetNumberOfApplicationsOnNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfApplicationsRequest,
                                                  std::make_shared<nImO::GetNumberOfApplicationsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfChannelsOnNodeRequest,
                                                  std::make_shared<nImO::GetNumberOfChannelsOnNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfChannelsRequest,
                                                  std::make_shared<nImO::GetNumberOfChannelsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfConnectionsRequest,
                                                  std::make_shared<nImO::GetNumberOfConnectionsCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfInputChannelsOnNodeRequest,
                                                  std::make_shared<nImO::GetNumberOfInputChannelsOnNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfMachinesRequest,
                                                  std::make_shared<nImO::GetNumberOfMachinesCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfNodesOnMachineRequest,
                                                  std::make_shared<nImO::GetNumberOfNodesOnMachineCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfNodesRequest,
                                                  std::make_shared<nImO::GetNumberOfNodesCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kGetNumberOfOutputChannelsOnNodeRequest,
                                                  std::make_shared<nImO::GetNumberOfOutputChannelsOnNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kIsChannelPresentRequest,
                                                  std::make_shared<nImO::IsChannelPresentCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kIsMachinePresentRequest,
                                                  std::make_shared<nImO::IsMachinePresentCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kIsNodePresentRequest,
                                                  std::make_shared<nImO::IsNodePresentCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kRemoveChannelRequest,
                                                  std::make_shared<nImO::RemoveChannelCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kRemoveChannelsForNodeRequest,
                                                  std::make_shared<nImO::RemoveChannelsForNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kRemoveConnectionRequest,
                                                  std::make_shared<nImO::RemoveConnectionCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kRemoveNodeRequest,
                                                  std::make_shared<nImO::RemoveNodeCommandHandler>(ourContext, theRegistry));
                    asRegistryContext->addHandler(nImO::kSetChannelInUseRequest,
                                                  std::make_shared<nImO::SetChannelInUseCommandHandler>(ourContext, theRegistry));
                    bool    okSoFar{false};

                    if (nImO::RegistryMode::kMDNS == (nImO::RegistryMode::kMDNS & asRegistryContext->getSearchMode()))
                    {
                        okSoFar = asRegistryContext->makePortAnnouncement(asRegistryContext->getCommandPort(), asRegistryContext->getRegistryServiceName(),
                                                                          nImO::GetShortComputerName(), nImO::kRegistryAddressKey);
                    }
                    if (nImO::RegistryMode::kMulticast == (nImO::RegistryMode::kMulticast & asRegistryContext->getSearchMode()))
                    {
                        if (asRegistryContext->setUpMulticastPorts())
                        {
                            ourContext->report("Starting multicast receiver for Registry."s);
                            okSoFar = true;
                        }
                    }
                    if (okSoFar)
                    {
                        nImO::ServiceContext::TimerSet  timers;

                        std::cout << progName << " ready.\n";
                        std::cout.flush();
                        asRegistryContext->sendPeriodicActiveMessages(timers);
                        if (nImO::RegistryMode::kMulticast == (nImO::RegistryMode::kMulticast & asRegistryContext->getSearchMode()))
                        {
                            asRegistryContext->restartQueue();
                        }
                        for ( ; nImO::gKeepRunning; )
                        {
                            boost::this_thread::yield();
                            asRegistryContext->processMulticastMessages();
                        }
                        if (nImO::RegistryMode::kMDNS == (nImO::RegistryMode::kMDNS & asRegistryContext->getSearchMode()))
                        {
                            asRegistryContext->removeAnnouncement();
                        }
                        for (CRef(auto) walker : timers)
                        {
                            walker->cancel();
                        }
                        std::cout << progName << " done.\n";
                        std::cout.flush();
                    }
                }
                else
                {
                    ourContext->report("Could not create Registry."s);
                }
            }
            nImO::EnableWaitForRegistry();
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
