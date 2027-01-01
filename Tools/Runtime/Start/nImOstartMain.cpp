//--------------------------------------------------------------------------------------------------
//
//  File:       nImOstartMain.cpp
//
//  Project:    nImO
//
//  Contains:   A utility application to start a service via a nImO starter.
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
//  Created:    2024-01-26
//
//--------------------------------------------------------------------------------------------------

#include <ArgumentDescriptors/nImOstringArgumentDescriptor.h>
#include <BasicTypes/nImOstring.h>
#include <Containers/nImOarray.h>
#include <Contexts/nImOutilityContext.h>
#include <ResponseHandlers/nImOgetRunOptionsForAppResponseHandler.h>
#include <ResponseHandlers/nImOgetRunParamsForAppResponseHandler.h>
#include <ResponseHandlers/nImOstartAppResponseHandler.h>
#include <nImOchannelName.h>
#include <nImOlauncherCommands.h>
#include <nImOmainSupport.h>
#include <nImOregistryProxy.h>
#include <nImOrequestResponse.h>
#include <nImOstandardErrorCallback.h>
#include <nImOstandardOptions.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief A utility application to start a service via a #nImO launcher. */

/*! @dir Start
 @brief The set of files that implement the Bridge application. */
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

/*! @brief Generate a node name.
 @param[in] initialName The initial name provided for the node.
 @param[in] serviceName The service to be launched.
 @param[in] theOptions The command-line options to be applied.
 @return The node name to be used. */
static std::string
constructNodeNameFromOptions
    (CRef(std::string)              initialName,
     CRef(std::string)              serviceName,
     CRef(nImO::StdStringVector)    theOptions)
{
    ODL_ENTER(); //####
    ODL_S2s(initialName, serviceName); //####
    bool        addSuffix{true};
    bool        useRandomName{false};
    std::string nodeName{initialName};
    std::string tag;

    for (CRef(auto) walker : theOptions)
    {
        if (0 < walker.length())
        {
            auto    optionChar{walker.substr(0, 1)[0]};
            auto    optionValue{walker.substr(1, walker.length())};

            switch (optionChar)
            {
                case 'n' :
                    nodeName = optionValue;
                    break;

                case 'r' :
                    useRandomName = true;
                    break;

                case 't' :
                    tag = optionValue;
                    break;

                case 'x' :
                    addSuffix = false;
                    break;

                default :
                    break;

            }
        }
    }
    std::string result{nImO::ConstructNodeName(nodeName, useRandomName, serviceName, tag, addSuffix)};

    ODL_EXIT_s(result); //####
    return result;
} // constructNodeNameFromOptions

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)

/*! @brief The entry point for starting a service via a #nImO launcher.

 @param[in] argc The number of arguments in 'argv'.
 @param[in] argv The arguments to be used with the application.
 @return @c 0. */
int
main
    (const int      argc,
     Handle(char)   argv)
{
    std::string             progName{*argv};
    auto                    firstArg{std::make_shared<nImO::StringArgumentDescriptor>("launcher"s, "Launcher to use"s,
                                                                                      nImO::ArgumentMode::Optional)};
    auto                    secondArg{std::make_shared<nImO::StringArgumentDescriptor>("service"s, "Service to start"s,
                                                                                       nImO::ArgumentMode::Optional)};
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
    if (nImO::ProcessStandardOptions(argc, argv, argumentList, "Start a service"s, "nImOstart launcher-node Junction"s, 2024,
                                     nImO::kCopyrightName, optionValues, nullptr, nImO::kSkipExpandedOption |
                                     nImO::kSkipFlavoursOption | nImO::kSkipMachineOption))
    {
        nImO::LoadConfiguration(optionValues._configFilePath);
        try
        {
            nImO::SetSignalHandlers(nImO::CatchSignal);
            if (nImO::ForceLogging())
            {
                optionValues._logging = true;
            }
            auto                ourContext{std::make_shared<nImO::UtilityContext>("start"s, optionValues._logging)};
            nImO::Connection    registryConnection;

            if (optionValues._autoLaunch)
            {
                ourContext->findAndLaunchTheRegistry(new nImO::StandardErrorCallback);
            }
            if (ourContext->asUtilityContext()->findTheRegistry(registryConnection))
            {
                auto                proxy{nImO::RegistryProxy::create(ourContext, registryConnection)};
                nImO::Connection    launcherConnection;
                auto                launcherName{firstArg->getCurrentValue()};
                auto                serviceName{secondArg->getCurrentValue()};

                if (launcherName.empty())
                {
                    auto    statusWithAllNodes{proxy->getInformationForAllNodes()};

                    if (statusWithAllNodes.first.first)
                    {
                        nImO::StdStringSet  launchers;
                        auto                nodes{statusWithAllNodes.second};

                        for (CRef(auto) walker : nodes)
                        {
                            if (walker._found && (nImO::ServiceType::LauncherService == walker._serviceType))
                            {
                                launchers.insert(walker._name);
                            }
                        }
                        if (launchers.empty())
                        {
                            ourContext->report("No launchers found."s);
                            exitCode = 1;
                        }
                        else
                        {
                            std::cout << "The following launchers are available:\n";
                            int count{0};
                            int selection{0};

                            std::cout << "\t0 : <select none and leave>\n";
                            for (CRef(auto) walker : launchers)
                            {
                                ++count;
                                std::cout << "\t" << count << " : " << walker << "\n";
                            }
                            do
                             {
                                 std::cout << "Selection? ";
                                 std::cout.flush();
                                 std::cin >> selection;
                             }
                            while ((0 > selection) || (selection > count));
                            // Eat any pending newline.
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            if (0 == selection)
                            {
                                exitCode = 2;
                            }
                            else
                            {
                                count = 0;
                                for (CRef(auto) walker : launchers)
                                {
                                    ++count;
                                    if (selection == count)
                                    {
                                        launcherName = walker;
                                        if (auto subWalker{std::find_if(nodes.begin(), nodes.end(),
                                                                        [launcherName](const auto aNode)
                                                                        {
                                                                            return (aNode._name == launcherName);
                                                                        })};
                                            nodes.end() != subWalker)
                                        {
                                            launcherConnection = subWalker->_connection;
                                        }
                                        break;

                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'getInformationForAllNodes': " << statusWithAllNodes.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                else
                {
                    auto    statusWithNodeInfo{proxy->getNodeInformation(launcherName)};

                    if (statusWithNodeInfo.first.first)
                    {
                        if (statusWithNodeInfo.second._found)
                        {
                            if (nImO::ServiceType::LauncherService == statusWithNodeInfo.second._serviceType)
                            {
                                launcherConnection = statusWithNodeInfo.second._connection;
                            }
                            else
                            {
                                ourContext->report("'" + launcherName + "' is not a launcher."s);
                                exitCode = 1;
                            }
                        }
                        else
                        {
                            ourContext->report("Unknown node: '"s + launcherName + "'."s);
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'getNodeInformation': " << statusWithNodeInfo.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    auto    statusWithInfo{proxy->getInformationForAllApplicationsOnNode(launcherName)};

                    if (statusWithInfo.first.first)
                    {
                        auto    applicationsInfo{statusWithInfo.second};

                        if (serviceName.empty())
                        {
                            std::cout << "The following services are available from launcher '" << launcherName << "':\n";
                            int count{0};
                            int selection{0};

                            std::cout << "\t0 : <select none and leave>\n";
                            for (CRef(auto) walker : applicationsInfo)
                            {
                                if (walker._found)
                                {
                                    ++count;
                                    std::cout << "\t" << count << " : " << walker._appName << " -> " << walker._appDescription << "\n";
                                }
                            }
                            do
                             {
                                 std::cout << "Selection? ";
                                 std::cout.flush();
                                 std::cin >> selection;
                             }
                            while ((0 > selection) || (selection > count));
                            // Eat any pending newline.
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            if (0 == selection)
                            {
                                exitCode = 2;
                            }
                            else
                            {
                                count = 0;
                                for (CRef(auto) walker : applicationsInfo)
                                {
                                    ++count;
                                    if (selection == count)
                                    {
                                        serviceName = walker._appName;
                                        break;

                                    }
                                }
                            }
                        }
                        else
                        {
                            if (! std::any_of(applicationsInfo.begin(), applicationsInfo.end(),
                                                [serviceName](CRef(auto) walker)
                                                {
                                                    return (walker._found && (walker._appName == serviceName));
                                                }))
                            {
                                ourContext->report("Unknown service: '"s + serviceName + "' on launcher '" + launcherName + "'."s);
                                exitCode = 1;
                            }
                        }
                    }
                    else
                    {
                        std::cerr << "Problem with 'getInformationForAllApplicationsOnNode': " << statusWithInfo.first.second << ".\n";
                        exitCode = 1;
                    }
                }
                if (0 == exitCode)
                {
                    auto    argArray1{std::make_shared<nImO::Array>()};
                    auto    handler1{std::make_unique<nImO::GetRunOptionsForAppResponseHandler>()};

                    argArray1->addValue(std::make_shared<nImO::String>(serviceName));
                    auto    statusWithBool{nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, launcherConnection, handler1.get(),
                                                                                             argArray1.get(), nImO::kGetRunOptionsForAppRequest,
                                                                                             nImO::kGetRunOptionsForAppResponse)};

                    if (statusWithBool.first)
                    {
                        std::set<char>  availableOptions;

                        for (CRef(auto) walker : handler1->result())
                        {
                            auto    aChar{std::tolower(walker)};

                            if (('a' != aChar) && ('@' != aChar))
                            {
                                // A service will report options that we aren't going to use.
                                availableOptions.insert(aChar);
                            }
                        }
                        auto    argArray2{std::make_shared<nImO::Array>()};
                        auto    handler2{std::make_unique<nImO::GetRunParamsForAppResponseHandler>()};

                        argArray2->addValue(std::make_shared<nImO::String>(serviceName));
                        statusWithBool = nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, launcherConnection, handler2.get(),
                                                                                           argArray2.get(), nImO::kGetRunParamsForAppRequest,
                                                                                           nImO::kGetRunParamsForAppResponse);

                        if (statusWithBool.first)
                        {
                            nImO::DescriptorVector  appDescriptors;

                            for (CRef(auto) walker : handler2->result())
                            {
                                auto    descriptor{nImO::ConvertStringToDescriptor(walker)};

                                if (descriptor)
                                {
                                    appDescriptors.push_back(descriptor);
                                }
                                else
                                {
                                    ourContext->report("Bad argument descriptor: '" + walker + "'.");
                                    exitCode = 1;
                                }
                            }
                            if (0 == exitCode)
                            {
                                std::set<char>  optionNeedsName;
                                std::set<char>  optionNeedsString;

                                std::cout << "Options for '" << serviceName << "' on '" << launcherName << "':\n";
                                std::cout << "\t-\t<select none and leave>\n";
                                for (auto charWalker : availableOptions)
                                {
                                    std::cout << "\t" << charWalker << "\t";
                                    switch (charWalker)
                                    {
                                        case 'b' :
                                            std::cout << "Specify the base name for channels"; // string arg required
                                            optionNeedsName.insert(charWalker);
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 'c' :
                                            std::cout << "Specify the path to the configuration file"; // file path arg required
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 'e' :
                                            std::cout << "Display more details";
                                            break;

                                        case 'i' :
                                            std::cout << "Specify the data type for the input channel(s)"; // string arg required
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 'l' :
                                            std::cout << "Log the application";
                                            break;

                                        case 'n' :
                                            std::cout << "Specify a non-default node name to be used"; // string arg required
                                            optionNeedsName.insert(charWalker);
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 'o' :
                                            std::cout << "Specify the data type for the output channel(s)"; // string arg required
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 'r' :
                                            std::cout << "Specify that a random node name will be used"; // string arg required
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 's' :
                                            std::cout << "Specify that all channels are for SIGNAL message";
                                            break;

                                        case 't' :
                                            std::cout << "Specify the tag to be used as part of the service name"; // string arg required
                                            optionNeedsName.insert(charWalker);
                                            optionNeedsString.insert(charWalker);
                                            break;

                                        case 'w' :
                                            std::cout << "Wait for connection(s)";
                                            break;

                                        case 'x' :
                                            std::cout << "Don't apply the default suffix to the node name";
                                            break;

                                        default :
                                            std::cout << "<unexpected option '" << charWalker << "'>";
                                            break;

                                    }
                                    std::cout << "\n";
                                }
                                std::string             optionsSoFar;
                                nImO::StdStringVector   optionsToApply;

                                // Build up the option list:
                                for ( ; ; )
                                {
                                    if (! optionsSoFar.empty())
                                    {
                                        std::cout << "Selected options: " << optionsSoFar << "\n";
                                    }
                                    std::cout << "Option to apply (empty line when finished): ";
                                    std::cout.flush();
                                    std::string inLine;

                                    if (getline(std::cin, inLine))
                                    {
                                        // Trim down the input
                                        inLine = nImO::LeftTrim(inLine);
                                        if (inLine.empty())
                                        {
                                            break;

                                        }
                                        auto    aChar{StaticCast(char, std::tolower(inLine[0]))};

                                        if ('-' == aChar)
                                        {
                                            exitCode = 2;
                                            break;

                                        }
                                        if (availableOptions.end() == availableOptions.find(aChar))
                                        {
                                            std::cout << "No such option.\n";
                                            std::cout.flush();
                                        }
                                        else
                                        {
                                            std::string newOption{aChar};

                                            if (optionNeedsString.end() == optionNeedsString.find(aChar))
                                            {
                                                optionsSoFar += " "s + aChar;
                                                optionsToApply.push_back(newOption);
                                            }
                                            else
                                            {
                                                std::cout << "Argument for the option: ";
                                                std::cout.flush();
                                                if (getline(std::cin, inLine))
                                                {
                                                    // Trim down the input
                                                    inLine = nImO::LeftTrim(inLine);
                                                    if (inLine.empty())
                                                    {
                                                        std::cout << "Empty argument. Option ignored.\n";
                                                        std::cout.flush();
                                                    }
                                                    else
                                                    {
                                                        inLine = nImO::RightTrim(inLine);
                                                        if (optionNeedsName.end() == optionNeedsName.find(aChar))
                                                        {
                                                            optionsSoFar += " "s + aChar;
                                                            newOption += inLine;
                                                            optionsToApply.push_back(newOption);
                                                        }
                                                        else
                                                        {
                                                            if (nImO::ValidNameSegment(inLine))
                                                            {
                                                                optionsSoFar += " "s + aChar;
                                                                newOption += inLine;
                                                                optionsToApply.push_back(newOption);
                                                            }
                                                            else
                                                            {
                                                                std::cout << "Invalid argument. Option ignored.\n";
                                                                std::cout.flush();
                                                            }
                                                        }
                                                    }
                                                }
                                                else
                                                {
                                                    // EOF - just exit the loop.
                                                    break;

                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        // EOF - just exit the loop.
                                        break;

                                    }
                                }
                                if (0 == exitCode)
                                {
                                    // Check if the application already has been registered!
                                    auto    newNodeName{constructNodeNameFromOptions(launcherName, serviceName, optionsToApply)};
                                    auto    statusWithInfo{proxy->getNodeInformation(newNodeName)};

                                    if (statusWithInfo.first.first)
                                    {
                                        if (statusWithInfo.second._found)
                                        {
                                            ourContext->report("Node '"s + newNodeName + "' already present."s);
                                            exitCode = 1;
                                        }
                                        else
                                        {
                                            if (! appDescriptors.empty())
                                            {
                                                std::cout << "Parameters for '" << serviceName << "' on '" << launcherName << "':\n";
                                                for (CRef(auto) walker : appDescriptors)
                                                {
                                                    std::cout << "\t" << walker->describe() << "\n";
                                                }
                                                do
                                                {
                                                    std::cout << "Values for parameters:\n";
                                                    if (PromptForValues(appDescriptors))
                                                    {
                                                        break;

                                                    }
                                                    std::cout << "A parameter failed to be set.\n";
                                                }
                                                while (true);
                                            }
                                            auto    argArray3{std::make_shared<nImO::Array>()};
                                            auto    handler3{std::make_unique<nImO::StartAppResponseHandler>()};
                                            auto    optionsArray{std::make_shared<nImO::Array>()};
                                            auto    parametersArray{std::make_shared<nImO::Array>()};

                                            for (CRef(auto) option : optionsToApply)
                                            {
                                                optionsArray->addValue(std::make_shared<nImO::String>(option));
                                            }
                                            for (CRef(auto) walker : appDescriptors)
                                            {
                                                parametersArray->addValue(std::make_shared<nImO::String>(walker->getProcessedValue()));
                                            }
                                            argArray3->addValue(std::make_shared<nImO::String>(serviceName));
                                            argArray3->addValue(optionsArray);
                                            argArray3->addValue(parametersArray);
                                            statusWithBool = nImO::SendRequestWithArgumentsAndNonEmptyResponse(ourContext, launcherConnection, handler3.get(),
                                                                                                               argArray3.get(), nImO::kStartAppRequest,
                                                                                                               nImO::kStartAppResponse);
                                            if (! statusWithBool.first)
                                            {
                                                std::cerr << "Problem starting the application '" << serviceName << "' on '" << launcherName << "': " <<
                                                                statusWithBool.second << ".\n";
                                                exitCode = 1;
                                            }
                                        }
                                    }
                                    else
                                    {
                                        std::cerr << "Problem with 'getNodeInformation': " << statusWithInfo.first.second << ".\n";
                                        exitCode = 1;
                                    }
                                }
                            }
                        }
                        else
                        {
                            std::cerr << "Problem getting the run parameters for '" << serviceName << "' from '" << launcherName << "': " <<
                                            statusWithBool.second << ".\n";
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        std::cerr << "Problem getting the run options for '" << serviceName << "' from '" << launcherName << "': " <<
                                        statusWithBool.second << ".\n";
                        exitCode = 1;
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
