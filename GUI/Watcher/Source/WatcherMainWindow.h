//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherMainWindow.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a GUI window to continuously display information from nImO.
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

#if (! defined(WatcherMainWindow_H_))
# define WatcherMainWindow_H_   /* Header guard */

# include <JuceHeader.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a GUI window to continuously display information from #nImO. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
class WatcherMainComponent;

/*! @brief A class to provide a GUI window to continuously display information from #nImO. */
class WatcherMainWindow final : public juce::DocumentWindow
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = juce::DocumentWindow;

    public:
        // Public methods.

        /*! @brief The constructor.
         @param[in] name The name of the window. */
        WatcherMainWindow
            (const juce::String &   name);

        /*! @brief The destructor. */
        ~WatcherMainWindow
            (void)
            override;

        /*! @brief Add a line of text to the window.
         @param[in] aLine The text to add. */
        void
        addLine
            (const char *   aLine);

        /*! @brief The 'close' button has been pressed. */
        void
        closeButtonPressed
            (void)
            override;

        /*! @brief Return whether tracking is enabled.
         @return @c true if message tracking is enabled and @c false if message tracking is disabled. */
        bool
        getEnableTracking
            (void)
            const;

        /*! @brief Return @c true if log messages are being tracked.
         @return @c true if log messages are being tracked. */
        bool
        getWatchForLogMessages
            (void)
            const;

        /*! @brief Return @c true if Registry search messages are being tracked.
         @return @c true if Registry search messages are being tracked. */
        bool
        getWatchForRegistrySearchMessages
            (void)
            const;

        /*! @brief Return @c true if status messages are being tracked.
         @return @c true if status messages are being tracked. */
        bool
        getWatchForStatusMessages
            (void)
            const;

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

        /*! @brief The main component of the window. */
        WatcherMainComponent *  _theMainComponent;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WatcherMainWindow)

};  // WatcherMainWindow

#endif // not defined(WatcherMainWindow_H_)
