#include "string.hpp"

namespace KirnelOS
{
    /// @brief Performs a system call to output characters to the stream.
    /// @param str The string to output.
    extern "C" __attribute__((__cdecl__)) void __SyscallIOStreamOut(KirnelOS::String &str);
    
    /// @brief A class regarding the input-output stream of this program.
    class IOStream
    {
    protected:
        /// @brief Puts characters at the cursor of the input-output stream.
        /// @param str The string to put.
        void PutStream(String str) const;
    };

    /// @brief A class regarding the output stream of this program.
    class OutputStream : IOStream
    {
    public:
        /// @brief Instantiates an output stream object.
        OutputStream();

        /// @brief Outputs characters to the stream.
        /// @param str The string to output.
        /// @return Itself, such that this operation can be chained.
        const OutputStream &operator<<(String str) const;
    };

    /// @brief An object regarding stream outputting of this program.
    const extern OutputStream StreamOut;
}