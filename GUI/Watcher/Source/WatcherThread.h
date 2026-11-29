//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherThread.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a thread to transfer information from nImO to a window.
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

#if (! defined(WatcherThread_H_))
# define WatcherThread_H_ /* Header guard */

# include <JuceHeader.h>
# include <nImOreceiveQueue.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a thread to transfer information from #nImO to a window. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
class WatcherMainWindow;

/*! @brief A class to monitor the receive queue for the application. */
class WatcherThread final : public juce::Thread
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = juce::Thread;

    public :
        // Public methods.

        /*! @brief The constructor.
         @param[in] name The name of the thread.
         @param[in] theQueue The queue to hold messages received by this thread.
         @param[in] theWindow The window where the messages are to be displayed. */
        WatcherThread
            (const juce::String &   name,
             nImO::ReceiveQueue &   theQueue,
             WatcherMainWindow *    theWindow);

        /*! @brief The destructor. */
        ~WatcherThread
            (void)
            override;

    protected :
        // Protected methods.

        /*! @brief The run loop for the thread. */
        void
        run
            (void)
            override;

    private :
        // Private methods.

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The sequence of received messages. */
        nImO::ReceiveQueue &    _receiveQueue;

        /*! @brief The window where the messages will be displayed. */
        WatcherMainWindow * _theWindow;

};

/*! @brief Set to @c true to cause the watch thread to terminate. */
extern std::atomic<bool>    gWatcherThreadStop;

#endif // not defined(nImOWatcherThread_H_)
