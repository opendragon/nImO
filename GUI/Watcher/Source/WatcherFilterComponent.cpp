//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherFilterComponent.h
//
//  Project:    nImO
//
//  Contains:   The class definition for a GUI component to manage message filters.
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

#include "WatcherFilterComponent.h"

#include <nImOcommon.h>
#include "WatcherMainComponent.h"

//#include <odlEnable.h>
#include <odlInclude.h>

#define BUTTON_HEIGHT_  25

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a GUI component to manage message filters. */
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

WatcherFilterComponent::WatcherFilterComponent
    (WatcherMainComponent * owner,
     const bool             forInclude) :
        inherited{}, _cancelButton{"Cancel", "Cancel any edits"}, _clearButton{"Clear", "Clear the edit field"},
        _forInclude{forInclude}, _ignoreCaseButton{"Ignore case"}, _okButton{"OK", "Save the changes"},
        _owner{owner}, _regExpLabel{"RegLabel", "Regular Expression:"}, _regExpValue{"RegValue"},
        _resetButton{"Reset", "Undo the changes"}, _tipWindow{this}
{
    _cancelButton.addListener(this);
    _cancelButton.changeWidthToFitText(BUTTON_HEIGHT_);
    _cancelButton.setTooltip("Stop editing the regular expression and return");
    _clearButton.addListener(this);
    _clearButton.changeWidthToFitText(BUTTON_HEIGHT_);
    _clearButton.setTooltip("Clear the regular expression");
    _ignoreCaseButton.setTooltip("Ignore the case of the regular expression");
    _ignoreCaseButton.setColour(juce::ToggleButton::textColourId, juce::Colours::black);
    _ignoreCaseButton.setColour(juce::ToggleButton::tickColourId, juce::Colours::black);
    _ignoreCaseButton.setColour(juce::ToggleButton::tickDisabledColourId, juce::Colours::black);
    _okButton.addListener(this);
    _okButton.changeWidthToFitText(BUTTON_HEIGHT_);
    _okButton.setTooltip("Save the changes to the regular expression and return");
    _regExpLabel.setColour(juce::Label::textColourId, juce::Colours::black);
    _regExpLabel.setEditable(false);
    _regExpValue.addListener(this);
    _regExpValue.setWantsKeyboardFocus(true);
    _regExpValue.setMultiLine(false, false);
    _regExpValue.setEscapeAndReturnKeysConsumed(true);
    _regExpValue.setTooltip("The regular expression being edited");
    _resetButton.addListener(this);
    _resetButton.changeWidthToFitText(BUTTON_HEIGHT_);
    _resetButton.setTooltip("Restore the initial value of the regular expression");
    addAndMakeVisible(&_cancelButton);
    addAndMakeVisible(&_clearButton);
    addAndMakeVisible(&_ignoreCaseButton);
    addAndMakeVisible(&_okButton);
    addAndMakeVisible(&_regExpLabel);
    addAndMakeVisible(&_regExpValue);
    addAndMakeVisible(&_resetButton);
    if (_forInclude)
    {
        _initialFilterValue = _owner->getRawIncludeFilter(_initialIgnoreCase);
        _ignoreCaseButton.setToggleState(_initialIgnoreCase, juce::NotificationType::dontSendNotification);
    }
    else
    {
        _initialFilterValue = _owner->getRawExcludeFilter(_initialIgnoreCase);
        _ignoreCaseButton.setToggleState(_initialIgnoreCase, juce::NotificationType::dontSendNotification);
    }
    _regExpValue.setText(_initialFilterValue, false);
    juce::Timer::callAfterDelay(300,
                                [this]
                                {
                                    _regExpValue.grabKeyboardFocus();
                                });
    updateButtons();
}   // WatcherFilterComponent::WatcherFilterComponent

WatcherFilterComponent::~WatcherFilterComponent
    (void)
{
    _owner->clearFilterDialogIsOpen();
}   // WatcherFilterComponent::~WatcherFilterComponent

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
WatcherFilterComponent::buttonClicked
    (juce::Button * button)
{
    auto    containingDialog{reinterpret_cast<juce::DialogWindow *>(getTopLevelComponent())};

    if (&_okButton == button)
    {
        if (nullptr != containingDialog)
        {
            if (_forInclude)
            {
                _owner->setIncludeFilter(_regExpValue.getText(), _ignoreCaseButton.getToggleState());
            }
            else
            {
                _owner->setExcludeFilter(_regExpValue.getText(), _ignoreCaseButton.getToggleState());
            }
            containingDialog->exitModalState();
        }
    }
    else
    {
        if (&_cancelButton == button)
        {
            if (nullptr != containingDialog)
            {
                containingDialog->exitModalState();
            }
        }
        else
        {
            if (&_resetButton == button)
            {
                _regExpValue.setText(_initialFilterValue, false);
                _ignoreCaseButton.setToggleState(_initialIgnoreCase, juce::NotificationType::dontSendNotification);
                _regExpValue.grabKeyboardFocus();
                updateButtons();
            }
            else
            {
                if (&_clearButton == button)
                {
                    _regExpValue.clear();
                    _ignoreCaseButton.setToggleState(false, juce::NotificationType::dontSendNotification);
                    _regExpValue.grabKeyboardFocus();
                    updateButtons();
                }
            }
        }
    }
}   // WatcherFilterComponent::buttonClicked

void
WatcherFilterComponent::resized
    (void)
{
    auto    cancelWidth{_cancelButton.getWidth()};
    auto    clearWidth{_clearButton.getWidth()};
    auto    okWidth{_okButton.getWidth()};
    auto    resetWidth{_resetButton.getWidth()};
    auto    remainingWidth{getWidth() - (cancelWidth + clearWidth + okWidth + resetWidth)};
    auto    horizGap{remainingWidth / 5};
    auto    vertGap{10};
    auto    margin{10};
    auto    topMargin{15};
    auto    labelWidth{_regExpLabel.getTextWidth()};
    auto    valueWidth{getWidth() - (labelWidth + (4 * margin))};

    _regExpLabel.setBounds(margin, topMargin, labelWidth, BUTTON_HEIGHT_);
    _regExpValue.setBounds(_regExpLabel.getRight() + margin, topMargin, valueWidth, BUTTON_HEIGHT_);
    _ignoreCaseButton.setBounds(_regExpValue.getX(), _regExpLabel.getBottom() + vertGap, valueWidth, BUTTON_HEIGHT_);
    _okButton.setTopLeftPosition(horizGap, _ignoreCaseButton.getBottom() + vertGap);
    _clearButton.setTopLeftPosition(_okButton.getRight() + horizGap, _okButton.getY());
    _resetButton.setTopLeftPosition(_clearButton.getRight() + horizGap, _okButton.getY());
    _cancelButton.setTopLeftPosition(_resetButton.getRight() + horizGap, _okButton.getY());
}   // WatcherFilterComponent::resized

void
WatcherFilterComponent::textEditorEscapeKeyPressed
    (juce::TextEditor & editor)
{
    NIMO_UNUSED_VAR_(editor);
    auto    containingDialog{reinterpret_cast<juce::DialogWindow *>(getTopLevelComponent())};

    if (nullptr != containingDialog)
    {
        containingDialog->exitModalState();
    }
}   // WatcherFilterComponent::textEditorEscapeKeyPressed

void
WatcherFilterComponent::textEditorReturnKeyPressed
    (juce::TextEditor & editor)
{
    NIMO_UNUSED_VAR_(editor);
    auto    containingDialog{reinterpret_cast<juce::DialogWindow *>(getTopLevelComponent())};

    if (nullptr != containingDialog)
    {
        if (_valid)
        {
            if (_forInclude)
            {
                _owner->setIncludeFilter(_regExpValue.getText(), _ignoreCaseButton.getToggleState());
            }
            else
            {
                _owner->setExcludeFilter(_regExpValue.getText(), _ignoreCaseButton.getToggleState());
            }
            containingDialog->exitModalState();
        }
    }
}   // WatcherFilterComponent::textEditorReturnKeyPressed

void
WatcherFilterComponent::textEditorTextChanged
    (juce::TextEditor & editor)
{
    NIMO_UNUSED_VAR_(editor);
    updateButtons();
}   // WatcherFilterComponent::textEditorTextChanged

void
WatcherFilterComponent::updateButtons
    (void)
{
    _valid = _owner->checkFilterValidity(_regExpValue.getText(), _ignoreCaseButton.getToggleState());
    _clearButton.setEnabled(! _regExpValue.isEmpty());
    _okButton.setEnabled(_valid);
    _resetButton.setEnabled(! _initialFilterValue.isEmpty());
}   // WatcherFilterComponent::updateButtons

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
