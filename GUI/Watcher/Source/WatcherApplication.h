//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherApplication.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a JUCE application to continuously display information from nImO.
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

#if (! defined(WatcherApplication_H_))
# define WatcherApplication_H_   /* Header guard */

# include <JuceHeader.h>
# include <Contexts/nImOsearchContext.h>
# include <nImOreceiveFromMulticast.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a JUCE application to continuously display information from #nImO. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
class WatcherMainWindow;
class WatcherThread;

/*! @brief A class for a JUCE application to continuously display information from #nImO. */
class WatcherApplication final : public juce::JUCEApplication
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = juce::JUCEApplication;

    public:
        // Public methods.

        /*! @brief The constructor. */
        WatcherApplication
            (void);

        /*! @brief Called when another copy of this application has been started.
         @param[in] commandLine The command line used to invoke the other copy of this application. */
        void
        anotherInstanceStarted
            (const juce::String &   commandLine)
            override;

        /*! @brief Return the application name.
         @return The application name. */
        const juce::String
        getApplicationName
            (void)
            override;

        /*! @brief Return the application version.
         @return The application version. */
        const juce::String
        getApplicationVersion
            (void)
            override;

        /*! @brief Set up the internal state of this application.
         @param[in] commandLine The command line used to invoke this application. */
        void
        initialise
            (const juce::String &   commandLine)
            override;

        /*! @brief Return @c true if more than one copy of this application can run simultaneously.
         @return @c true if more than one copy of this application can be run. */
        bool
        moreThanOneInstanceAllowed
            (void)
            override;

        /*! @brief Perform any necessary cleanup operations when this application quits. */
        void
        shutdown
            (void)
            override;

        /*! @brief The system-standard request to quit this application has been received. */
        void
        systemRequestedQuit
            (void)
            override;

    private :
        // Private methods.

        /*! @brief Clean up any asynchronous activities that is still active. */
        void
        stopActivity
            (void);

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The receiver for log messages. */
        std::shared_ptr<nImO::ReceiveFromMulticast> _logReceiver;

        /*! @brief The main window of this application. */
        std::unique_ptr<WatcherMainWindow> _mainWindow;

        /*! @brief The receiver for Registry search messages. */
        std::shared_ptr<nImO::ReceiveFromMulticast> _registrySearchReceiver;

        /*! @brief THe context that manages asynchronous activities. */
        std::shared_ptr<nImO::SearchContext> _searchContext;

        /*! @brief The receiver for status messages. */
        std::shared_ptr<nImO::ReceiveFromMulticast> _statusReceiver;

        /*! @brief The thread that handles received messages. */
        std::unique_ptr<WatcherThread>  _watcherThread;

};  // WatcherApplication

/*! @brief The shared queue for incoming messages. */
extern nImO::ReceiveQueue   gReceiveQueue;

#endif // not defined(WatcherApplication_H_)
