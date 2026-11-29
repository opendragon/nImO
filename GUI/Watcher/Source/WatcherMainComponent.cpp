//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherMainComponent.h
//
//  Project:    nImO
//
//  Contains:   The class definition for a GUI component that displays information from nImO.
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

#include "WatcherMainComponent.h"

#include "WatcherFilterComponent.h"

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a GUI component that displays information from #nImO. */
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

WatcherMainComponent::WatcherMainComponent
    (void) :
        inherited{}, _menuBar{std::make_unique<WatcherMenuBar>(this)}, _textArea{new juce::TextEditor}
{
    _textArea->setMultiLine(true, false);
    _textArea->setJustification(juce::Justification::topLeft);
    _textArea->setScrollbarsShown(true);
    _textArea->setPopupMenuEnabled(true);
    _textArea->setColour(juce::TextEditor::backgroundColourId, juce::Colours::ivory);
    _textArea->setColour(juce::TextEditor::textColourId, juce::Colours::black);
    _textArea->setWantsKeyboardFocus(true);
    _textArea->setReadOnly(true);
    addAndMakeVisible(_menuBar.get());
    addAndMakeVisible(_textArea);
}   // WatcherMainComponent::WatcherMainComponent

WatcherMainComponent::~WatcherMainComponent
    (void)
{
}   // WatcherMainComponent::~WatcherMainComponent

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
WatcherMainComponent::addLine
    (const char *   aLine)
{
    bool    okToAdd;

    if (_includeFilterActive)
    {
        okToAdd = std::regex_match(aLine, _includeFilter);
    }
    else
    {
        okToAdd = true;
    }
    if (okToAdd && _excludeFilterActive)
    {
        okToAdd = (! std::regex_match(aLine, _excludeFilter));
    }
    if (okToAdd)
    {
        // first check if aLine can be used.
        const juce::MessageManagerLock  mml{juce::Thread::getCurrentThread()};

        if (mml.lockWasGained())
        {
            _textArea->insertTextAtCaret(aLine);
            _textArea->insertTextAtCaret("\n");
            _textArea->moveCaretToEnd();
        }
    }
}   // WatcherMainComponent::addLine

bool
WatcherMainComponent::checkFilterValidity
    (const juce::String &   toBeChecked,
     const bool             caseInsensitive)
{
    auto    result{false};

    if (toBeChecked.isEmpty())
    {
        result = true;
    }
    else
    {
        std::regex  testPattern;

        try
        {
            auto    flags{std::regex_constants::ECMAScript};

            if (caseInsensitive)
            {
                flags |= std::regex_constants::icase;
            }
            testPattern.assign(toBeChecked.toRawUTF8(), flags);
            result = true;
        }
        catch (...)
        {
            result = false;
        }
    }
    return result;
}   // WatcherMainComponent::checkFilterValidity

void
WatcherMainComponent::clearTextArea
    (void)
{
    _textArea->clear();
}   // WatcherMainComponent::clearTextArea

void
WatcherMainComponent::collectFilter
    (const bool forInclude)
{
    _filterDialogIsOpen = true;
    juce::DialogWindow::LaunchOptions   options;
    auto                                panel{std::make_unique<WatcherFilterComponent>(this, forInclude)};

    panel->setSize(500, 120);
    options.dialogTitle = (forInclude ? "Text inclusion filter" : "Text exclusion filter");
    options.componentToCentreAround = this;
    options.content.setOwned(panel.release());
    options.useNativeTitleBar = false;
    options.resizable = false;
    options.launchAsync();
}   // WatcherMainComponent::collectFilter

void
WatcherMainComponent::doAbout
    (void)
{
    juce::AlertWindow::showAsync(juce::MessageBoxOptions().withIconType(juce::MessageBoxIconType::InfoIcon).
                                 withTitle("Watcher").withMessage("This application displays various nImO messages.").
                                 withButton("OK"), nullptr);
}   // WatcherMainComponent::doAbout

void
WatcherMainComponent::resized
    (void)
{
    _menuBar->setSize(getWidth(), MENU_BAR_HEIGHT_);
    _textArea->setSize(getWidth(), getHeight() - MENU_BAR_HEIGHT_);
    _textArea->setTopLeftPosition(0, MENU_BAR_HEIGHT_);
}   // WatcherMainComponent::resized

void
WatcherMainComponent::setExcludeFilter
    (const juce::String &   newFilter,
     const bool             caseInsensitive)
{
    if (newFilter.isEmpty())
    {
        _rawExcludeFilter.clear();
        _excludeFilterCaseInsensitive = caseInsensitive;
        _excludeFilterActive = false;
    }
    else
    {
        auto    flags{std::regex_constants::ECMAScript};

        if (caseInsensitive)
        {
            flags |= std::regex_constants::icase;
        }
        try
        {
            _excludeFilter.assign(newFilter.toRawUTF8(), flags);
            _rawExcludeFilter = newFilter;
            _excludeFilterCaseInsensitive = caseInsensitive;
            _excludeFilterActive = true;
        }
        catch (...)
        {
        }
    }
}   // WatcherMainComponent::setExcludeFilter

void
WatcherMainComponent::setIncludeFilter
    (const juce::String &   newFilter,
     const bool             caseInsensitive)
{
    if (newFilter.isEmpty())
    {
        _rawIncludeFilter.clear();
        _includeFilterCaseInsensitive = caseInsensitive;
        _includeFilterActive = false;
    }
    else
    {
        auto    flags{std::regex_constants::ECMAScript};

        if (caseInsensitive)
        {
            flags |= std::regex_constants::icase;
        }
        try
        {
            _includeFilter.assign(newFilter.toRawUTF8(), flags);
            _includeFilterActive = true;
            _includeFilterCaseInsensitive = caseInsensitive;
            _rawIncludeFilter = newFilter;
        }
        catch (...)
        {
        }
    }
}   // WatcherMainComponent::setIncludeFilter

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
