// Unit 0x7F1304F4-0x7F131DDC (will be game/APropIgnitableBreakable.cpp):
// APropIgnitableBreakable (include/game/APropIgnitableBreakable.h).

#include <new>
// Nothing here uses them, but the original's .rodata has TRenderName.h's
// "[ERROR]" message and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APropIgnitableBreakable.h"
#include "game/TUnk80195670.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F021524.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F13ED24.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASoundManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"

extern TPString8 lbl_80196F90 __asm__("lbl_80196F90");
extern TPString8 lbl_80197230 __asm__("lbl_80197230");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(APropIgnitableBreakable, APropBreakable, 0x10000, 16);

APropIgnitableBreakable::APropIgnitableBreakable()
    : m_fUnk2A0(0.0f), m_fUnk2A4(5.0f), m_iUnk2A8(0), m_iUnk2AC(0),
      m_strUnk2B0(lbl_80196F90), m_strUnk2B4(lbl_80197230), m_fUnk2BC(0.3f), m_pUnk2C0(TNULL),
      m_pUnk2C4(TNULL), m_iUnk2CC(-1), m_bUnk2D8(0), m_iSoundHandle(-1), m_iUnk2E0(1), m_iUnk2E4(0)
{
    m_fUnk254 = m_vUnk70.y;
    m_fUnk250 = m_vUnk70.x;
    m_fUnk184 = 0.0f;
    m_iUnk204 = 1;
    m_vUnk170 = TVector4::VEC_ZERO;
}

APropIgnitableBreakable::~APropIgnitableBreakable()
{
    AModelInstance *pModel = m_pUnk2C8.Get();
    if (pModel) {
        m_pUnk2C8 = (AModelInstance *)TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    Unk7F131BDC(0);
}

void APropIgnitableBreakable::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TFLOAT fDistSq = TVector4::DistanceSq(TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation);
    TINT iNear = fDistSq <= 400.0f;
    if (iNear == 0) {
        Unk7F131BDC(0);
    } else if (m_iUnk2A8 == 1) {
        Unk7F131BDC(1);
    }
    Unk7F13159C();
    switch (m_iUnk2A8) {
    case 1: {
        TINT iType = m_iUnk2AC;
        if (iType != 0) {
        if (iType >= 0) {
        if (iType <= 2) {
            TINT iExpired = m_fUnk2A0 <= 0.0f;
            if (iExpired == 0) {
                m_fUnk2A0 -= a_fDeltaTime;
            } else {
                m_fUnk2A0 = 0.0f;
                if (iType != 1) {
                    if (iType == 2) {
                        Unk96();
                        m_iUnk2A8 = 0;
                        Unk7F13116C();
                    }
                } else {
                    m_iUnk2A8 = 0;
                    Unk7F13116C();
                }
            }
        }
        }
        }
        break;
    }
    case 0:
        break;
    }
    APropBreakable::Unk7F082B5C(a_fDeltaTime);
}

void APropIgnitableBreakable::Unk7F083C50()
{
    if (m_pUnk2C8)
        m_pUnk2C8->Unk7F05D8B4();
}

void APropIgnitableBreakable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TPString8 oIgniteType;
    a_pProperties->Unk7F069F8C(oIgniteType, "IgniteType");
    const TString8 *pType = &TPString8::ms_sEmpty;
    if (oIgniteType.m_pPtr)
        pType = &oIgniteType.m_pPtr->m_oString;
    m_iUnk2AC = Unk7F1312BC(pType->m_pBuffer);

    const char *szState;
    a_pProperties->Unk7F069ED8(szState, "IgniteState");
    m_iUnk2A8 = Unk7F131324(szState);
    a_pProperties->Unk7F069C10(m_fUnk2A4, "IgniteTime");
    a_pProperties->Unk7F069CC4(m_iUnk2E0, "TriggerOnce");

    if (a_pProperties->Unk7F069F8C(m_strUnk2B0, "FireType") == 0)
        m_strUnk2B0 = lbl_80196F90;
    if (a_pProperties->Unk7F069F8C(m_strUnk2B4, "SmokeType") == 0)
        m_strUnk2B4 = lbl_80197230;
    if (a_pProperties->Unk7F069F8C(m_strUnk2B8, "SmokeOffType") == 0) {
        m_strUnk2B8 = m_strUnk2B4;
    }
    if (a_pProperties->Unk7F069C10(m_fUnk2BC, "SmokeOffset") == 0)
        m_fUnk2BC = 0.3f;

    TFLOAT fOffsetX;
    TFLOAT fOffsetY;
    if (a_pProperties->Unk7F069C10(fOffsetX, "GlowSize") == 0)
        fOffsetX = 0.5f;
    if (a_pProperties->Unk7F069C10(fOffsetY, "GlowOffset") == 0)
        fOffsetY = 0.5f;

    TPString8 oModelName;
    if (a_pProperties->Unk7F069F8C(oModelName, "GlowModel") == 1) {
        const TString8 *pName = &oModelName.GetString8();
        if (pName->m_iStrLen > 0) {
            AModelInstance *pModel = lbl_801958A0->Unk7F05F25C(*pName);
            m_pUnk2C8 = pModel;
            m_pUnk2C8->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_pUnk2C8->Unk7F05C010(0);
            m_pUnk2C8->Unk7F05C808();
            m_pUnk2C8->m_uiUnk14 |= 0x10;
            TVector4 vZero;
            vZero.x = 0.0f;
            vZero.y = 0.0f;
            vZero.z = 0.0f;
            vZero.w = fOffsetX * 0.5f + fOffsetY;
            m_pUnk2C8->Unk7F05D2F0(vZero);
            vZero.x = fOffsetX;
            vZero.y = fOffsetY;
            vZero.z = fOffsetX;
            vZero.w = 1.0f;
            m_pUnk2C8->m_vUnk20 = vZero;
        }
    }
    APropBreakable::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069F8C(m_strUnk2D0, "AnimationOnIgnite");
    a_pProperties->Unk7F069F8C(m_strUnk2D4, "AnimationOnPutOut");

    TRef<AModelInstance> oRef;
    if (m_pAnimD0)
        oRef = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
    TString8 oBone("flame", 0);
    m_iUnk2CC = oRef->Unk7F05C16C(oBone);

    oModelName.Release(TNULL);
    oIgniteType.Release(TNULL);
}

void APropIgnitableBreakable::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    switch (a_iUnk) {
    case 6:
    case 7:
        if (m_iUnk2A8 == 1)
            break;
        if (m_iUnk2E0 != 0 && (m_iUnk2E0 != 1 || m_iUnk2E4 != 0))
            break;
        Unk97();
        m_iUnk2E4 = 1;
        break;
    case 0x22: {
        TINT iState = m_iUnk2A8;
        if (iState != 1)
            break;
        if (m_iUnk2E0 != 0 && (m_iUnk2E0 != 1 || m_iUnk2E4 != 0))
            break;
        Unk7F13116C();
        m_iUnk2E4 = iState;
        break;
    }
    }
}

void APropIgnitableBreakable::Unk96()
{
    APropBreakable::Unk96();
    Unk7F131BDC(0);
}

void APropIgnitableBreakable::Unk97()
{
    Unk7F131388();
    Unk7F131AFC();
    Unk7F131810(0);
    m_iUnk2A8 = 1;
    m_fUnk2A0 = m_fUnk2A4;
    Unk7F131BDC(1);
    Unk7F131274();
    Unk7F131B44(&m_strUnk2D0);
}

void APropIgnitableBreakable::Unk7F13116C()
{
    Unk7F1317B4();
    Unk7F131AFC();
    Unk7F131810(1);
    m_iUnk2A8 = 0;
    m_fUnk2A0 = 0.0f;
    Unk7F131274();
    Unk7F131BDC(0);
    Unk7F131B44(&m_strUnk2D4);
}

// The two lookup tables used by Unk7F1312BC and Unk7F131324.
static const TCHAR *s_aAPropIgnitableBreakableIgniteTypes[] = {
    "LIGHTABLE_FOREVER", "LIGHTABLE_NO_DESTROY", "LIGHTABLE_DESTROY"
};
static const TCHAR *s_aAPropIgnitableBreakableIgniteStates[] = {
    "NOT_IGNITED", "IGNITED"
};

void APropIgnitableBreakable::Unk7F082814(TBOOL a_bOn)
{
    ANTWorldEntity::Unk7F082814(a_bOn);
    if (a_bOn == 0) {
        if (m_pUnk2C0)
            Unk7F1317B4();
        if (m_pUnk2C4)
            Unk7F131AFC();
    } else if (m_iUnk2A8 == 1) {
        Unk7F131810(0);
        Unk7F131388();
    } else {
        Unk7F131810(1);
    }
}

void APropIgnitableBreakable::Unk7F131274()
{
    if (Unk7F13F218())
        Unk7F13F230(this);
}

TINT APropIgnitableBreakable::Unk7F1312BC(const char *a_pName)
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(s_aAPropIgnitableBreakableIgniteTypes[i], a_pName, -1) == 0)
            return i;
    }
    return 4;
}

TINT APropIgnitableBreakable::Unk7F131324(const char *a_pName)
{
    const TCHAR **pNames = s_aAPropIgnitableBreakableIgniteStates;
    for (TINT i = 0; i < 2; i++) {
        if (TStringManager::String8CompareNoCase(pNames[i], a_pName, -1) == 0)
            return i;
    }
    return 3;
}

void APropIgnitableBreakable::Unk7F131388()
{
    if (m_pUnk2C0)
        return;
    TMatrix44 m;
    TVector4 vPos;
    if (m_iUnk2CC != -1) {
        m = TMatrix44::IDENTITY;
        TRef<AModelInstance> oRef;
        if (m_pAnimD0)
            oRef = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
        oRef->Unk7F05C25C(m_iUnk2CC, m);
        vPos = m_vTranslation;
        vPos.w -= Unk7F084640()->y;
    } else {
        vPos = m_vTranslation;
        vPos.w -= 0.0f;
    }
    if (m_pUnk2C8) {
        m_pUnk2C8->Unk7F05BEC0(vPos);
        m_pUnk2C8->Unk7F05C010(1);
    }
    m_pUnk2C0 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_strUnk2B0, vPos, TVector4::VEC_NEGY, 1);
}

void APropIgnitableBreakable::Unk7F13159C()
{
    if (m_iUnk2CC == -1 || (m_pUnk2C0 == TNULL && m_pUnk2C4 == TNULL))
        return;
    TMatrix44 m;
    m = TMatrix44::IDENTITY;
    TRef<AModelInstance> oRef;
    if (m_pAnimD0)
        oRef = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
    oRef->Unk7F05C25C(m_iUnk2CC, m);
    TVector4 vPos = m_vTranslation;
    if (m_pUnk2C8)
        m_pUnk2C8->Unk7F05BEC0(vPos);
    if (m_pUnk2C0)
        m_pUnk2C0->m_vPosition = vPos;
    if (m_pUnk2C4) {
        if (m_iUnk2A8 == 1)
            vPos.w -= m_fUnk2BC;
        m_pUnk2C4->m_vPosition = vPos;
    }
}

void APropIgnitableBreakable::Unk7F1317B4()
{
    if (m_pUnk2C0) {
        m_pUnk2C0->Unk7F22CF48(0, 1);
        m_pUnk2C0 = TNULL;
    }
    if (m_pUnk2C8)
        m_pUnk2C8->Unk7F05C010(0);
}

void APropIgnitableBreakable::Unk7F131810(TBOOL a_bUnk)
{
    TBOOL bIgnite = a_bUnk;
    TRef<AModelInstance> oRef;
    if (m_pAnimD0)
        oRef = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
    TString8 oBone("flame", 0);
    TINT iBone = oRef->Unk7F05C16C(oBone);
    TVector4 vPos;
    if (iBone != -1) {
        TMatrix44 m(TMatrix44::IDENTITY);
        TRef<AModelInstance> oRefBone;
        if (m_pAnimD0)
            oRefBone = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
        oRefBone->Unk7F05C25C(iBone, m);
        vPos = m_vTranslation;
        vPos.w -= Unk7F084640()->y;
    } else {
        vPos = m_vTranslation;
    }
    if (bIgnite) {
        if (m_iUnk2A8 == 1)
            vPos.w -= m_fUnk2BC;
        m_pUnk2C4 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_strUnk2B4, vPos, TVector4::VEC_NEGY, 1);
    } else {
        m_pUnk2C4 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_strUnk2B8, vPos, TVector4::VEC_NEGY, 1);
    }
}

void APropIgnitableBreakable::Unk7F131AFC()
{
    if (m_pUnk2C4) {
        m_pUnk2C4->Unk7F22CF48(0, 1);
        m_pUnk2C4 = TNULL;
    }
}

void APropIgnitableBreakable::Unk7F131B44(TPString8 *a_pName)
{
    if (m_bUnk2D8)
        return;
    const TString8 *pName = &a_pName->GetString8();
    if (pName->m_iStrLen > 0) {
        m_bUnk2D8 = 1;
        ((AAnimatableObject *)m_pAnimD0)->KillAllAnimations();
        Unk7F13DC64(*a_pName, 1.0f, 0);
    }
}

void APropIgnitableBreakable::Unk7F131BDC(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        if (m_iSoundHandle == -1)
            m_iSoundHandle = ASoundManager::ms_pSingleton->Unk7F03CE84(0xA4, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSoundHandle != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSoundHandle);
        m_iSoundHandle = -1;
    }
}

void APropIgnitableBreakable::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk2E0 == 0 || (m_iUnk2E0 == 1 && m_iUnk2E4 == 0)) {
        if (m_iUnk2A8 != 1)
            Unk97();
        else
            Unk7F13116C();
        m_iUnk2E4 = 1;
    }
}

// The original emits this after the static initialiser: it is inline.
inline TBOOL APropIgnitableBreakable::Unk7F084694()
{
    return m_iUnk2A8 != 1;
}
