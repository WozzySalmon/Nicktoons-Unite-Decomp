// Unit 0x7F124A04-0x7F1277E8 (will be game/APropBomb.cpp): APropBomb, the
// bubble bomb thrown by the bubble wand.
#include <new>
// These headers' inline functions leave strings in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "game/TUnk800745AC.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TArray.h"
#include "game/APropBomb.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObject.h"
#include "game/APlankton.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "game/ASoundManager.h"
#include "game/TUnk801956B8.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F1277E8.h"
#include "game/TUnk80197CFC.h"
#include "game/TUnk7F127678.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/APlayerEntity.h"
#include "game/ANTCharEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEnemy.h"
#include "game/AIceCube.h"
#include "game/APropInteractable.h"

extern TPString8 g_strUnk80196BE4 __asm__("lbl_80196BE4");

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TFLOAT Unk7F312518(TFLOAT a_fUnk) __asm__("fn_7F312518");

extern TPString8 g_strUnk80196E94 __asm__("lbl_80196E94");

extern TPString8 g_strUnk80196E98 __asm__("lbl_80196E98");

static const TFLOAT s_fPickupScale0 = 0.9f;

static const TFLOAT s_fPickupScale1 = 0.65f;

static const TFLOAT s_fPickupScale2 = 0.05f;

TDEFINE_CLASS(APropBomb, APropPickupable, 0x10000, 16);

APropBomb::APropBomb()
    : APropPickupable(s_fPickupScale0, 0, 1, s_fPickupScale1, s_fPickupScale2)
    , m_iUnk250(-1)
    , m_iUnk254(0)
{
    m_iUnk278 = 0;
    m_fUnk270 = 0.0f;
    m_fUnk274 = 1.0f;
    m_vUnk280.Set(0.2f, 0.2f, 0.2f, 1.0f);
    Unk7F082B04(m_vUnk280);
    Unk7F126BB4(g_strUnk80196BE4);
    Unk7F126998();

    m_oRef260 = lbl_801958A0->Unk7F05F25C(TString8("bubblebombglow", 0));
    m_oRef260->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oRef260->Unk7F05C010(0);
    m_oRef260->Unk7F05C808();
    m_oRef260->m_uiUnk14 |= 0x10;
    m_oRef264 = lbl_801958A0->Unk7F05F25C(TString8("bubblebomboff", 0));
    m_oRef264->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oRef264->Unk7F05C010(0);
    m_oRef264->Unk7F05C808();
    m_oRef264->m_uiUnk14 |= 0x10;
    m_aRefs268[0] = lbl_801958A0->Unk7F05F25C(TString8("fx_bubblebombwave", 0));
    m_aRefs268[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_aRefs268[0]->Unk7F05C010(0);
    m_aRefs268[0]->Unk7F05C808();
    m_aRefs268[1] = lbl_801958A0->Unk7F05F25C(TString8("fx_bubblebombwave", 0));
    m_aRefs268[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_aRefs268[1]->Unk7F05C010(0);
    m_aRefs268[1]->Unk7F05C808();
    Unk7F0823C4(TFALSE);
}

APropBomb::~APropBomb()
{
    if (m_pAnimD0) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pAnimD0);
        m_pAnimD0 = TNULL;
    }
    if (m_oRef260) {
        AModelInstance *pModel = m_oRef260.Get();
        m_oRef260 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oRef264) {
        AModelInstance *pModel = m_oRef264.Get();
        m_oRef264 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_aRefs268[0]) {
        AModelInstance *pModel = m_aRefs268[0].Get();
        m_aRefs268[0] = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_aRefs268[1]) {
        AModelInstance *pModel = m_aRefs268[1].Get();
        m_aRefs268[1] = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void APropBomb::Unk92(TINT a_iUnk)
{
    m_iUnk278 = a_iUnk;
    m_fUnk258 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk4C;
    if (a_iUnk == 1) {
        m_iUnk254 = 2;
        m_fUnk258 += 2.0f;
    } else {
        m_iUnk254 = 1;
    }
    m_vUnk170 = TVector4::VEC_ZERO;
    m_iUnk204 = 0;
    m_iUnk198 = 1;
    Unk7F0823C4(TTRUE);
    Unk7F082B04(m_vUnk280);
    m_pUnk20->m_vUnk20 = m_vUnk280;
}

void APropBomb::Unk93()
{
    m_iUnk254 = 0;
    Unk7F08461C(0);
    m_pUnk20->m_iUnk38 = 0;
    m_oRef260->Unk7F05C010(0);
    m_oRef264->Unk7F05C010(0);
    Unk7F0823C4(TFALSE);
}

void APropBomb::Unk7F1253F8()
{
    if (m_iUnk254 == 2)
        m_iUnk278 = 0;
    m_iUnk254 = 4;
    m_iUnk198 = 0;
    m_pUnk20->m_iUnk38 = TUnk80197CFC::ms_iFlags;
}

// The bomb's update. States 1 and 2 grow the bomb (2 is the big bomb, 1.8
// times the size) until it is armed; 4 and 5 tick and pulse the glow; 6
// explodes (effects, the scorch decal under it, the players' rumble and the
// sound); 7 fades the scorch rings; 8 hands the bomb back to its manager.
void APropBomb::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk254 != 0)
        APropPickupable::Unk7F082B5C(a_fDeltaTime);
    if (m_iUnk254 != 3)
        m_fUnk258 -= a_fDeltaTime;

    switch (m_iUnk254) {
    case 1: {
        if (!(m_fUnk258 <= 7.8f)) {
            TFLOAT fScale = 1.0f;
            TFLOAT fAnim = 1.0f;
            if (!(m_fUnk258 >= 8.0f)) {
                fScale = (8.0f - m_fUnk258) * 5.000005f;
                if (!(m_fUnk258 <= 7.9f))
                    fAnim = (8.0f - m_fUnk258) * 10.00001f;
            }
            m_fUnk270 = fScale * 0.75f + 0.25f;
            if (!(m_fUnk270 <= 0.0f)) {
                Unk7F08461C(1);
                m_oRef260->Unk7F05C010(1);
                m_pAnimD0->GetModelRef()->SetUnk20(TVector4(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f));
                m_pAnimD0->GetModelRef()->Unk7F05C5A0(fAnim);
                m_oRef260->m_vUnk20 = TVector4(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f);
                Unk7F082B04(m_vUnk280 * m_fUnk270);
                m_pUnk20->m_vUnk20 = m_vUnk280 * m_fUnk270;
            } else {
                Unk7F08461C(0);
            }
        } else {
            Unk7F08461C(1);
            m_pAnimD0->GetModelRef()->SetUnk20(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
            m_pAnimD0->GetModelRef()->Unk7F05C5A0(1.0f);
            m_oRef260->m_vUnk20 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
            m_pUnk20->m_iUnk38 = TUnk80197CFC::ms_iFlags;
            m_iUnk254 = 4;
            m_iUnk198 = 0;
            m_fUnk270 = 1.0f;
        }
        break;
    }
    case 2: {
        if (!(m_fUnk258 <= 7.8f)) {
            TFLOAT fScale = 1.0f;
            TFLOAT fAnim = 1.0f;
            if (!(m_fUnk258 >= 10.0f)) {
                fScale = (10.0f - m_fUnk258) * 0.4545455f;
                if (!(m_fUnk258 <= 8.9f))
                    fAnim = (10.0f - m_fUnk258) * 0.9090906f;
            }
            m_fUnk270 = (fScale * 0.75f + 0.25f) * 1.8f;
            if (!(m_fUnk270 <= 0.0f)) {
                Unk7F08461C(1);
                m_oRef260->Unk7F05C010(1);
                m_pAnimD0->GetModelRef()->SetUnk20(TVector4(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f));
                m_pAnimD0->GetModelRef()->Unk7F05C5A0(fAnim);
                m_oRef260->m_vUnk20 = TVector4(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f);
                Unk7F082B04(m_vUnk280 * m_fUnk270);
                m_pUnk20->m_vUnk20 = m_vUnk280 * m_fUnk270;
            } else {
                Unk7F08461C(0);
            }
        } else {
            Unk7F08461C(1);
            m_pAnimD0->GetModelRef()->SetUnk20(TVector4(1.8f, 1.8f, 1.8f, 1.0f));
            m_pAnimD0->GetModelRef()->Unk7F05C5A0(1.0f);
            m_oRef260->m_vUnk20 = TVector4(1.8f, 1.8f, 1.8f, 1.0f);
            Unk7F082B04(m_vUnk280 * 1.8f);
            m_pUnk20->m_vUnk20 = m_vUnk280 * 1.8f;
            m_iUnk254 = 3;
            m_fUnk270 = 1.8f;
        }
        break;
    }
    case 4:
        Unk7F126804();
        if (!(m_fUnk258 >= 2.0f))
            m_iUnk254 = 5;
        break;
    case 5:
        Unk7F126804();
        if (!(m_fUnk258 <= 0.0f)) {
            TFLOAT fAnim = 1.0f;
            TFLOAT fScale;
            if (!(m_fUnk258 <= 1.0f)) {
                fAnim = 2.0f - m_fUnk258;
                fScale = fAnim * 0.39999998f + 0.5f;
            } else {
                TFLOAT fPulse = 0.9f;
                fScale = (Unk7F312518(m_fUnk258 * (lbl_801984D0 * 4.0f)) * 0.1f + fPulse) * fPulse;
            }
            if (m_iUnk278 == 1)
                fScale *= 1.8f;
            if (!(fScale <= 0.0f)) {
                m_oRef264->Unk7F05C010(1);
                m_oRef264->m_vUnk20 = TVector4(fScale, 0.13f, fScale, 1.0f);
                m_oRef264->Unk7F05C5A0(fAnim);
            } else {
                m_oRef264->Unk7F05C010(0);
            }
        } else {
            m_iUnk254 = 6;
        }
        break;
    case 6: {
        if (m_iUnk278 == 1) {
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(g_strUnk80196E98, m_vTranslation, TVector4::VEC_NEGY, 1);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(g_strUnk80196E94, m_vTranslation + TVector4::VEC_NEGY * 1.8f * 0.2f,
                                                     TVector4::VEC_NEGY, 1);
        } else {
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(g_strUnk80196E98, m_vTranslation, TVector4::VEC_NEGY, 1);
        }
        TVector4 vPos;
        TVector4 vNormal;
        TFLOAT fDistance = 3.0f;
        void *pFilter = m_pUnk20;
        TVector4 vStart = m_vTranslation + TVector4::VEC_NEGY;
        if (TUnk801958E8::ms_pSingleton->Unk7F063950(fDistance, pFilter, &vStart, &vPos, &vNormal) == 1) {
            if (!(TMath::Abs(vNormal.Unk7F299154(TVector4::VEC_POSZ)) >= 0.9f)) {
                vNormal.Negate3(vNormal);
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.Unk7F2933F8(vNormal, TVector4::VEC_POSZ);
                TVector4 vUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);
                oMatrix.AsBasisVector4(BASISVECTOR_UP) = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
                vUp.Negate3(vUp);
                oMatrix.SetBasisVector4(BASISVECTOR_FORWARD, vUp);
                vPos.y += -0.02f;
                oMatrix.GetTranslation() = vPos;
                m_aRefs268[0]->Unk7F05BBDC(oMatrix);
                m_aRefs268[0]->Unk7F05C5A0(0.0f);
                m_aRefs268[0]->Unk7F05C010(1);
                if (m_iUnk278 == 1) {
                    m_aRefs268[1]->Unk7F05BBDC(oMatrix);
                    m_aRefs268[1]->Unk7F05C5A0(0.0f);
                    m_aRefs268[1]->Unk7F05C010(1);
                }
                m_fUnk274 = 1.0f - fDistance * 0.33333334f;
            } else {
                m_aRefs268[0]->Unk7F05C010(0);
                m_aRefs268[1]->Unk7F05C010(0);
            }
        } else {
            m_aRefs268[0]->Unk7F05C010(0);
            m_aRefs268[1]->Unk7F05C010(0);
        }
        Unk7F08461C(0);
        m_pUnk20->m_iUnk38 = 0;
        m_oRef264->Unk7F05C010(0);
        m_oRef260->Unk7F05C010(0);
        m_iUnk198 = 0;
        m_iUnk254 = 7;
        Unk7F126EE8();
        if (TUnk80195D14::IsSingletonCreated() == TTRUE) {
            TUnk80195D14 *pManager = TUnk80195D14::ms_pSingleton;
            for (TINT i = 0; i < 4; i++) {
                APlayerEntity *pPlayer = pManager->m_apPlayers[i];
                if (pPlayer)
                    TUnk801956B8::ms_pSingleton->Unk7F02F6F4(pPlayer->m_pUnk318, 0, 2, 1, 0);
            }
        }
        // A cast, not AsVector3: through the inline the address goes into a
        // register that GCSE then sets on the paths that skip the decal too.
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x99, *(const TVector3 *)&vPos, -1.0f);
        break;
    }
    case 7: {
        TFLOAT fStart = -0.5f;
        TFLOAT fEnd = -0.15f;
        TFLOAT fStart2 = -0.125f;
        TFLOAT fEnd2 = -0.248f;
        if (m_iUnk278 == 1) {
            fStart *= 2.0f;
            fEnd *= 2.0f;
            fEnd2 *= 2.0f;
            fStart2 *= 2.0f;
        }
        if (!(m_fUnk258 <= fStart)) {
            TFLOAT fTime = m_fUnk258 - fStart;
            if (!(m_fUnk258 >= fEnd))
                m_aRefs268[0]->Unk7F05C5A0(fTime / (fEnd - fStart) * m_fUnk274);
            else
                m_aRefs268[0]->Unk7F05C5A0(1.0f);
            TFLOAT fRatio = fTime / -fStart;
            TFLOAT fScale = (1.0f - fRatio) * 2.9f + 0.1f;
            if (m_iUnk278 == 1)
                fScale *= 1.8f;
            m_aRefs268[0]->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
            if (m_iUnk278 != 0 && !(m_fUnk258 >= fStart2)) {
                if (!(m_fUnk258 >= fEnd2))
                    m_aRefs268[1]->Unk7F05C5A0(fTime / (fEnd2 - fStart) * m_fUnk274);
                else
                    m_aRefs268[1]->Unk7F05C5A0(1.0f);
                fRatio = fTime / (fStart2 - fStart);
                TFLOAT fScale2 = (1.0f - fRatio) * 2.9f + 0.1f;
                if (m_iUnk278 == 1)
                    fScale2 *= 1.8f;
                m_aRefs268[1]->m_vUnk20 = TVector4(fScale2, fScale2, fScale2, 1.0f);
            }
        } else {
            m_aRefs268[0]->Unk7F05C010(0);
            m_aRefs268[1]->Unk7F05C010(0);
            m_iUnk254 = 8;
        }
        break;
    }
    case 8:
        TUnk7F1277E8Base::ms_pSingleton->Unk7F127998(this);
        break;
    }
    Unk7F126DE0();
}

void APropBomb::Unk7F126804()
{
    if (m_iUnk180 == 0)
        return;
    if (m_vUnk170.MagnitudeSq() <= 0.01f)
        return;
    TUINT32 iCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &iCount,
            TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk60, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < iCount; i++) {
        ANTWorldEntity *pEntity = AEntityHashResultAt(aResults, i).m_pEntity;
        if (pEntity->Unk7F0846BC() && !pEntity->Unk7F084688()) {
            if (pEntity->IsA(&APlankton::ms_oClass) == TTRUE && pEntity->Unk7F084624() == 0x77)
                pEntity->Unk7F0836B8(*static_cast<TObject *>(this), &m_vTranslation, TNULL, TNULL);
            else if (((ANTCharEntity *)pEntity)->m_iUnk2B4 == 0) {
                m_fUnk258 = 0.0f;
                m_iUnk254 = 6;
            }
        }
    }
}

void APropBomb::Unk7F126998()
{
    if (!m_pUnk20) {
        m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), TUnk80197CFC::ms_iFlags);
        TUINT32 iSet = (TUINT32)m_pAnimD0->GetModelRef()->m_pUnk18->m_pCollision;
        if (iSet != 0) {
            TUnk7F067DE0 *pList = new TUnk7F067DE0();
            pList->Unk7F067E24((TUnk7F067434 *)iSet, (TUnk7F0674F8 *)m_pAnimD0->GetModelRef()->m_pUnk04);
            m_pUnk20->m_pList = pList;
        } else {
            m_pUnk20->m_vUnk20 = *Unk7F084640();
        }
    }
    m_pUnk20->m_iUnk38 = 0;
}

void APropBomb::Unk7F126BB4(TPString8 &a_rName)
{
    TUnk80195678 *pTable = TUnk80195678::ms_pSingleton;
    void *pFound = pTable->Unk7F021938(&a_rName);
    if (pFound == TNULL)
        m_pAnimD0 = (AAnimatableObject *)pTable->Unk7F021524(a_rName.GetString8().m_pBuffer, m_iUnk25C, 0);
    else
        m_pAnimD0 = (AAnimatableObject *)pTable->Unk7F02149C(pFound, m_iUnk25C, 0);
    Unk7F086BE0(m_pAnimD0);
    m_pAnimD0->GetModelRef()->Unk7F05C808();
}

void APropBomb::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);
    Unk7F126DE0();
}

void APropBomb::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);
    Unk7F126DE0();
}

void APropBomb::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    if (m_pAnimD0)
        m_pAnimD0->Unk7F021188(a_iUnk);
}

void APropBomb::Unk7F083C50()
{
    ANTWorldEntityAnimated::Unk7F083C50();
    m_oRef260->Unk7F05D8B4();
    m_oRef264->Unk7F05D8B4();
}

void APropBomb::Unk7F126DE0()
{
    TVector4 vPosition = Unk7F083F24().AsBasisVector4(BASISVECTOR_UP);
    vPosition.Multiply(m_fUnk270 * -0.2f);
    vPosition = GetTranslation() + vPosition;
    m_oRef260->Unk7F05BEC0(vPosition);
    m_oRef264->Unk7F05BEC0(vPosition);
}

// A function the original linker dropped left 0.0f, -0.5f and 1.0f here.
static TSTRIPPED TFLOAT APropBomb_StrippedConstants(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return -0.5f;
    return 1.0f;
}

void APropBomb::Unk7F126EE8()
{
    TINT iUnk;
    TINT iType;
    TFLOAT fRadius;
    if (m_iUnk278 == 0) {
        iUnk = 0x20;
        iType = 0x6B;
        fRadius = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk58;
    } else {
        iUnk = 0x21;
        iType = 0x6C;
        fRadius = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk5C;
    }
    TUnk7F127678 oCallback(this);
    TUINT32 iCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &iCount, fRadius,
                                                                          &oCallback, 0, 500, 0);
    TArray<ANTWorldEntity *> oEntities(iCount, iCount);
    oEntities.SetNumElements(iCount);
    for (TUINT32 i = 0; i < iCount; i++)
        oEntities[i] = aResults[i].m_pEntity;
    if (iCount != 0) {
        for (TUINT32 i = 0; i < iCount; i++) {
            ANTWorldEntity *pEntity = oEntities[i];
            TObject &rObject = *pEntity;
            if (pEntity->Unk7F084614() == 1) {
                if (rObject.IsA(&AEnemy::ms_oClass) == TTRUE || rObject.IsA(&APropInteractable::ms_oClass) == TTRUE)
                    pEntity->Unk7F084650(static_cast<TObject *>(this), iUnk, &m_vTranslation);
                else if (rObject.IsA(&APlayerEntity::ms_oClass) == TTRUE && pEntity == m_pUnk194) {
                    pEntity->Unk7F084650(static_cast<TObject *>(this), 0x6D, &m_vTranslation);
                    ((APlayerEntity *)pEntity)->Unk7F0A4FAC();
                } else
                    pEntity->Unk7F084650(static_cast<TObject *>(this), iType, &m_vTranslation);
            }
        }
    }
}

void APropBomb::Unk7F127234(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        m_pUnk20->m_iUnk38 = TUnk80197CFC::ms_iFlags & ~0x10;
    } else {
        m_pUnk20->m_iUnk38 = 0;
    }
}

TBOOL APropBomb::Unk7F127260(ANTWorldEntity *a_pEntity) const
{
    TBOOL bResult = TFALSE;
    if (a_pEntity->IsA(&AEnemy::ms_oClass) == TTRUE || a_pEntity->IsA(&APropInteractable::ms_oClass) == TTRUE)
        bResult = TTRUE;
    return bResult;
}

void APropBomb::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ANTWorldEntity *pOther = m_pUnk208;
    if (pOther && !pOther->IsA(&APlankton::ms_oClass)) {
        if (!Unk7F127260(pOther) || Unk7F127424() == TTRUE)
            return;
        if (a_iUnk == 0x6E) {
            m_iUnk254 = 6;
            m_fUnk258 = 0.0f;
        }
    }
    APropPickupable::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

TBOOL APropBomb::Unk7F0846A4(ANTWorldEntity *)
{
    switch (m_iUnk254) {
    case 1:
    case 4:
    case 5:
        return Unk86() ^ 1;
    default:
        return TFALSE;
    }
}

TBOOL APropBomb::Unk7F127424() const
{
    switch (m_iUnk254) {
    case 6:
    case 7:
    case 8:
        return TTRUE;
    }
    return TFALSE;
}

void APropBomb::Unk7F127444()
{
    m_fUnk258 = 1.0f;
    m_iUnk254 = 4;
    Unk7F08461C(0);
    m_oRef260->Unk7F05C010(0);
    m_oRef264->Unk7F05C010(0);
    m_aRefs268[0]->Unk7F05C010(0);
    m_aRefs268[1]->Unk7F05C010(0);
}

void APropBomb::Unk7F1274CC()
{
    m_fUnk258 = 0.0f;
    m_iUnk254 = 6;
    m_pUnk20->m_iUnk38 = 0;
}

TVector4 APropBomb::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (!(a_rcVec.y <= 0.0f)) {
        TVector4 vDir = ((ANTWorldEntity *)a_pMotor->m_pUnk0C)->GetTranslation() - GetTranslation();
        vDir.NormaliseXZ();
        return vDir;
    }
    return TVector4::VEC_ZERO;
}

// Another dropped function left -1.0f here.
static TSTRIPPED TFLOAT APropBomb_StrippedMinusOne() { return -1.0f; }

inline TBOOL APropBomb::Unk90() { return TTRUE; }

inline void APropBomb::Unk84(TINT) { }

inline TBOOL TUnk7F127678::Unk1(ANTWorldEntity *a_pEntity)
{
    if (m_pBomb == a_pEntity)
        return TFALSE;
    if (a_pEntity->IsA(&APlayerEntity::ms_oClass) == TTRUE) {
        if (((APlayerEntity *)a_pEntity)->m_pUnk320 == m_pBomb)
            return TTRUE;
    } else if (a_pEntity->IsA(&AEnemy::ms_oClass) == TTRUE || a_pEntity->IsA(&AIceCube::ms_oClass) ||
               a_pEntity->IsA(&APropInteractable::ms_oClass)) {
        return TTRUE;
    }
    return TFALSE;
}
