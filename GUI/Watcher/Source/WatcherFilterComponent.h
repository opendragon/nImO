//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherFilterComponent.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a GUI component to manage message filters.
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

#if (! defined(WatcherFilterComponent_H_))
# define WatcherFilterComponent_H_   /* Header guard */

# include "MeasurableLabel.h"

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a GUI component to manage message filters. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
class WatcherMainComponent;

/*! @brief A class to provide a GUI component to manage message filters. */
class WatcherFilterComponent final : public juce::Component,
                                    public juce::TextButton::Listener,
                                    public juce::TextEditor::Listener
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = juce::Component;

    public:
        // Public methods.

        /*! @brief The constructor.
         @param[in] owner The owning GUI element.
         @param[in] forInclude @c true if this is an 'include' filter and @c false if this is an 'exclude' filter. */
        WatcherFilterComponent
            (WatcherMainComponent * owner,
             const bool             forInclude);

        /*! @brief The destructor. */
        ~WatcherFilterComponent
            (void)
            override;

        /*! @brief Called when a button in the component has been clicked.
         @param[in] button The button that was clicked. */
        void
        buttonClicked
            (juce::Button * button)
            override;

        /*! @brief Called when the component has been resized. */
        void
        resized
            (void)
            override;

        /*! @brief Called when the 'escape' key has been pressed.
         @param[in/out] editor The text component with the focus. */
        void
        textEditorEscapeKeyPressed
            (juce::TextEditor & editor)
            override;

        /*! @brief Called when the 'return' key has been pressed.
         @param[in/out] editor The text component with the focus. */
        void
        textEditorReturnKeyPressed
            (juce::TextEditor & editor)
            override;

        /*! @brief Called when the contents of a text component has changed.
         @param[in/out] editor The text component with the focus. */
        void
        textEditorTextChanged
            (juce::TextEditor & editor)
            override;

    protected :
        // Protected methods.

    private :
        // Private methods.

        /*! @brief Refresh the state of the buttons of the component. */
        void
        updateButtons
            (void);

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The 'Cancel' button. */
        juce::TextButton    _cancelButton;

        /*! @brief The 'Clear' button. */
        juce::TextButton    _clearButton;

        /*! @brief @c true if this is an 'include' filter and @c false if this is an 'exclude' filter.*/
        bool    _forInclude;

        /*! @brief The 'Ignore case' checkbox. */
        juce::ToggleButton  _ignoreCaseButton;

        /*! @brief The initial state of the 'ignore case' checkbox. */
        bool    _initialIgnoreCase;

        /*! @brief The initial state of the text component. */
        juce::String    _initialFilterValue;

        /*! @brief The 'OK' button. */
        juce::TextButton    _okButton;

        /*! @brief The component that contains this component. */
        WatcherMainComponent * _owner;

        /*! @brief The label for the regular expression component. */
        MeasurableLabel _regExpLabel;

        /*! @brief The regular expression text editor component. */
        juce::TextEditor    _regExpValue;

        /*! @brief The 'Reset' button. */
        juce::TextButton    _resetButton;

        /*! @brief The tooltip window for the component. */
        juce::TooltipWindow _tipWindow;

        /*! @brief @c true if the regular expression component is valid. */
        bool    _valid{false};

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WatcherFilterComponent)

};  // WatcherFilterComponent

#endif // not defined(WatcherFilterComponent_H_)
