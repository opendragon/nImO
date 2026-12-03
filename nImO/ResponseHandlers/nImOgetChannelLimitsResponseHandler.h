//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/ResponseHandlers/nImOgetChannelLimitsResponseHandler.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a functor used with the nImO request/response mechanism.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2024 by OpenDragon.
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
//  Created:    2024-02-04
//
//--------------------------------------------------------------------------------------------------

#if (! defined(nImOgetChannelLimitsResponseHandler_H_))
# define nImOgetChannelLimitsResponseHandler_H_ /* Header guard */

# include <ResponseHandlers/nImOresponseHandler.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a functor used with the %nImO request/response mechanism. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

namespace nImO
{
    /*! @brief A class to provide a functor used with the %nImO request/response mechanism. */
    class GetChannelLimitsResponseHandler final : public ResponseHandler
    {

        public :
            // Public type definitions.

        protected :
            // Protected type definitions.

        private :
            // Private type definitions.

            /*! @brief The class that this class is derived from. */
            using inherited = nImO::ResponseHandler;

        public :
            // Public methods.

            /*! @brief The constructor. */
            GetChannelLimitsResponseHandler
                (void);

            /*! @brief Handle the response, returning @c true if successful.
             @param[in] stuff The data included in the response.
             @return @c true if the response was correctly structured. */
            bool
            doIt
                (CRef(Array)    stuff)
                override;

            /*! @brief Return the received values.
             @param[out] maxInputChannels The maximum number of allowed input channels, @c -1 if unrestricted.
             @param[out] maxOutputChannels The maximum number of allowed output channels, @c -1 if unrestricted. */
            inline void
            result
                (Ref(int64_t)   maxInputChannels,
                 Ref(int64_t)   maxOutputChannels)
                const
            {
                maxInputChannels = _maxInputChannels;
                maxOutputChannels = _maxOutputChannels;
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

        /*! @brief The received value for the maximum number of input channels allowed. */
        int64_t _maxInputChannels{0};

        /*! @brief The received value for the maximum number of output channels allowed. */
        int64_t _maxOutputChannels{0};

    }; // GetChannelLimitsResponseHandler

} // nImO

#endif // not defined(nImOgetChannelLimitsResponseHandler_H_)
