// Unit 0x7F243808-0x7F243AB0: TUnk7F243808, the memory-card job that shows
// a message with a menu (include/game/TUnk7F24187C.h).
#include <new>
#include "game/TUnk7F24187C.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/TUnk7F20EFA4.h"

TUnk7F243808::TUnk7F243808(TINT a_iText, TBOOL a_bCanQuit, TINT a_iUnk2, TINT a_iUnk3)
{
    m_iUnk78 = a_iUnk2;
    m_bCanQuit = a_bCanQuit;
    m_iUnk80 = a_iUnk3;
    m_pSKU->ShowText(TNULL, 5.0f);
    if (a_bCanQuit)
        Unk7F244BE8(a_iText, 1, 1, 1, 1, -1, a_iUnk2 ? 1 : 0x3BE, 0x3BF, 0x3C1);
    else if (a_iUnk3)
        Unk7F244BE8(a_iText, 1, 1, 1, 1, -1, 1, 0x3BE, 0x3BF);
    else
        Unk7F244814(a_iText, 1, 1, 1, -1, a_iUnk2 ? 1 : 0x3BE, 0x3BF);
}

TUnk7F243808::~TUnk7F243808()
{
}

GCSaveLoadState *TUnk7F243808::Unk27(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Unk27(a_fDeltaTime);

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        if (m_iUnk78 || m_iUnk80)
            m_pSKU->m_iResult = -7;
        else
            m_pSKU->m_iResult = 1;
        delete this;
        return TNULL;
    case 2:
        if (m_iUnk80) {
            m_pSKU->m_iResult = 0;
            delete this;
            return TNULL;
        }
        m_pSKU->Unk7F24168C();
        delete this;
        return new TUnk7F24187C();
    case 3:
        if (m_bCanQuit) {
            g_oTheApp.Shutdown(TTRUE);
        } else if (m_iUnk80) {
            m_pSKU->Unk7F24168C();
            delete this;
            return new TUnk7F24187C();
        }
        break;
    }
    return this;
}
