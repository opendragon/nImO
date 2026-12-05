//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/Contexts/nImOrecordHandler.h
//
//  Project:    nImO
//
//  Contains:   The class definition for objects that process mDNS records.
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
//  Created:    2026-12-05
//
//--------------------------------------------------------------------------------------------------

#if (! defined(nImOrecordHandler_H_))
# define nImOrecordHandler_H_ /* Header guard */

//# include <Contexts/nImOsearchContext.h>
//# include <nImOreceiveQueue.h>
# include <nImOcommon.h>

# if MAC_OR_LINUX_OR_BSD_
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wunused-function"
# endif // MAC_OR_LINUX_OR_BSD_
# include <mdns.hpp>
# if MAC_OR_LINUX_OR_BSD_
#  pragma GCC diagnostic pop
# endif // MAC_OR_LINUX_OR_BSD_

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for objects that process mDNS records. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

namespace nImO
{
    // Forward references
    class SearchContext;

    /*! @brief A class to process mDNS records. */
    class RecordHandler
    {
        public :
            // Public type definitions.

        protected :
            // Protected type definitions.

        private :
            // Private type definitions.

        public :
            // Public methods.

            /*! @brief The constructor.
             @param[in] owner The owning context. */
            explicit RecordHandler
                (Ref(SearchContext) owner);

            /* @brief Extract the first part of a dot-delimited string.
             @param[in] inString The string to be processed.
             @return The first segment of the input string, up to but not including the separating period character. */
            static std::string
            firstPartOfPath
                (CRef(std::string)  inString);

            /* @brief Handle the situation when the Registry quits before data is collected. */
            void
            markDone
                (void);

            /* @brief Handle an A record.
             @param[in] entryData The name of the server.
             @param[in] aData The IPv4 address of the server. */
            void
            processAData
                (CRef(mDNS::string_t)   entryData,
                 CRef(mDNS::string_t)   aData)
                const;

            /* @brief Handle an AAAA record.
             @param[in] entryData The name of the server.
             @param[in] aaaaData The IPv6 address of the server. */
            void
            processAaaaData
                (CRef(mDNS::string_t)   entryData,
                 CRef(mDNS::string_t)   aaaaData)
                const;

            /* @brief Handle a PTR record.
             @param[in] entryData The name of the server.
             @param[in] entry The kind of PTR record.
             @param[in] ptrData The associated data for the PTR record. */
            void
            processPtrData
                (CRef(mDNS::string_t)       entryData,
                 const mDNS::entry_type_t   entry,
                 CRef(mDNS::string_t)       ptrData);

            /* @brief Handle an SRV record.
             @param[in] port The IP port for the Registry. */
            void
            processSrvData
                (const int  port);

            /* @brief Handle a TXT record.
             @param[in] keyData The key for the TXT record.
             @param[in] valueData The value associated with the key. */
            void
            processTxtData
                (CRef(mDNS::string_t)   keyData,
                 CRef(mDNS::string_t)   valueData);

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

            /*! @brief The owning context. */
            Ref(SearchContext)  _owner;

            /*! @brief @c true if this record is to be processed. */
            bool    _processing;

    }; // RecordHandler

} // nImO

#endif // not defined(nImOrecordHandler_H_)
