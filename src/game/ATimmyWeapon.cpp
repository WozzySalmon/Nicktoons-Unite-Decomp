// Unit 0x7F18AE9C-0x7F18B300: ATimmyWeapon (include/game/ATimmyWeapon.h)
// and the powerup helpers. The "PowerupData" loader before it is its own
// unit, game/Unk7F18ADD0.cpp.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/TUnk7F0247A4.h"

extern T2GlobalAllocator lbl_80197624;

extern TUnk80195678 *s_pUnk __asm__("lbl_80195678");

TDEFINE_CLASS(ATimmyWeapon, AWeapon, 0x10000, 4);

AAnimatableObject *ATimmyWeapon::Unk7F18AF44(TPString8 *a_pString)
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

static inline TRef<AModelInstance> MakeModelRef(AModelInstance *a_pModel)
{
    return TRef<AModelInstance>(a_pModel);
}

void ATimmyWeapon::Unk7F18AFF0(AAnimatableObject *a_pData, TPString8 *a_pName, TBOOL a_bFlag)
{
    ANamedAnimationSet *pSet = a_pData->m_oUnk18.GetNamedAnimationSet();

    TUnk7F022F6C *pObj = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.m_oVec.w = 1.0f;
    oVec.m_iUnk10 = a_bFlag;
    pObj->Unk7F02322C(a_pName, MakeModelRef(a_pData->GetModelInstance())->Unk7F05BBAC(), oVec);

    pSet->Unk7F023B34(pObj);
}

// Inline: the original emits these after the static initialiser.
inline void *ATimmyWeapon::Unk60() { return m_pEntity; }
inline void ATimmyWeapon::Unk64(void *a_pUnk) { m_pEntity = a_pUnk; }
inline void ATimmyWeapon::Unk7F18B490(TBOOL a_bUnk) {}
inline void ATimmyWeapon::Unk68(TINT a_iUnk) {}
inline void *ATimmyWeapon::Unk6C() { return TNULL; }
inline void ATimmyWeapon::Unk70() {}
inline TVector4 ATimmyWeapon::Unk74() { const TVector4 *p = &TVector4::VEC_ZERO; return *p; }
