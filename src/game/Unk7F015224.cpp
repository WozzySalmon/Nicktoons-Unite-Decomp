// Unit 0x7F015224-0x7F0152E8: loads the HUD's data file (data/huddata.trb)
// and finds its symbol "Main". AApplication::InitApp calls the loader and
// AApplication's shutdown the unloader; many units read the two pointers.
// Their names are unknown.

#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"

TTRB *lbl_80195658 = TNULL;
void *lbl_8019565C = TNULL;

extern "C" void fn_7F015224()
{
    lbl_80195658 = new TTRB;
    if (lbl_80195658->Load("data/huddata.trb", 0) != TTRB::ERROR_OK) {
        if (lbl_80195658)
            delete lbl_80195658;
        lbl_80195658 = TNULL;
    } else {
        lbl_8019565C = lbl_80195658->GetSymbolAddress("Main");
    }
}

extern "C" void fn_7F0152AC()
{
    if (lbl_80195658)
        delete lbl_80195658;
    lbl_80195658 = TNULL;
    lbl_8019565C = TNULL;
}
