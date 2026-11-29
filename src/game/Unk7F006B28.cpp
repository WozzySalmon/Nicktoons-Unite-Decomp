// The TRB file helpers that AApplication.cpp uses: load a TRB file and find
// its "Main" symbol, and free it again. Their names are unknown.
#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"

void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("fn_7F006B28");
void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("fn_7F006BC0");

void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName)
{
    *a_ppTRB = new TTRB;
    if ((*a_ppTRB)->Load(a_szName, 0) != TTRB::ERROR_OK) {
        if (*a_ppTRB)
            delete *a_ppTRB;
        *a_ppTRB = TNULL;
        return;
    }
    *a_ppSymbol = (*a_ppTRB)->GetSymbolAddress("Main");
}

void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol)
{
    if (*a_ppTRB)
        delete *a_ppTRB;
    *a_ppTRB = TNULL;
    *a_ppSymbol = TNULL;
}
