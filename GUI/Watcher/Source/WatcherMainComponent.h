//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherMainComponent.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a GUI component that displays information from nImO.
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

#if (! defined(WatcherMainComponent_H_))
# define WatcherMainComponent_H_   /* Header guard */

# include <JuceHeader.h>
# include <regex>
# include "WatcherMenuBar.h"

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a GUI component that displays information from #nImO. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

/*! @brief A class to provide a GUI component that displays information from #nImO. */
class WatcherMainComponent final : public juce::Component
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

        /*! @brief The constructor. */
        WatcherMainComponent
            (void);

        /*! @brief The destructor. */
        ~WatcherMainComponent
            (void)
            override;

        /*! @brief Add a line of text to the text area.
         @param[in] aLine The text to add. */
        void
        addLine
            (const char *   aLine);

        /*! @brief Check if a text string is a valid regular expression.
         @param[in] toBeChecked The string to be validated.
         @param[in] caseInsensitive @c true if the regular expression is case-insensitive.
         @return @c true if the string is a valid regular expression. */
        bool
        checkFilterValidity
            (const juce::String &   toBeChecked,
             const bool             caseInsensitive);

        /*! @brief Marks the filter dialog as closed. */
        void
        clearFilterDialogIsOpen
            (void)
        {
            _filterDialogIsOpen = false;
        }

        /*! @brief Clear the text area. */
        void
        clearTextArea
            (void);

        /*! @brief Open a dlalog window to edit a regular expression filter.
         @param[in] forInclude @c true if the filter being edited is an 'include' filter and @c false if it is an 'exclude' filter. */
        void
        collectFilter
            (const bool forInclude);

        /*! @brief Display an 'about' description. */
        void
        doAbout
            (void);

        /*! @brief Return whether tracking is enabled.
         @return @c true if message tracking is enabled and @c false if message tracking is disabled. */
        bool
        getEnableTracking
            (void)
            const
        {
            return _enableTracking;
        }

        /*! @brief Return whether the regular expression dialog window is open.
         @return @c true if the regular expression dialog window is open. */
        bool
        getFilterDialogIsOpen
            (void)
        {
            return _filterDialogIsOpen;
        }

        /*! @brief Return the regular expression 'exclude' filter as a string.
         @param[out] ignoreCase @c true if the regular expression is case-insensitive.
         @return The regular expression 'exclude' filter. */
        const juce::String
        getRawExcludeFilter
            (bool & ignoreCase)
        {
            ignoreCase = _excludeFilterCaseInsensitive;
            return _rawExcludeFilter;
        }

        /*! @brief Return the regular expression 'include' filter as a string.
         @param[out] ignoreCase @c true if the regular expression is case-insensitive.
         @return The regular expression 'include' filter. */
        const juce::String
        getRawIncludeFilter
            (bool & ignoreCase)
        {
            ignoreCase = _includeFilterCaseInsensitive;
            return _rawIncludeFilter;
        }

        /*! @brief Return @c true if log messages are being tracked.
         @return @c true if log messages are being tracked. */
        bool
        getWatchForLogMessages
            (void)
            const
        {
            return _watchForLogMessages;
        }

        /*! @brief Return @c true if Registry search messages are being tracked.
         @return @c true if Registry search messages are being tracked. */
        bool
        getWatchForRegistrySearchMessages
            (void)
            const
        {
            return _watchForRegistrySearchMessages;
        }

        /*! @brief Return @c true if status messages are being tracked.
         @return @c true if status messages are being tracked. */
        bool
        getWatchForStatusMessages
            (void)
            const
        {
            return _watchForStatusMessages;
        }

        /*! @brief Called when the component has been resized. */
        void
        resized
            (void)
            override;

        /*! @brief Set the whether tracking is enabled.
         @param[in] newValue  @c true if message tracking is enabled and @c false if message tracking is disabled. */
        void
        setEnableTracking
            (const bool newValue)
        {
            _enableTracking = newValue;
        }

        /*! @brief Set the regular expression 'exclude' filter.
         @param[in] newFilter The regular expression 'exclude' filter.
         @param[in] caseInsensitive @c true if the regular expression is case-insensitive. */
        void
        setExcludeFilter
            (const juce::String &   newFilter,
             const bool             caseInsensitive);

        /*! @brief Set the regular expression 'include' filter.
         @param[in] newFilter The regular expression 'include' filter.
         @param[in] caseInsensitive @c true if the regular expression is case-insensitive. */
        void
        setIncludeFilter
            (const juce::String &   newFilter,
             const bool             caseInsensitive);

        /*! @brief Set if log messages are tracked.
         @param[in] newValue  @c true if log messages are tracked. */
        void
        setWatchForLogMessages
            (const bool newValue)
        {
            _watchForLogMessages = newValue;
        }

        /*! @brief Set if Registry search messages are tracked.
         @param[in] newValue  @c true if Registry search messages are tracked. */
        void
        setWatchForRegistrySearchMessages
            (const bool newValue)
        {
            _watchForRegistrySearchMessages = newValue;
        }

        /*! @brief Set if status messages are tracked.
         @param[in] newValue  @c true if status messages are tracked. */
        void
        setWatchForStatusMessages
            (const bool newValue)
        {
            _watchForStatusMessages = newValue;
        }

    protected :
        // Protected methods.

    private :
        // Private methods.

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief @c true if tracking is enabled. */
        std::atomic<bool>   _enableTracking{true};

        /*! @brief The 'exclude' regular expression. */
        std::regex  _excludeFilter;

        /*! @brief @c true if the 'exclude' filter is active. */
        std::atomic<bool>   _excludeFilterActive{false};

        /*! @brief @c true if the 'exclude' filter is case-insensitive. */
        std::atomic<bool>   _excludeFilterCaseInsensitive{false};

        /*! @brief @c true if the regular expression dialog window is open. */
        bool    _filterDialogIsOpen{false};

        /*! @brief The 'include' regular expression. */
        std::regex  _includeFilter;

        /*! @brief @c true if the 'include' filter is active. */
        std::atomic<bool>   _includeFilterActive{false};

        /*! @brief @c true if the 'include' filter is case-insensitive. */
        std::atomic<bool>   _includeFilterCaseInsensitive{false};

        /*! @brief The menu bar for the component. */
        std::unique_ptr<WatcherMenuBar> _menuBar;

        /*! @brief The 'exclude' regular expression as a string. */
        juce::String    _rawExcludeFilter;

        /*! @brief The 'include' regular expression as a string. */
        juce::String    _rawIncludeFilter;

        /*! @brief The collected messages. */
        juce::TextEditor *  _textArea;

        /*! @brief @c true if tracking of log messages is enabled. */
        std::atomic<bool>   _watchForLogMessages{true};

        /*! @brief @c true if tracking of Registry search messages is enabled. */
        std::atomic<bool>   _watchForRegistrySearchMessages{true};

        /*! @brief @c true if tracking of status messages is enabled. */
        std::atomic<bool>   _watchForStatusMessages{true};

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WatcherMainComponent)

};  // WatcherMainComponent

#endif // not defined(WatcherMainComponent_H_)
