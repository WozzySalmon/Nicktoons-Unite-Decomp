// Unit 0x7F1617F0-0x7F1684F4: APropInteractable. It also emits the inline
// destructor and vtables of its abstract base, TUnk7F168064.
#pragma implementation "TUnk7F168064.h"
#include <new>
#include "game/APropInteractable.h"
#include "game/APropBreakable.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTEntityManager.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/AProjectileGhostWail.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F1FE320.h"
#include "game/AEntityHash.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern const TVector4 lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern TPString8 lbl_8012B35C __asm__("lbl_8012B35C");
extern TPString8 lbl_8012B368 __asm__("lbl_8012B368");

TDEFINE_CLASS(APropInteractable, AWorldPropAnimated, 0x10000, 16);

// Callback used by the interactable's collision/hash queries. Its vtable
// is lbl_800883E8 (8 slots); it also inherits AEntityHashCallback
// (lbl_80088438). fn_7F168320 is the deleting destructor, fn_7F168248
// is Unk1. include/game/TUnk7F168320.h describes the same callback for
// APropPickupable (slots 5 and 7, fn_7F168398 and fn_7F168354).
class TUnk7F168248 : public AEntityHashCallback {
public:
    virtual ~TUnk7F168248();
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity4; // 0x4
    TUINT8 *m_pUnk8;            // 0x8
    TINT m_iUnkC;               // 0xC
};

// The functions below are inline members in the original: GCC emits them
// after the static initialiser, in this order.
inline TBOOL APropInteractable::Unk85()
{
    if (m_oFlags1D0.m_au[0] & 4)
        return 1;
    return 0;
}
inline TBOOL APropInteractable::Unk86()
{
    if (m_oFlags1D0.m_au[0] & 0x04000000)
        return 1;
    return 0;
}
inline TINT APropInteractable::Unk7F084688() { return m_iUnk1B6 <= 0; }
inline TBOOL APropInteractable::Unk90()
{
    if (m_oFlags1D0.m_au[0] & 0x20)
        return 1;
    return 0;
}
inline TINT APropInteractable::Unk93() { return m_iUnk2D8; }
inline TINT APropInteractable::Unk7F08470C()
{
    if (m_oFlags1D0.m_au[0] & 0x40)
        return 1;
    return 0;
}
inline TINT APropInteractable::Unk97() { return m_iUnk1BC; }
inline TINT APropInteractable::Unk7F084614()
{
    TINT iResult = 0;
    if (m_pAnimD0->GetModelInstance()->m_uiUnk14 & 1) {
        iResult = 1;
    } else {
        TBOOL bModel = m_pFilter1F4 != TNULL;
        if (bModel) {
            if (m_pFilter1F4->m_uiUnk14 & 1)
                iResult = 1;
        }
    }
    return iResult;
}
inline TFLOAT APropInteractable::Unk7F082CE0() { return Unk7F084640()->y * 0.5f; }

// Inline members emitted after the static initialiser (continued).
TUnk7F168248::~TUnk7F168248() { }

TBOOL TUnk7F168248::Unk1(ANTWorldEntity *a_pEntity)
{
    // Not decompiled yet: the original is 0xD8 bytes.
}

APropInteractable::APropInteractable(TINT a_iUnk1, TINT a_iUnk2)
    : TUnk7F168064(),
      m_vUnk170(TVector4::VEC_ZERO),
      m_fUnk180(1.0f),
      m_iUnk184(0),
      m_vUnk190(TVector4::VEC_ZERO),
      m_iUnk1A0(0),
      m_fUnk1A4(3.0f),
      m_fUnk1A8(0.0f),
      m_fUnk1AC(0.2f),
      m_fUnk1B0(0.1f),
      m_iUnk1B4(-1),
      m_iUnk1B6(-1),
      m_fUnk1B8(0.0f),
      m_iUnk1BC(0),
      m_fUnk1C0(0.0f),
      m_fUnk1C8(-1.0f),
      m_oFlags1D0(0, 0, 0, 0, 0),
      m_iUnk1E4(0),
      m_iUnk1E8(0),
      m_fUnk1EC(0.2f),
      m_fUnk1F0(-1.0f),
      m_pFilter1F4(TNULL),
      m_pFilter1F8(TNULL),
      m_iUnk1FC(0),
      m_iUnk200(0),
      m_vUnk210(TVector4::VEC_ZERO),
      m_fUnk220(0.0f),
      m_fUnk224(20.0f),
      m_vUnk230(TVector4(20.0f, 20.0f, 1.0f, 1.0f)),
      m_fUnk240(1.0f),
      m_iUnk244(0),
      m_iUnk246(-1),
      m_oClasses254(&lbl_80197624, 0, 8),
      m_oClasses26C(&lbl_80197624, 0, 4),
      m_oClasses284(&lbl_80197624, 0, 4),
      m_oClasses29C(&lbl_80197624, 0, 4),
      m_iUnk2B4(0),
      m_fUnk2B8(0.0f),
      m_iUnk2BC(0),
      m_strUnk2C0(&lbl_80197624),
      m_fUnk2CC(20.0f),
      m_fUnk2D0(8.0f),
      m_fUnk2D4(0.0f),
      m_iUnk2D8(0),
      m_aAnimations2DC(),
      m_aAnimations2F0(),
      m_iUnk304(0),
      m_fUnk308(0.0f),
      m_vUnk310(lbl_8012EEC0),
      m_vUnk320(lbl_8012EEC0),
      m_fUnk330(1.0f),
      m_fUnk334(0.0f),
      m_iUnk338(0),
      m_iUnk33C(0),
      m_iUnk340(0),
      m_iUnk344(0),
      m_iUnk35C(0),
      m_iUnk360(-1)
{
    // Not decompiled yet: the original is 0x420 bytes.
}

APropInteractable::~APropInteractable()
{
    // Not decompiled yet: the original is 0x530 bytes.
}

void APropInteractable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    // Not decompiled yet: the original is 0xF5C bytes (it reads the prop's
    // properties).
}

void APropInteractable::Unk7F163144()
{
    Unk7F08461C(1);
    Unk7F084118(m_vUnk190);
    TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(this);
    TUnk7F16810C eOn = TUnk7F16810C_0;
    m_iUnk1A0 = 0;
    m_oFlags1D0.SetFlag(0x20000000, eOn);
    Unk84(0);
    m_iUnk1B6 = m_iUnk1B4;
}

void APropInteractable::Unk7F083C50()
{
    ANTWorldEntityAnimated::Unk7F083C50();
}

TBOOL APropInteractable::Unk89(TINT a_iAttack)
{
    TBOOL b = 0;
    if ((a_iAttack == 0x36) || (a_iAttack == 0x12) || (a_iAttack == 0x13) ||
        (a_iAttack == 0x14) || (a_iAttack == 0x15) || (a_iAttack == 0x6E) ||
        (a_iAttack == 0x68))
        b = 1;
    return b;
}

TBOOL APropInteractable::Unk7F1657C0(TObject *a_pObject)
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x100))
        b = TFALSE;
    if (!b) {
        TBOOL b2 = TTRUE;
        if (!(m_oFlags1D0.m_au[0] & 0x40))
            b2 = TFALSE;
        if (b2 && m_iUnk1A0 != 10)
            return 0;
        if (m_oClasses284.Size() != 0)
            return Unk7F167960(a_pObject, &m_oClasses284);
        return 1;
    }
    return 0;
}

void APropInteractable::Unk7F165B34()
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x20000))
        b = TFALSE;
    if (b)
        Unk7F165CB4();
}

void APropInteractable::Unk7F165B70()
{
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x10000))
        b = TFALSE;
    if (b)
        Unk7F165CB4();
}

TINT APropInteractable::Unk7F1666A0()
{
    TINT iResult = 0;
    TBOOL b = TTRUE;
    if (!(m_oFlags1D0.m_au[0] & 0x04000000))
        b = TFALSE;
    if (b) {
        iResult = 1;
    } else {
        TINT i = m_iUnk1A0;
        if (i != 0 && i != 9)
            iResult = 1;
    }
    return iResult;
}

TINT APropInteractable::Unk7F08466C()
{
    return (m_iUnk1A0 ^ 2) == 0;
}

TINT APropInteractable::Unk7F084674()
{
    return (m_iUnk1A0 ^ 3) == 0;
}

TBOOL APropInteractable::Unk7F084694()
{
    TBOOL bResult = 0;
    if (m_iUnk1B6 >= 0) {
        bResult = TTRUE;
    } else {
        TBOOL b1 = TTRUE;
        if (!(m_oFlags1D0.m_au[0] & 0x20))
            b1 = TFALSE;
        if (b1) {
            TBOOL b2 = TTRUE;
            if (!(m_oFlags1D0.m_au[0] & 0x400))
                b2 = TFALSE;
            if (!b2)
                bResult = TTRUE;
            else {
                TBOOL b3 = TTRUE;
                if (!(m_oFlags1D0.m_au[0] & 0x4000))
                    b3 = TFALSE;
                if (!b3)
                    bResult = TTRUE;
            }
        }
    }
    return bResult;
}

TINT APropInteractable::Unk7F084664()
{
    // Not decompiled yet: the original is 0x6C bytes.
}

void APropInteractable::Unk7F082B04(const TVector4 &a_rcColour)
{
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_vUnk210 = a_rcColour;
}

void APropInteractable::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);
    if (m_pFilter1F4)
        m_pFilter1F4->Unk7F05BBDC(a_rcTransform);
    m_pFilter1F8->m_vUnk10 = m_vTranslation;
}

void APropInteractable::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);
    if (m_pFilter1F4)
        m_pFilter1F4->Unk7F05BEC0(m_vTranslation);
    m_pFilter1F8->m_vUnk10 = m_vTranslation;
}

TBOOL APropInteractable::Unk94(TINT a_iUnk)
{
    if (m_iUnk2D8 != 0)
        return 0;
    m_iUnk2D8 = a_iUnk;
    return 1;
}

void APropInteractable::Unk7F083758(TVector4 &a_rOut)
{
    ANTWorldEntity::Unk7F083758(a_rOut);
    TVector4 v(1.2f, 1.2f, 1.2f, 1.0f);
    a_rOut.Multiply(v);
}

void APropInteractable::Unk7F084714(TINT a_iUnk)
{
    if (a_iUnk) {
        m_iUnk1A0 = 0xA;
        m_fUnk1EC = 0.4f;
        TBOOL b = TTRUE;
        if (!(m_oFlags1D0.m_au[0] & 0x200000))
            b = TFALSE;
        if (b)
            Unk7F165CB4();
    } else {
        m_iUnk1A0 = a_iUnk;
    }
}

void APropInteractable::Unk7F084718()
{
    if (m_iUnk1B6 >= 0) {
        TFLOAT f = m_fUnk1C8;
        if (!(f > 0.0f)) {
            Unk7F166B04();
        } else {
            m_fUnk1CC = f;
            m_iUnk1A0 = 5;
        }
    } else {
        Unk7F084714(0);
    }
    TINT iFunc = m_iUnk340;
    if (iFunc) {
        TINT i = m_iUnk344;
        ((void (*)(APropInteractable *, TINT))iFunc)(this, i);
    }
}

void APropInteractable::Unk7F08461C(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x6C bytes.
}

TBOOL APropInteractable::Unk7F167960(TObject *a_pObject, TUnk7F153840Vector *a_pList)
{
    // Not decompiled yet: the original is 0x98 bytes.
}
TFLOAT APropInteractable::Unk7F08479C()
{
    // Not decompiled yet: the original is 0x148 bytes.
}

void APropInteractable::Unk7F165CB4()
{
    // Not decompiled yet: the original is 0x128 bytes.
}

void APropInteractable::Unk7F166B04()
{
    Unk7F166D54();
    TBOOL bSound = TFALSE;
    if (m_oFlags1D0.m_au[1] == 1) {
        ASoundManager::ms_pSingleton->Unk7F03CE84(0xBA, m_vTranslation.AsVector3(), -1.0f);
        bSound = TTRUE;
    }
    for (TINT i = 0; i < m_oClasses284.Size(); i++) {
        if (m_oClasses284.Data()[i]->IsA(&AProjectileGhostWail::ms_oClass)) {
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x81, m_vTranslation.AsVector3(), -1.0f);
            bSound = TTRUE;
        }
    }
    if (!bSound)
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x11D, m_vTranslation.AsVector3(), -1.0f);
    Unk7F165B70();
    TFLOAT f = Unk7F167690();
    m_fUnk1CC = f;
    if (!(f > 0.0f))
        Unk7F166C10();
    else
        m_iUnk1A0 = 6;
}
