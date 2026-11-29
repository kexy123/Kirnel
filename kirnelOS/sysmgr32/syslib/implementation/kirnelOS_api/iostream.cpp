#include "kirnelOS_api/iostream.hpp"

// IOStream class.

void KirnelOS::IOStream::PutStream(String str) const
{
    KirnelOS::__SyscallIOStreamOut(str);
}

// OutputStream class.

KirnelOS::OutputStream::OutputStream() {}

const KirnelOS::OutputStream &KirnelOS::OutputStream::operator<<(String str) const
{
    PutStream(str);

    return *this;
}

const KirnelOS::OutputStream KirnelOS::StreamOut{};
