// Unit 0x7F2441E0-0x7F2443F8: TUnk7F2441E0, the memory-card job that ends
// a save (include/game/TUnk7F24187C.h).
#include <new>
#include "game/TUnk7F24187C.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/TUnk7F20EFA4.h"
#include "toshi/T2Locale.h"

TUnk7F2441E0::TUnk7F2441E0(TBOOL a_bSucceeded, TINT a_iUnk)
{
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        if (m_pSKU->m_iUnk98 >= 0 && a_iUnk)
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3DB), 5.0f);
        else
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x3CA), 5.0f);
    } else {
        TINT iText = m_pSKU->m_iUnk98 >= 0 ? 0x3DC : 0x3C9;
        m_pSKU->ShowText(TNULL, 5.0f);
        Unk7F244814(iText, 3, 1, 3, -1, -1, 0x3BE);
    }
}

TUnk7F2441E0::~TUnk7F2441E0()
{
}

GCSaveLoadState *TUnk7F2441E0::Unk27(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Unk27(a_fDeltaTime);

    if (m_bSucceeded) {
        m_fTime += a_fDeltaTime;
        if (m_fTime < 1.5f)
            return this;
        delete this;
        return TNULL;
    }

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new TUnk7F24187C();
    case 2:
        delete this;
        return TNULL;
    }
    return this;
}
