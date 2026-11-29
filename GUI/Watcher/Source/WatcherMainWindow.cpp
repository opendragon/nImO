//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherMainWindow.h
//
//  Project:    nImO
//
//  Contains:   The class definition for a GUI window to continuously display information from nImO.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2026 by OpenDragon.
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
//  Created:    2026-11-29
//
//--------------------------------------------------------------------------------------------------

#include <JuceHeader.h>

#include "WatcherMainWindow.h"
#include "WatcherMainComponent.h"

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a GUI window to continuously display information from #nImO. */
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

WatcherMainWindow::WatcherMainWindow
    (const juce::String &   name) :
        inherited{name, juce::Desktop::getInstance().getDefaultLookAndFeel().findColour(inherited::backgroundColourId), inherited::allButtons},
        _theMainComponent{new WatcherMainComponent}
{
    auto    mainDisplay{getParentMonitorArea()};
    auto    height{mainDisplay.getHeight()};
    auto    width{mainDisplay.getWidth()};
    auto    minHeight{height / 8};
    auto    minWidth{width / 8};
    auto    initialHeight{minHeight};
    auto    initialWidth{minWidth};

    setUsingNativeTitleBar(true);
    setContentOwned(_theMainComponent, true);
    setResizable(true, true);
    setResizeLimits(minWidth, minHeight, width, height);
    centreWithSize(initialWidth, initialHeight);
    setDropShadowEnabled(true);
    setVisible(true);
}   // WatcherMainWindow::WatcherMainWindow

WatcherMainWindow::~WatcherMainWindow
    (void)
{
}   // WatcherMainWindow::~WatcherMainWindow

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
WatcherMainWindow::addLine
    (const char *   aLine)
{
    _theMainComponent->addLine(aLine);
}   // WatcherMainWindow::addLine

void
WatcherMainWindow::closeButtonPressed
    (void)
{
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
}   // WatcherMainWindow::closeButtonPressed

bool
WatcherMainWindow::getEnableTracking
    (void)
    const
{
    return _theMainComponent->getEnableTracking();
}   // WatcherMainWindow::getEnableTracking

bool
WatcherMainWindow::getWatchForLogMessages
    (void)
    const
{
    return _theMainComponent->getWatchForLogMessages();
}   // WatcherMainWindow::getWatchForLogMessages

bool
WatcherMainWindow::getWatchForRegistrySearchMessages
    (void)
    const
{
    return _theMainComponent->getWatchForRegistrySearchMessages();
}   // WatcherMainWindow::getWatchForRegistrySearchMessages

bool
WatcherMainWindow::getWatchForStatusMessages
    (void)
    const
{
    return _theMainComponent->getWatchForStatusMessages();
}   // WatcherMainWindow::getWatchForStatusMessages

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
