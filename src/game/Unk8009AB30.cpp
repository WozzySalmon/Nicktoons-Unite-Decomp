// A unit with no code left (0x8009AB30-0x8009ABE8 in .rodata): the strings
// its headers' inline functions put there, then the constants of three
// functions the original linker removed.
#include <new>
#include "toshi/TTextureFactory.h"

// Stand-ins for the removed functions: each writes its constants in the
// order they sit in the .rodata (0x8009ABA4, 0x8009ABB8, 0x8009ABC8).
TSTRIPPED void Unk8009AB30_Stripped2(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
    a_pfOut[1] = 0.6f;
    a_pfOut[2] = 0.2f;
    a_pfOut[3] = 8.0f;
    a_pfOut[4] = 1.0f / 0.6f;
}

TSTRIPPED void Unk8009AB30_Stripped(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.6f;
    a_pfOut[1] = 0.2f;
    a_pfOut[2] = 8.0f;
    a_pfOut[3] = 0.0f;
}

TSTRIPPED void Unk8009AB30_Stripped3(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 1.5f;
    a_pfOut[1] = -15.0f;
    a_pfOut[2] = 2.0f;
    a_pfOut[3] = 1.0f / 0.6f;
    a_pfOut[4] = 0.45f;
    a_pfOut[5] = 1.0f / 0.45f;
    a_pfOut[6] = 255.0f;
}
