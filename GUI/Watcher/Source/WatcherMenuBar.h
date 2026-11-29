//--------------------------------------------------------------------------------------------------
//
//  File:       WatcherMenuBar.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for the menu bar of the Watcher window.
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

#if (! defined(WatcherMenuBar_H_))
# define WatcherMenuBar_H_   /* Header guard */

# include <JuceHeader.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for the menu bar of the Watcher window. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

# define MENU_BAR_HEIGHT_   25

// Forward declarations.
class WatcherMainComponent;

/*! @brief A class to provide values the menu bar of the Watcher window. */
class WatcherMenuBar final : public juce::Component,
                                public juce::MenuBarModel
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief One of the classes that this class is derived from. */
        using inherited1 = juce::Component;

        /*! @brief One of the classes that this class is derived from. */
        using inherited2 = juce::MenuBarModel;

    public:
        // Public methods.

        /*! @brief The constructor.
         @param[in] owner The owning component. */
        WatcherMenuBar
            (WatcherMainComponent * owner);

        /*! @brief The destructor. */
        ~WatcherMenuBar
            (void) = default;

    /*! @brief */
        juce::StringArray
        getMenuBarNames
            (void)
            override;

        /*! @brief Return a top-level menu.
         @param[in] topLevelMenuIndex The index of the top-level menu that is to be returned.
         @param[in] menuName The name of the top-level menu that is to be returned.
         @return A pop-up menu for the given index or name. */
        juce::PopupMenu
        getMenuForIndex
            (const int              topLevelMenuIndex,
             const juce::String &   menuName)
            override;

        /*! @brief Process a menu item.
         @param[in] menuItemID The index of the menu item within the top-level menu that has been selected.
         @param[in] topLevelMenuIndex The index of the top-level menu that has been selected. */
        void
        menuItemSelected
            (const int  menuItemID,
             const int  topLevelMenuIndex)
            override;

        /*! @brief Draw the menu items.
         @param[in/out] graphics The visual area to be drawn in. */
        void
        paint
            (juce::Graphics &   graphics)
            override;

        /*! @brief Called when the menu bar has been resized. */
        void
        resized
            (void)
            override;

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

        /*! @brief The menu bar component. */
        std::unique_ptr<juce::MenuBarComponent>   _menuBar;

        /*! @brief The owning component. */
        WatcherMainComponent *  _owner;

};  // WatcherMenuBar

#endif // not defined(WatcherMenuBar_H_)
