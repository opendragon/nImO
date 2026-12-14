//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/Launcher/nImOlauncherContext.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for the nImO Launcher execution context.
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
//  Created:    2024-01-15
//
//--------------------------------------------------------------------------------------------------

#include <Launcher/nImOlauncherContext.h>

#include <Launcher/CommandHandlers/nImOgetRunOptionsForAppCommandHandler.h>
#include <Launcher/CommandHandlers/nImOgetRunParamsForAppCommandHandler.h>
#include <Launcher/CommandHandlers/nImOstartAppCommandHandler.h>
#include <nImOlauncherCommands.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for the %nImO Launcher execution context. */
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

nImO::LauncherContext::LauncherContext
    (const int          argc,
     Handle(char)       argv,
     CRef(std::string)  tagForLogging,
     const bool         logging,
     CRef(std::string)  nodeName) :
        inherited{argc, argv, tagForLogging, logging, true, nodeName}
{
    ODL_ENTER(); //####
    ODL_S2s(tagForLogging, nodeName); //####
    ODL_B1(logging); //####
    try
    {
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
} // nImO::LauncherContext::LauncherContext

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)

void
nImO::AddLauncherHandlers
    (SpLauncherContext      context,
     const bool             dontWait,
     Ptr(CallbackWithVoid)  stopCallback)
{
    ODL_ENTER(); //####
    ODL_P2(context.get(), stopCallback); //####
    ODL_B1(dontWait); //####
    // Note that we have to add our handlers first, since adding the standard handlers initiates an acceptor.
    if (context)
    {
        bool    goAhead{true};
        auto    newHandler1{std::make_shared<GetRunOptionsForAppCommandHandler>(context)};

        ODL_P1(newHandler1.get()); //####
        if (! context->addHandler(kGetRunOptionsForAppRequest, newHandler1))
        {
            goAhead = false;
        }
        if (goAhead)
        {
            auto    newHandler2{std::make_shared<GetRunParamsForAppCommandHandler>(context)};

            ODL_P1(newHandler2.get()); //####
            if (! context->addHandler(kGetRunParamsForAppRequest, newHandler2))
            {
                goAhead = false;
            }
        }
        if (goAhead)
        {
            auto    newHandler3{std::make_shared<StartAppCommandHandler>(context)};

            ODL_P1(newHandler3.get()); //####
            if (! context->addHandler(kStartAppRequest, newHandler3))
            {
                goAhead = false;
            }
        }
        if (goAhead)
        {
            ServiceContext::addStandardHandlers(context, dontWait, stopCallback);
        }
    }
    ODL_EXIT(); //####
} // nImO::AddLauncherHandlers
