// Unit 0x7F28F4FC-0x7F28F5D8: the TClass of Toshi's TManagedPtr (OpenBarnyard's
// T2ManagedPtr, "previously known as TManagedPtr"). Nothing in the game uses
// the class, so the linker left out everything but the TClass object and its
// static initialiser: no parent, no create or initialise functions, size 0.

#include <new>
#include "toshi/TClass.h"

class TManagedPtr {
public:
    static TClass ms_oClass;
};

TClass TManagedPtr::ms_oClass("TManagedPtr", TNULL, TNULL, TNULL, TNULL, TNULL, 0x10000, 0, 1);
