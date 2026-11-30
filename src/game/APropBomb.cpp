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
#include "toshi/TRef.h"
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
#include "game/TUnk801959A0.h"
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
extern void Unk7F0A4FAC(ANTWorldEntity *a_pEntity) __asm__("fn_7F0A4FAC");
extern TPString8Static g_strUnk80196E94 __asm__("lbl_80196E94");
extern TPString8Static g_strUnk80196E98 __asm__("lbl_80196E98");

static const TFLOAT s_fPickupScale0 = 0.9f;
static const TFLOAT s_fPickupScale1 = 0.65f;
static const TFLOAT s_fPickupScale2 = 0.05f;
static const TFLOAT s_fBombZero = 0.0f;
static const TFLOAT s_fBombOne = 1.0f;
static const TFLOAT s_fBombGlow = 0.2f;

TDEFINE_CLASS(APropBomb, APropPickupable, 0x10000, 16);

APropBomb::APropBomb()
    : APropPickupable(0, 1, s_fPickupScale0, s_fPickupScale1, s_fPickupScale2)
    , m_iUnk250(-1)
    , m_iUnk254(0)
{
    const TFLOAT fZero = s_fBombZero;
    const TFLOAT fOne = s_fBombOne;
    const TFLOAT fGlow = s_fBombGlow;
    TVector4 *pVec = &m_vUnk280;
    m_iUnk278 = 0;
    m_fUnk274 = fOne;
    m_fUnk270 = fZero;
    pVec->x = fGlow;
    pVec->z = fGlow;
    pVec->y = fGlow;
    Unk7F082B04(*pVec);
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
    AModelInstance *pModel;
    if (m_pAnimD0) {
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pAnimD0);
        m_pAnimD0 = TNULL;
    }
    pModel = m_oRef260;
    m_oRef260 = TNULL;
    if (pModel)
        lbl_801958A0->Unk7F05F410(pModel);
    pModel = m_oRef264;
    m_oRef264 = TNULL;
    if (pModel)
        lbl_801958A0->Unk7F05F410(pModel);
    pModel = m_aRefs268[0];
    m_aRefs268[0] = TNULL;
    if (pModel)
        lbl_801958A0->Unk7F05F410(pModel);
    pModel = m_aRefs268[1];
    m_aRefs268[1] = TNULL;
    if (pModel)
        lbl_801958A0->Unk7F05F410(pModel);
}

void APropBomb::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk254 != 0)
        APropPickupable::Unk7F082B5C(a_fDeltaTime);
    if (m_iUnk254 != 3)
        m_fUnk258 -= a_fDeltaTime;

    switch (m_iUnk254) {
    case 1: {
        TFLOAT fScale = 1.0f;
        if (m_fUnk258 < 7.8f) {
            fScale = (8.0f - m_fUnk258) * 5.0000048f;
            if (m_fUnk258 < 7.9f)
                fScale = (8.0f - m_fUnk258) * 10.0000095f;
        }
        m_fUnk270 = fScale * 0.75f + 0.25f;
        if (m_fUnk258 < 0.0f) {
            Unk7F08461C(1);
            m_oRef260->Unk7F05C010(1);
            TRef<AModelInstance> ref;
            ref = m_pAnimD0->GetModelRef();
            TVector4 v(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f);
            ref->Unk7F05BBDC(TMatrix44::IDENTITY);
            ref = TNULL;
            ref = m_pAnimD0->GetModelRef();
            ref->Unk7F05C5A0(fScale);
            ref = TNULL;
            TVector4 oColour(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f);
            m_oRef260->Unk7F05BBDC(TMatrix44::IDENTITY);
            TVector4 vScaled = m_vUnk280 * m_fUnk270;
            Unk7F084724(vScaled);
            m_pUnk20->m_vUnk20 = vScaled;
            m_oRef260->Unk7F05BEC0(TVector4::VEC_ZERO);
            Unk7F08461C(1);
            Unk7F08461C(0);
        } else {
            Unk7F08461C(0);
            m_oRef260->Unk7F05C010(0);
            TRef<AModelInstance> ref;
            ref = m_pAnimD0->GetModelRef();
            ref->Unk7F05C5A0(fScale);
            ref = TNULL;
            TVector4 v(m_fUnk270, m_fUnk270, m_fUnk270, 1.0f);
            m_oRef260->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_pUnk20->m_vUnk20 = v;
        }
        break;
    }
    case 2: {
        TFLOAT fScale = 1.0f;
        if (m_fUnk258 < 10.0f) {
            fScale = (10.0f - m_fUnk258) * 0.9090906f;
            if (m_fUnk258 > 8.9f)
                fScale = (10.0f - m_fUnk258) * 0.4545455f;
        }
        m_fUnk270 = (fScale * 0.75f + 0.25f) * 1.8f;
        if (m_fUnk258 < 0.0f) {
            Unk7F08461C(1);
            m_oRef260->Unk7F05C010(1);
            TRef<AModelInstance> ref;
            ref = m_pAnimD0->GetModelRef();
            TVector4 v(m_fUnk270, 1.0f, m_fUnk270, m_fUnk270);
            ref->Unk7F05BBDC(TMatrix44::IDENTITY);
            ref = TNULL;
            ref = m_pAnimD0->GetModelRef();
            ref->Unk7F05C5A0(fScale);
            ref = TNULL;
            TVector4 vScaled = m_vUnk280 * 1.8f;
            Unk7F084724(vScaled);
            m_pUnk20->m_vUnk20 = vScaled;
        } else {
            Unk7F08461C(0);
            m_oRef260->Unk7F05C010(0);
            TRef<AModelInstance> ref;
            ref = m_pAnimD0->GetModelRef();
            ref->Unk7F05BBDC(TMatrix44::IDENTITY);
            ref->Unk7F05C5A0(1.0f);
            ref = TNULL;
            TVector4 v(1.8f, 1.0f, 1.8f, 1.8f);
            Unk7F084724(v);
            m_pUnk20->m_vUnk20 = v;
        }
        m_iUnk254 = 3;
        m_fUnk270 = 1.8f;
        break;
    }
    case 4:
        Unk7F126804();
        m_iUnk254 = 5;
        break;
    case 5: {
        Unk7F126804();
        if (m_fUnk258 < 0.0f) {
            m_iUnk254 = 6;
            break;
        }
        TFLOAT fScale = 1.0f;
        TFLOAT fForce = 0.0f;
        TFLOAT fFade = 0.9f - m_fUnk258;
        if (fFade < 0.0f) {
            fFade = 0.0f;
            fForce = (Unk7F312518(m_fUnk258 * (lbl_801984D0 * 4.0f)) * 0.1f + 0.9f) * 0.9f;
        } else {
            fForce = fFade * 0.4f + 0.5f;
        }
        if (m_iUnk278 == 1)
            fForce *= 1.8f;
        if (fFade >= 0.0f) {
            m_oRef264->Unk7F05C010(1);
            m_oRef264->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_oRef264->Unk7F05C5A0(fForce);
        } else {
            m_oRef264->Unk7F05C010(0);
        }
        break;
    }
    case 6: {
        TVector4 oPos(m_vTranslation);
        if (m_iUnk278 == 1) {
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(g_strUnk80196E98.m_oString, oPos, TVector4::VEC_NEGY, 1);
            TVector4 v = TVector4::VEC_NEGY * 1.8f;
            v.Multiply(v, 0.2f);
            TVector4 vPos = oPos + v;
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(g_strUnk80196E94.m_oString, vPos, TVector4::VEC_NEGY, 1);
        } else {
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(g_strUnk80196E98.m_oString, oPos, TVector4::VEC_NEGY, 1);
        }
        TVector4 vDown = TVector4::VEC_NEGY * 1.8f;
        TVector4 vStart = oPos + vDown;
        TVector4 vHit;
        TVector4 vScaled;
        TFLOAT fDistance = 0.0f;
        TVector4 vA = oPos * 1.8f;
        TVector4 vB = TVector4::VEC_NEGY * 0.2f;
        if (TUnk801958E8::ms_pSingleton->Unk7F063950(fDistance, m_pUnk20, &vStart, &vHit, &vScaled, &vA, &vB) == 1) {
            TFLOAT fDot = vScaled.Unk7F299154(TVector4::VEC_POSZ);
            if (fDot > 0.0f) {
                TVector4 vNeg(vScaled.x * -1.0f, vScaled.y * -1.0f, vScaled.z * -1.0f, vScaled.w);
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.Unk7F2933F8(vNeg, TVector4::VEC_POSZ);
                m_aRefs268[0]->Unk7F05BBDC(oMatrix);
                m_aRefs268[0]->Unk7F05C5A0(0.0f);
                m_aRefs268[0]->Unk7F05C010(1);
                if (m_iUnk278 == 1) {
                    m_aRefs268[1]->Unk7F05BBDC(oMatrix);
                    m_aRefs268[1]->Unk7F05C5A0(0.0f);
                    m_aRefs268[1]->Unk7F05C010(1);
                }
                m_fUnk274 = 1.0f - fDistance * 0.3333333f;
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
        if (TUnk80195D14::ms_pSingleton) {
            for (TINT i = 0; i < 4; i++) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers[i];
                if (pPlayer)
                    TUnk801956B8::ms_pSingleton->Unk7F02F6F4(pPlayer->m_iUnk310, 0, 2, 1, 0);
            }
        }
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x99, m_vTranslation.AsVector3(), -1.0f);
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
            fStart2 *= 2.0f;
            fEnd2 *= 2.0f;
        }
        TFLOAT fTime = m_fUnk258 - fStart;
        if (fTime >= 0.0f) {
            if (fTime <= fEnd - fStart)
                m_aRefs268[0]->Unk7F05C5A0((fTime / (fEnd - fStart)) * m_fUnk274);
            else
                m_aRefs268[0]->Unk7F05C5A0(1.0f);
            TFLOAT fScale = (1.0f - fTime / -fStart) * 2.9f + 0.1f;
            if (m_iUnk278 == 1)
                fScale *= 1.8f;
            m_aRefs268[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_aRefs268[0]->Unk7F05C5A0(fScale);
            m_aRefs268[0]->Unk7F05C010(1);
            if (m_iUnk278 == 1) {
                m_aRefs268[1]->Unk7F05C5A0((fTime / (fEnd2 - fStart2)) * m_fUnk274);
                m_aRefs268[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
                m_aRefs268[1]->Unk7F05C5A0(fScale);
                m_aRefs268[1]->Unk7F05C010(1);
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

void APropBomb::Unk92()
{
    m_iUnk278 = 1;
    m_fUnk258 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk4C;
    m_iUnk254 = 2;
    m_fUnk258 += 2.0f;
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
    TINT iValue = TUnk80197CFC::ms_iFlags;
    m_iUnk254 = 4;
    m_iUnk198 = 0;
    m_pUnk20->m_iUnk38 = iValue;
}

void APropBomb::Unk7F126804()
{
    if (m_iUnk180 == 0)
        return;
    if (m_vUnk170.MagnitudeSq() <= 0.01f)
        return;
    TUINT32 iCount;
    TUnk7F075B94Result *aResults = TUnk801959A0::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &iCount, TNULL, 0, 0, 500,
        TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk60);
    for (TUINT32 i = 0; i < iCount; i++) {
        ANTWorldEntity *pEntity = aResults[i].m_pEntity;
        if (!pEntity->Unk7F0846BC())
            continue;
        if (pEntity->Unk7F084688())
            continue;
        if (pEntity->GetClass()->IsA(&APlankton::ms_oClass)) {
            if (pEntity->Unk7F084624() == 0x77) {
                TVector4 v = pEntity->Unk7F084834(m_vUnk280, m_pMotor);
                continue;
            }
        }
        if (((ANTCharEntity *)pEntity)->m_iUnk2B4 == 0) {
            m_fUnk258 = 0.0f;
            m_iUnk254 = 6;
        }
    }
}

void APropBomb::Unk7F126998()
{
    if (m_pUnk20)
        return;
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), TUnk80197CFC::ms_iFlags);
    TRef<AModelInstance> ref;
    ref = m_pAnimD0->GetModelRef();
    TUINT32 iSet = ref->m_pUnk18->m_iUnk44;
    ref = TNULL;
    if (iSet != 0) {
        TUnk7F067DE0 *pList = new TUnk7F067DE0();
        ref = m_pAnimD0->GetModelRef();
        pList->Unk7F067E24((TUnk7F067434 *)iSet, (TUnk7F0674F8 *)ref->m_pUnk04);
        ref = TNULL;
        m_pUnk20->m_pList = pList;
    } else {
        TVector4 *pVec = Unk7F084640();
        TUnk7F068444 *pProbe = m_pUnk20;
        pProbe->m_vUnk20 = *pVec;
    }
    m_pUnk20->m_iUnk38 = 0;
}

void APropBomb::Unk7F126BB4(TPString8 &a_rName)
{
    TUnk80195678 *pTable = TUnk80195678::ms_pSingleton;
    void *pFound = pTable->Unk7F021938(&a_rName);
    if (!pFound) {
        const TString8 *pString = &TPString8::ms_sEmpty;
        if (a_rName.m_pPtr)
            pString = &a_rName.m_pPtr->m_oString;
        m_pAnimD0 = (AAnimatableObject *)pTable->Unk7F021524(pString->m_pBuffer, m_iUnk25C, 0);
    } else {
        m_pAnimD0 = (AAnimatableObject *)pTable->Unk7F02149C(pFound, m_iUnk25C, 0);
    }
    Unk7F086BE0();
    TRef<AModelInstance> ref;
    ref = m_pAnimD0->GetModelRef();
    ref->Unk7F05C808();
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
    TMatrix44 m = Unk7F083F24();
    TVector4 v(m.m_f21, m.m_f22, m.m_f23, m.m_f24);
    TVector4 oScaled = v * (m_fUnk270 * -0.2f);
    TVector4 oPos = m_vTranslation + oScaled;
    v.x = oPos.x;
    m_oRef260->Unk7F05BEC0(v);
    m_oRef264->Unk7F05BEC0(v);
}

void APropBomb::Unk7F126EE8()
{
    TINT iUnk = 0x20;
    TINT iType = 0x6B;
    TFLOAT fRadius;
    if (m_iUnk278 == 0) {
        fRadius = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk58;
    } else {
        iUnk = 0x21;
        iType = 0x6C;
        fRadius = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk5C;
    }
    TUnk7F127678 oCallback;
    oCallback.m_pBomb = this;
    TUINT32 iCount;
    TUnk7F075B94Result *aResults = TUnk801959A0::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &iCount, &oCallback, 0, 0, 500, fRadius);
    ANTWorldEntity **pIds = (iCount > 0) ? new ANTWorldEntity *[iCount] : TNULL;
    for (TUINT32 i = 0; i < iCount; i++)
        pIds[i] = aResults[i].m_pEntity;
    for (TUINT32 i = 0; i < iCount; i++) {
        ANTWorldEntity *pEntity = pIds[i];
        if (pEntity->Unk7F084688() != 1)
            continue;
        if (pEntity->GetClass()->IsA(&AEnemy::ms_oClass) ||
            pEntity->GetClass()->IsA(&APropInteractable::ms_oClass)) {
            pEntity->Unk7F084714(iUnk);
        } else if (pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass) &&
                   pEntity == m_pUnk194) {
            pEntity->Unk7F084714(0x6D);
            Unk7F0A4FAC(pEntity);
        } else {
            pEntity->Unk7F084714(iType);
        }
    }
    delete[] pIds;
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
    TClass *pEnemyClass = &AEnemy::ms_oClass;
    TClass *pInteractableClass = &APropInteractable::ms_oClass;
    TBOOL bResult = TFALSE;
    if (a_pEntity->GetClass()->IsA(pEnemyClass) == 1) {
        bResult = TTRUE;
    } else if (a_pEntity->GetClass()->IsA(pInteractableClass) == 1) {
        bResult = TTRUE;
    }
    return bResult;
}

void APropBomb::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ANTWorldEntity *pOther = m_pUnk208;
    if (pOther && !pOther->GetClass()->IsA(&APlankton::ms_oClass)) {
        if (Unk7F127260(pOther) && !Unk7F127424()) {
            if (a_iUnk == 0x6E) {
                m_iUnk254 = 6;
                m_fUnk258 = 0.0f;
            }
        } else {
            APropPickupable::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
        }
    } else {
        APropPickupable::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
    }
}

TBOOL APropBomb::Unk7F0846A4()
{
    if (m_iUnk254 == 1)
        return Unk86() ^ 1;
    if (m_iUnk254 > 5)
        return TFALSE;
    if (m_iUnk254 < 4)
        return TFALSE;
    return Unk86() ^ 1;
}

TBOOL APropBomb::Unk7F127424() const
{
    if (m_iUnk254 > 8)
        return TFALSE;
    return (m_iUnk254 >= 6) ? TTRUE : TFALSE;
}

TVector4 APropBomb::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    TVector4 vOut;
    if (a_rcVec.y <= 0.0f) {
        vOut = TVector4::VEC_ZERO;
    } else {
        ANTWorldEntity *pOther = (ANTWorldEntity *)a_pMotor->m_pUnk0C;
        TVector4 v(pOther->m_vTranslation.x - m_vTranslation.x,
                   pOther->m_vTranslation.y - m_vTranslation.y,
                   pOther->m_vTranslation.z - m_vTranslation.z,
                   pOther->m_vTranslation.w);
        v.NormaliseXZ();
        vOut = v;
    }
    return vOut;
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

inline TBOOL APropBomb::Unk90() { return TTRUE; }

inline void APropBomb::Unk84() { }

inline TBOOL TUnk7F127678::Unk1(ANTWorldEntity *a_pEntity)
{
    if (m_pBomb == a_pEntity)
        return TFALSE;
    TClass *pClass = a_pEntity->GetClass();
    if (pClass->IsA(&APlayerEntity::ms_oClass))
        return ((APlayerEntity *)a_pEntity)->m_pUnk320 == m_pBomb;
    if (pClass->IsA(&AEnemy::ms_oClass))
        return TTRUE;
    if (pClass->IsA(&AIceCube::ms_oClass))
        return TTRUE;
    if (pClass->IsA(&APropInteractable::ms_oClass))
        return TTRUE;
    return TFALSE;
}
