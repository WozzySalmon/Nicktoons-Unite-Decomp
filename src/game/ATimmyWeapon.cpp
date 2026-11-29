// Unit 0x7F18ADD0-0x7F18B300 (was game/Unk7F18ADD0.cpp): ATimmyWeapon
// (include/game/ATimmyWeapon.h) and the powerup helpers.

#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ATimmyWeapon.h"

extern T2GlobalAllocator lbl_80197624;

static TTRB *s_pTRB __asm__("lbl_80195C30");
static TUnk80195678 *s_pUnk __asm__("lbl_80195678");
static void *s_pPowerupData __asm__("lbl_80195C34");

TDEFINE_CLASS(ATimmyWeapon, AWeapon, 0x10000, 4);

void Unk7F18ADD0(const TCHAR *a_szFile)
{
    s_pTRB = new TTRB;
    if (s_pTRB->Load(a_szFile, 0) != TTRB::ERROR_OK) {
        if (s_pTRB)
            delete s_pTRB;
        s_pTRB = TNULL;
    } else {
        s_pPowerupData = s_pTRB->GetSymbolAddress("PowerupData");
    }
}

void Unk7F18AE60()
{
    if (s_pTRB)
        delete s_pTRB;
    s_pTRB = TNULL;
    s_pPowerupData = TNULL;
}

void ATimmyWeapon::Unk7F18B490(TBOOL a_bUnk)
{
}

void *ATimmyWeapon::Unk7F18AF44(TPString8 *a_pString)
{
    TUnk80195678 *pUnk = s_pUnk;
    void *pFound = pUnk->Unk7F021938(a_pString);
    if (pFound == TNULL) {
        const TCHAR *szName = a_pString->GetString8().m_pBuffer;
        return pUnk->Unk7F021524(szName, 0, 0);
    }
    return pUnk->Unk7F02149C(pFound, 0, 0);
}

void ATimmyWeapon::Unk7F18AFC4(void *a_pObj)
{
    if (a_pObj)
        s_pUnk->Unk7F0218E8(a_pObj);
}

void ATimmyWeapon::Unk7F18AFF0(TUnk7F18AF44 *a_pData, TPString8 *a_pName, TBOOL a_bFlag)
{
    TUnk7F18B048 *pFirst = a_pData->m_oUnk28.Get();
    {
        TRef<TUnk7F18B048> oRef(pFirst);
    }

    TUnk7F022F6C *pObj = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_oVec.w = 1.0f;
    oVec.m_iUnk10 = a_bFlag;

    {
        TRef<TUnk7F18B0A0> oRef;
        oRef = a_pData->m_oUnk3C.Get();
        pObj->Unk7F02322C(a_pName, a_pData->Unk7F05BBAC(), oVec);
    }

    pFirst->Unk7F023B34(pObj);
}

// Inline: the original emits these after the static initialiser.
inline void *ATimmyWeapon::Unk60() { return m_pEntity; }
inline void ATimmyWeapon::Unk64(void *a_pUnk) { m_pEntity = a_pUnk; }
inline void ATimmyWeapon::Unk68() {}
inline TINT ATimmyWeapon::Unk6C() { return 0; }
inline void ATimmyWeapon::Unk70() {}
inline TVector4 ATimmyWeapon::Unk74() { const TVector4 *p = &TVector4::VEC_ZERO; return *p; }
