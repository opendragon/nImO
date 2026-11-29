//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherMenuBar.h
//
//  Project:    nImO
//
//  Contains:   The class definition for the menu bar of the Watcher window.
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

#include "WatcherMenuBar.h"
#include "WatcherApplication.h"
#include "WatcherMainComponent.h"

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for the menu bar of the Watcher window. */
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Namespace references
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Private structures, constants and variables
#endif // defined(__APPLE__)

enum E_TopLevelMenuItems
{
    kTopLevelMenuItemFile,
    kTopLevelMenuItemOptions
};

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

WatcherMenuBar::WatcherMenuBar
    (WatcherMainComponent * owner) :
        inherited1{"WatcherMenuBar"}, inherited2{}, _menuBar{new MenuBarComponent{this}}, _owner{owner}
{
    addAndMakeVisible(_menuBar.get());
}   // WatcherMenuBar::WatcherMenuBar

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

juce::StringArray
WatcherMenuBar::getMenuBarNames
    (void)
{
    return { "File", "Options" };
}   // WatcherMenuBar::getMenuBarNames

juce::PopupMenu
WatcherMenuBar::getMenuForIndex
    (const int              topLevelMenuIndex,
     const juce::String &   menuName)
{
    NIMO_UNUSED_VAR_(menuName);
    auto                    menu{juce::PopupMenu()};
    juce::PopupMenu::Item   anItem;

    switch (topLevelMenuIndex)
    {
        case kTopLevelMenuItemFile :
            menu.addItem("About", true, false,
                         [this]
                         (void)
                            {
                                _owner->doAbout();
                            });
            menu.addItem("Quit", true, false,
                         []
                         (void)
                            {
                                reinterpret_cast<WatcherApplication *>(JUCEApplication::getInstance())->systemRequestedQuit();
                            });
            break;

        case kTopLevelMenuItemOptions :
            menu.addItem(_owner->getEnableTracking() ? "Disable tracking" : "Enable tracking", true, false,
                         [this]
                         (void)
                            {
                                _owner->setEnableTracking(! _owner->getEnableTracking());
                            });
            menu.addItem("Watch for log messages", true, _owner->getWatchForLogMessages(),
                         [this]
                         (void)
                            {
                                _owner->setWatchForLogMessages(! _owner->getWatchForLogMessages());
                            });
            menu.addItem("Watch for Registry search messages", true, _owner->getWatchForRegistrySearchMessages(),
                         [this]
                         (void)
                            {
                                _owner->setWatchForRegistrySearchMessages(! _owner->getWatchForRegistrySearchMessages());
                            });
            menu.addItem("Watch for status messages", true, _owner->getWatchForStatusMessages(),
                         [this]
                         (void)
                            {
                                _owner->setWatchForStatusMessages(! _owner->getWatchForStatusMessages());
                            });
            menu.addSeparator();
            menu.addItem("Exclude filter ...", ! _owner->getFilterDialogIsOpen(), false,
                         [this]
                         (void)
                            {
                                _owner->collectFilter(false);
                            });
            menu.addItem("Include filter ...", ! _owner->getFilterDialogIsOpen(), false,
                         [this]
                         (void)
                            {
                                _owner->collectFilter(true);
                            });
            menu.addSeparator();
            menu.addItem("Clear text area", true, false,
                         [this]
                         (void)
                            {
                                _owner->clearTextArea();
                            });
            break;

        default :
            break;

    }
    return menu;
}   // WatcherMenuBar::getMenuForIndex

void
WatcherMenuBar::menuItemSelected
    (const int  menuItemID,
     const int  topLevelMenuIndex)
{
    NIMO_UNUSED_VAR_(menuItemID);
    NIMO_UNUSED_VAR_(topLevelMenuIndex);
    // Do nothing - the associated actions will do the work.
}   // WatcherMenuBar::menuItemSelected

void
WatcherMenuBar::paint
    (juce::Graphics &   graphics)
{
    graphics.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}   // WatcherMenuBar::paint

void
WatcherMenuBar::resized
    (void)
{
    _menuBar->setBounds(0, 0, getWidth(), MENU_BAR_HEIGHT_);
}   // WatcherMenuBar::resized

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
