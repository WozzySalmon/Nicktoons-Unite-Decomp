// game/AShieldJimmy.cpp (0x7F1EDFF8-0x7F1EE4F8, was game/Unk7F1EDFF8.cpp):
// AShieldJimmy (include/game/AShieldJimmy.h). The effect classes before it
// are game/Unk7F1ED53C.cpp and game/Unk7F1EDF54.cpp.

#include <new>
// The original has TRenderName's "" and "[ERROR] ..." and the two HAL names
// from TTextureFactory.h after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AShieldJimmy.h"
#include "game/ASoundManager.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F05EF50.h"
#include "game/AWeaponWaterSprayImpl.h"

// The effect base's vtable also doubles as its empty model name.
extern TPString8 lbl_80197014 __asm__("lbl_80197014");
extern TPString8 lbl_80197204 __asm__("lbl_80197204");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_80198384 __asm__("lbl_80198384");
extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");


TDEFINE_CLASS_NORUNTIME(AShieldJimmy, AShield, 0x10000, 1);

AShieldJimmy::AShieldJimmy(void *a_pUnk, TFLOAT a_fUnk)
    : AShield(lbl_80197014, TString8("fx_jnshieldglow", TNULL), a_pUnk, a_fUnk)
{
    for (TINT i = 0; i < 3; i++)
        m_apUnk150[i] = new TUnk7F1EDF54();

    for (TINT i = 0; i < 3; i++)
        m_aUnk180[i].Unk7F1EE700(i);

    m_iUnk170 = 0x40;
}

AShieldJimmy::~AShieldJimmy()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (i--);

    TUnk7F1EE708 *pGhost = m_aUnk180 + 3;
    while (pGhost != m_aUnk180)
        (--pGhost)->Unk7F1EE5F0(0);

}

void AShieldJimmy::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    TVector4 v = m_vTranslation;
    v.y += lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aUnk180[i].Unk7F1EE708(v);
}

void AShieldJimmy::Unk7F1ECBF8()
{
    if (m_iUnk15C) {
        AShield::Unk7F1ECBF8();
        for (TINT i = 0; i < 3; i++)
            m_aUnk180[i].Unk7F1EE794();
    }
}

void AShieldJimmy::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C) {
        AShield::Unk7F082B5C(a_fDeltaTime);
        for (TINT i = 0; i < 3; i++)
            m_aUnk180[i].Unk7F1EE7BC(a_fDeltaTime);
    }
}

void AShieldJimmy::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);
    TVector4 v = a_rcPosition;
    v.y += lbl_80198384;
    for (TINT i = 0; i < 3; i++)
        m_aUnk180[i].Unk7F1EE938(v);
}

void AShieldJimmy::Unk7F1ECD24(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection)
{
    AShield::Unk7F1ECD24(a_rcPosition, a_rcDirection);
    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197204, a_rcPosition,
                                                              a_rcDirection, TTRUE);
    if (pEffect) {
        TUnk7F22CE88Obj *pObj = (TUnk7F22CE88Obj *)pEffect;
        pObj = pObj->Unk7F22CE88Ex(lbl_80197204);
        pObj->Unk7F233DBC(pObj->m_pUnkC->m_pUnk4->m_iUnkA8);
    }
}
