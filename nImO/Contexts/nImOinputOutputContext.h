//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/Contexts/nImOinputOutputContext.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for the nImO 'inputOutput' execution context.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2023 by OpenDragon.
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
//  Created:    2023-04-12
//
//--------------------------------------------------------------------------------------------------

#if (! defined(nImOinputOutputContext_H_))
# define nImOinputOutputContext_H_ /* Header guard */

# include <Contexts/nImOserviceContext.h>

# include <nImOinChannel.h>
# include <nImOoutChannel.h>
# include <nImOreceiveQueue.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for the 'inputOutput' %nImO execution context. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

namespace nImO
{
    class RegistryProxy;    // needed due to circular references.

    /*! @brief The behaviour to use when handling missing input connections. */
    enum class MissingModeType
    {
        /*! @brief The behaviour with disconnected input channels is unknown. */
        kUnknown,

        /*! @brief Only active input channels are involved in generating output messages. */
        kIgnore,

        /*! @brief The last value on a disconnected input channel is used; the initial state is like kIgnore. */
        kRetain

    }; // MissingModeType

    /*! @brief A holder for a shared pointer to an input channel. */
    using SpInChannel = std::shared_ptr<InChannel>;

    /*! @brief A holder for a shared pointer to an output channel. */
    using SpOutChannel = std::shared_ptr<OutChannel>;

    /*! @brief An array of output channels. */
    using OutChannelVector = std::vector<SpOutChannel>;

    /*! @brief A class to provide support for an 'inputOutput' application. */
    class InputOutputContext : public ServiceContext
    {

        public :
            // Public type definitions.

        protected :
            // Protected type definitions.

            /*! @brief A map of input channels. */
            using InChannelMap = std::map<std::string, SpInChannel>;

            /*! @brief A map of input channels. */
            using OutChannelMap = std::map<std::string, SpOutChannel>;

        private :
            // Private type definitions.

            /*! @brief A vector of input channels. */
            using InChannelVector = std::vector<SpInChannel>;

            /*! @brief A vector of input channels. */
            using OutChannelVector = std::vector<SpOutChannel>;

            /*! @brief The class that this class is derived from. */
            using inherited = ServiceContext;

        public :
            // Public methods.

            /*! @brief Add an input channel.
             @param[in] path The path for the channel.
             @return @c true if a channel was created and added. */
            bool
            addInputChannel
                (CRef(std::string)  path);

            /*! @brief Add an output channel.
             @param[in] path The path for the channel.
             @return @c true is a channel was created and added. */
            bool
            addOutputChannel
                (CRef(std::string)  path);

            /*! @brief Check for connected input channels.
             @return @c true if (at least) one input channel is connected. */
            bool
            anInputChannelIsConnected
                (void)
                const;

            /*! @brief Check for connected output channels.
             @return @c true if (at least) one output channel is connected. */
            bool
            anOutputChannelIsConnected
                (void)
                const;

            /*! @brief Is this an InputOutputContext?
             @return @c this. */
            Ptr(InputOutputContext)
            asInputOutputContext
                (void)
                override;

            /*! @brief Is this a ServiceContext?
             @return @c this. */
            CPtr(InputOutputContext)
            asInputOutputContext
                (void)
                const
                override;

            /*! @brief Fill a vector with all the available output channels.
             @peram[out] outChannels A vector which will contain all the available output channels. */
            void
            collectOutputChannels
                (Ref(OutChannelVector)  outChannels)
                const;

            /*! @brief Retrieve the maximum number of allowed input and output channels.
             @param[out] maxInputChannels The maximum number of allowed input channels, @c -1 if unrestricted.
             @param[out] maxOutputChannels The maximum number of allowed output channels, @c -1 if unrestricted. */
            inline void
            getChannelLimits
                (Ref(int64_t)   maxInputChannels,
                 Ref(int64_t)   maxOutputChannels)
                const
            {
                maxInputChannels = _maxInputChannels;
                maxOutputChannels = _maxOutputChannels;
            }

            /*! @brief Get an input channel.
             @param[in] index The index of the channel.
             @return The input channel with the provided index. */
            inline SpInChannel
            getInputChannel
                (const size_t   index)
                const
            {
                return _inputChannelVector.at(index);
            }

            /*! @brief Get an input channel.
             @param[in] path The path associated with the channel.
             @return The input channel with the provided name. */
            SpInChannel
            getInputChannel
                (CRef(std::string)  path)
                const;

            /*! @brief Generate a list of the names of the input channels.
             @param[out] names A list of the names of the input channels. */
            void
            getInputChannelNames
                (Ref(StdStringVector)   names)
                const;

            /*! @brief Return the next available message in the queue if there is one.
             @return The next available message or an empty pointer if the queue is being stopped. */
            SpReceivedData
            getNextMessage
                (void);

            /*! @brief Return the number of input channels.
             @return The number of input channels. */
            inline int64_t
            getNumberOfInputChannels
                (void)
                const
            {
                return _inputChannelMap.size();
            }

            /*! @brief Return the number of output channels.
             @return The number of output channels. */
            inline int64_t
            getNumberOfOutputChannels
                (void)
                const
            {
                return _outputChannelMap.size();
            }

            /*! @brief Get an output channel.
             @param[in] index The index of the channel.
             @return The output channel with the provided index. */
            inline SpOutChannel
            getOutputChannel
                (const size_t   index)
                const
            {
                return _outputChannelVector.at(index);
            }

            /*! @brief Get an output channel.
             @param[in] path The path associated with the channel.
             @return The output channel with the provided name. */
            SpOutChannel
            getOutputChannel
                (CRef(std::string)  path)
                const;

            /*! @brief Generate a list of the names of the output channels.
             @param[out] names A list of the names of the output channels. */
            void
            getOutputChannelNames
                (Ref(StdStringVector)   names)
                const;

            /*! @brief Return @c true if there is a message in the queue.
             @return @c true if there is a message in the queue. */
            inline bool
            hasMessage
                (void)
            {
                return _inputQueue.hasMessage();
            }

            /*! @brief Return the behaviour to apply when an input channel is inactive.
             @return The behaviour to apply when an input channel is inactive. */
            inline MissingModeType
            missingMode
                (void)
                const
            {
                return _missingMode;
            }

            /*! @brief Returns the MissingModeType value corresponding to a name.
             @param[in] aName The name of the MissingModeType to be converted.
             @return The MissingMode value corresponding to the name. */
            static MissingModeType
            missingModeFromName
                (CRef(std::string)  aName);

            /*! @brief Returns the set of names for MissingModeType values.
             @return The standard names for the MissingMode values. */
            static StdStringSet
            missingModeNames
                (void);

            /*! @brief Returns the name corresponding to a MissingModeType value.
             @param[in] aValue The MissingModeType value to be converted.
             @return The standard name for the MissingModeType value. */
            static std::string
            missingModeToName
                (const MissingModeType  aValue);

            /*! @brief Specify the maximum number of allowed input and output channels.
             @param[in] maxInputChannels The maximum number of allowed input channels, @c -1 if unrestricted.
             @param[in] maxOutputChannels The maximum number of allowed output channels, @c -1 if unrestricted. */
            inline void
            setChannelLimits
                (const int64_t  maxInputChannels,
                 const int64_t  maxOutputChannels)
            {
                _maxInputChannels = maxInputChannels;
                _maxOutputChannels = maxOutputChannels;
            }

            /*! @brief Stop activity on the input queue. */
            void
            stopInputQueue
                (void);

        protected :
            // Protected methods.

            /*! @brief The constructor.
             @param[in] argc The number of arguments in 'argv'.
             @param[in] argv The command-line arguments provided to the application.
             @param[in] missingMode The behaviour to apply when an input channel is inactive.
             @param[in] tagForLogging The symbolic name for the current process.
             @param[in] logging @c true if the executing program is to be logged.
             @param[in] nodeName The @nImO-visible name of the executing program. */
            InputOutputContext
                (const int              argc,
                 Handle(char)           argv,
                 const MissingModeType  missingMode,
                 CRef(std::string)      tagForLogging = ""s,
                 const bool             logging = false,
                 CRef(std::string)      nodeName = ""s);

        private :
            // Private methods.

        public :
            // Public fields.

        protected :
            // Protected fields.

            /*@ @brief The input channels for the service. */
            InChannelMap    _inputChannelMap;

            /*! @brief The output channels for the service. */
            OutChannelMap   _outputChannelMap;

        private :
            // Private fields.

            /*@ @brief The input channels for the service. */
            InChannelVector _inputChannelVector;

            /*! @brief The sequence of received messages. */
            ReceiveQueue    _inputQueue;

            /*! @brief The maximum number of input channels allowed. */
            int64_t _maxInputChannels{0};

            /*! @brief The maximum number of output channels allowed. */
            int64_t _maxOutputChannels{0};

            /*! @brief The behaviour to be applied when an input channel is inactive. */
            MissingModeType _missingMode;

            /*! @brief The output channels for the service. */
            OutChannelVector    _outputChannelVector;

    }; // InputOutputContext

    /*! @brief Add the standard command handlers for an InputOutputContext.
     Note that this can't be a member function as the newly-added handlers need to access the shared pointer.
     @param[in] context The Context to be updated.
     @param[in] argumentList The arguments for the owning service.
     @param[in] dontWait Don't wait for the Registry if @c true.
     @param[in] stopCallback A callback to be used when a stop command is processed.
     @param[in] addInputChannelCallback A callback to be used when an add input channel command is processed.
     @param[in] addOutputChannelCallback A callback to be used when an add output channel command is processed. */
    void
    AddInputOutputHandlers
        (SpInputOutputContext   context,
         Ref(DescriptorVector)  argumentList,
         const bool             dontWait = false,
         Ptr(CallbackWithVoid)  stopCallback = nullptr,
         Ptr(CallbackWithVoid)  addInputChannelCallback = nullptr,
         Ptr(CallbackWithVoid)  addOutputChannelCallback = nullptr);

    /*! @brief The standard name for only using active input connections. */
    extern const std::string    kMissingModeIgnore;

    /*! @brief The standard name for using the last value of a disconnected input connection. */
    extern const std::string    kMissingModeRetain;

    /*! @brief The standard name for an unknown mode. */
    extern const std::string    kMissingModeUnknown;

} // nImO

#endif // not defined(nImOinputOutputContext_H_)
