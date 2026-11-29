#include "kirnelOS_api/iostream.hpp"

extern "C" void shell_start()
{
    KirnelOS::StreamOut << "Hello, World! From my first program!";

    while (1)
        ;
}
