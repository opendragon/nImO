//--------------------------------------------------------------------------------------------------
//
//  File:       nImO/BasicTypes/nImOdouble.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for nImO numeric values.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2016 by OpenDragon.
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
//  Created:    2016-04-26
//
//--------------------------------------------------------------------------------------------------

#if (! defined(nImOdouble))
# define nImOdouble /* Header guard */

# include <BasicTypes/nImOnumber.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for %nImO numeric values. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

namespace nImO
{
    /*! @brief A class to provide numeric values. */
    class Double final : public Number
    {

        public :
            // Public type definitions.

        protected :
            // Protected type definitions.

        private :
            // Private type definitions.

            /*! @brief The class that this class is derived from. */
            using inherited = Number;

        public :
            // Public methods.

            /*! @brief The constructor. */
            Double
                (void);

            /*! @brief The constructor.
             @param[in] initialValue The initial value for the object. */
            explicit Double
                (const double   initialValue);

            /*! @brief The copy constructor.
             @param[in] other The object to be copied. */
            Double
                (CRef(Double)   other);

            /*! @brief The move constructor.
             @param[in] other The object to be moved. */
            Double
                (Double &&  other)
                noexcept;

            /*! @brief Return non-@c nullptr if the object is a Double.
             @return Non-@c nullptr if the object is a Double and @c nullptr otherwise. */
            CPtr(Double)
            asDouble
                (void)
                const
                override;

            /*! @brief Return the basic type of an object.
             @return The basic type of an object. */
            BasicType
            basicType
                (void)
                const
                override;

            /*! @brief Return @c true if two Values are structurally identical.
             @param[in] other The Value to be compared with.
             @param[in] ignoreCase @c true if case-insensitive comparison.
             @return @c true if the two Values are structurally identical. */
            bool
            deeplyEqualTo
                (CRef(Value)    other,
                 const bool     ignoreCase = false)
                const
                override;

            /*! @brief Write a short description of the Value to a stream.
             @param[in/out] output The stream to write to.
             @return The modified stream. */
            std::ostream &
            describe
                (Ref(std::ostream)  output)
                const
                override;

            /*! @brief Return the enumeration type of an object.
             @return The enumeration type of an object. */
            Enumerable
            enumerationType
                (void)
                const
                override;

            /*! @brief Return the relative ordering of two Values.
             @param[in] other The Value to be compared with.
             @return The relative ordering of the two Values. */
            ComparisonStatus
            equalTo
                (CRef(Value)    other)
                const
                override;

            /*! @brief Return the value of the object.
             @return The value of the object. */
            inline double
            getDoubleValue
                (void)
                const
            {
                return _floatValue;
            }

            /*! @brief Get the extraction information for Double objects.
             @param[out] aByte The byte value that indicates the start of a Double value.
             @param[out] aMask The mask to apply to a lead byte.
             @return The function to perform when the lead byte is seen. */
            static Extractor
            getExtractionInfo
                (Ref(DataKind)  aByte,
                 Ref(DataKind)  aMask);

            /*! @brief Return the type tag for the Value for use with Messages.
             @return The type tag for the Value for use with Messages. */
            DataKind
            getTypeTag
                (void)
                const
                override;

            /*! @brief Return the relative ordering of two Values.
             @param[in] other The Value to be compared with.
             @return The relative ordering of the two Values. */
            ComparisonStatus
            greaterThan
                (CRef(Value)    other)
                const
                override;

            /*! @brief Return the relative ordering of two Values.
             @param[in] other The Value to be compared with.
             @return The relative ordering of the two Values. */
            ComparisonStatus
            greaterThanOrEqual
                (CRef(Value)    other)
                const
                override;

            /*! @brief Return the relative ordering of two Values.
             @param[in] other The Value to be compared with.
             @return The relative ordering of the two Values. */
            ComparisonStatus
            lessThan
                (CRef(Value)    other)
                const
                override;

            /*! @brief Return the relative ordering of two Values.
             @param[in] other The Value to be compared with.
             @return The relative ordering of the two Values. */
            ComparisonStatus
            lessThanOrEqual
                (CRef(Value)    other)
                const
                override;

            /*! @brief The copy assignment operator.
             @param[in] other The object to be copied.
             @return The updated object. */
            inline Double &
            operator=
                (CRef(Double)   other)
            {
                if (this != &other)
                {
                    _floatValue = other._floatValue;
                }
                return *this;
            }

            /*! @brief The move assignment operator.
             @param[in] other The object to be moved.
             @return The updated object. */
            Double &
            operator=
                (Double &&  other)
                noexcept;

            /*! @brief The assignment operator.
             @param[in] value The value to be assigned.
             @return The updated object. */
            inline Double &
            operator=
                (const double   value)
            {
                _floatValue = value;
                return *this;
            }

            /*! @brief Add a readable representation of the object to the buffer.
             @param[out] outBuffer The buffer to be appended to.
             @param[in] squished @c true if the output has no unnecessary characters and @c false if it
             is as readable as possible. */
            void
            printToStringBuffer
                (Ref(StringBuffer)  outBuffer,
                 const bool         squished = false)
                const
                override;

            /*! @brief Add a JSON representation of the object to the buffer.
             @param[out] outBuffer The buffer to be appended to.
             @param[in] asKey The value is a key.
             @param[in] squished @c true if the output has no unnecessary characters and @c false if it
             is as readable as possible. */
            void
            printToStringBufferAsJSON
                (Ref(StringBuffer)  outBuffer,
                 const bool         asKey = false,
                 const bool         squished = false)
                const
                override;

            /*! @brief Add a binary representation of the object to the message.
             @param[out] outMessage The Message to be appended to. */
            void
            writeToMessage
                (Ref(Message)   outMessage)
                const
                override;

            /*! @brief Add the binary representation of a sequence of values to the message.
             @param[in,out] values The values to be added.
             @param[in,out] outMessage The Message to be appended to. */
            static void
            writeValuesToMessage
                (Ref(std::queue<double>)    values,
                 Ref(Message)               outMessage);

        protected :
            // Protected methods.

            /*! @brief Insert a readable version of the object into an output stream.
             @param[in,out] out The stream to be added to.
             @param[in] aValue The object to be printed.
             @return The modified stream. */
            std::ostream &
            operator<<
                (Ref(std::ostream)  out)
                const
                override;

        private :
            // Private methods.

            /*! @brief Extracts Value objects from a Message.
             Note that the parentValue argument is normally @c nullptr, and is used for handling
             multiple floating-point numbers in a sequence; if a series of Double values are extracted,
             they are directly added to the Array and the last Value is returned as the result of the
             function; for all other Value objects, the (single) Value that is extracted is added to
             the Array to simplify the logic, as well as being returned.
             @param[in] theMessage The Message being processed.
             @param[in] leadByte The initial byte of the Value.
             @param[in,out] position The location of the next byte to be processed.
             @param[in] parentValue A pointer to the Value that will contain the new object.
             @return @c nullptr if the Value could not be extracted because the Message ended before
             the Value did, a Flaw if the Value could not be extracted because it was not correct and
             a non-Flaw Value if extraction was successful. */
            static SpValue
            extractValue
                (CRef(Message)  theMessage,
                 const int      leadByte,
                 Ref(size_t)    position,
                 SpValue        parentValue);

        public :
            // Public fields.

        protected :
            // Protected fields.

        private :
            // Private fields.

            /*! @brief The associated value, if it is an integer. */
            double  _floatValue{0};

    }; // Double

} // nImO

#endif // not defined(nImOdouble)
