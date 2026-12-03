// Unit 0x7F1D9410-0x7F1DFF10 (game/Unk7F1D9410.cpp): effect managers and the
// beam/glow effects (include/game/TUnk7F1D9410.h).

#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F1D9410.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern TUnk8019599C *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
void Unk7F05D374(AModelInstance *a_pModel) __asm__("fn_7F05D374");
extern const TFLOAT lbl_801984D0;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// fn_7F08FDEC is the original's Clear for this list.
template <>
void T2DynamicVector<TUnk7F1D8D04>::Clear() __asm__("fn_7F08FDEC");

template <>
void T2DynamicVector<TUnk7F1D8D04>::PushBack(const TUnk7F1D8D04 &a_rEntry)
{
    Grow(1, sizeof(TUnk7F1D8D04));
    TUnk7F1D8D04 *pEntry = (TUnk7F1D8D04 *)(m_iNumElements * sizeof(TUnk7F1D8D04) + (TUINT)m_poElements);
    if (pEntry != TNULL)
        new (pEntry) TUnk7F1D8D04(a_rEntry);
    m_iNumElements++;
}

template T2DynamicVector<TUnk7F1D8D04>::Iterator T2DynamicVector<TUnk7F1D8D04>::Begin();
template T2DynamicVector<TUnk7F1D8D04>::Iterator T2DynamicVector<TUnk7F1D8D04>::End();

TUnk7F1D9410::TUnk7F1D9410()
    : m_oList(&lbl_80197624, 0x200, 0x200)
{
    Unk7F1D9558();
}

TUnk7F1D9410::~TUnk7F1D9410()
{
}

void TUnk7F1D9410::Unk7F1D947C(void *a_pOwner, TFLOAT a_fUnk)
{
    T2DynamicVector<TUnk7F1D8D04> *pList = &m_oList;
    TUnk7F1D8D04 oElement(a_pOwner, a_fUnk);
    pList->PushBack(oElement);
}

void TUnk7F1D9410::Unk7F1D94B8()
{
    T2DynamicVector<TUnk7F1D8D04>::Iterator it = m_oList.Begin();
    while (it != m_oList.End()) {
        it.Get()->Unk7F1D8D90();
        ++it;
    }
}

void TUnk7F1D9410::Unk7F1D9558()
{
    m_oList.Clear();
    TUnk7F1D8D04::Unk7F1D8D84();
}

TUnk7F1D9754::TUnk7F1D9754()
    : m_pUnk14(TNULL)
{
    for (TINT i = 3; i >= 0; i--)
        m_apUnk04[i] = TNULL;
}

void TUnk7F1D9754::Unk7F1D9818(TINT a_iKey)
{
    TUnk7F1D9EBC *pGlow = Unk7F1D9D60(a_iKey);
    if (pGlow == TNULL) {
        pGlow = Unk7F1D9CE4();
        if (pGlow != TNULL)
            pGlow->Unk7F1DA1A4(a_iKey);
    } else {
        pGlow->Unk7F1DA2C8();
    }
}

void TUnk7F1D9754::Unk7F1D9C68()
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Unk7F1DA56C();
    for (TINT i = 0; i < 4; i++) {
        for (TINT j = 0; j < 4; j++)
            m_aRings[i][j].Unk7F1DAA84();
    }
}

TUnk7F1D9EBC *TUnk7F1D9754::Unk7F1D9CE4()
{
    TUnk7F1D9EBC *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (pGlow->m_fTimer <= 0.0f)
            return pGlow;
    }
    return TNULL;
}

TUnk7F1DA5E4 *TUnk7F1D9754::Unk7F1D9D18(TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aRings[a_iRow][i].m_fTimer <= 0.0f)
            return &m_aRings[a_iRow][i];
    }
    return TNULL;
}

TUnk7F1D9EBC *TUnk7F1D9754::Unk7F1D9D60(TINT a_iKey)
{
    TUnk7F1D9EBC *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (!(pGlow->m_fTimer <= 0.0f) && a_iKey == pGlow->m_iKey)
            return pGlow;
    }
    return TNULL;
}

TUnk7F1DA5E4 *TUnk7F1D9754::Unk7F1D9DA0(TINT a_iKey, TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (!(m_aRings[a_iRow][i].m_fTimer <= 0.0f) && a_iKey == m_aRings[a_iRow][i].m_iKey)
            return &m_aRings[a_iRow][i];
    }
    return TNULL;
}

void TUnk7F1D9754::Unk7F1D9B38(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Unk7F1DA328(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++) {
        TBOOL bActive = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_aRings[i][j].Unk7F1DA820(a_fDeltaTime))
                bActive = TTRUE;
        }
        if (!bActive && m_apUnk04[i] != TNULL) {
            m_apUnk04[i]->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_apUnk04[i] = TNULL;
        }
    }
    if (m_pUnk14 != TNULL) {
        TBOOL bInUse = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_apUnk04[j] != TNULL) {
                bInUse = TTRUE;
                break;
            }
        }
        if (!bInUse) {
            m_pUnk14->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_pUnk14 = TNULL;
        }
    }
}

void TUnk7F1D9754::Unk7F1D9898(TINT a_iKey, TINT a_iRow, TINT a_bUnk)
{
    TUnk7F1DA5E4 *pRing = Unk7F1D9DA0(a_iKey, a_iRow);
    if (pRing == TNULL) {
        pRing = Unk7F1D9D18(a_iRow);
        if (pRing != TNULL) {
            if (m_apUnk04[a_iRow] == TNULL) {
                TPString8 aNames[4] = {lbl_80196FB8, lbl_80196FB0, lbl_80196FBC, lbl_80196FB4};
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    aNames[a_iRow], TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem != TNULL)
                    m_apUnk04[a_iRow] = pSystem->Unk7F22CE88(aNames[a_iRow]);
            }
            if (m_pUnk14 == TNULL) {
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_80196FAC, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem != TNULL)
                    m_pUnk14 = pSystem->Unk7F22CE88(lbl_80196FAC);
            }
            if (m_apUnk04[a_iRow] != TNULL && m_pUnk14 != TNULL) {
                AParticle *pUnk1;
                AParticle *pUnk2;
                AParticle *pUnk3;
                pUnk1 = m_pUnk14->Unk7F233D80();
                pUnk2 = m_apUnk04[a_iRow]->Unk7F233D80();
                pUnk3 = m_apUnk04[a_iRow]->Unk7F233D80();
                if (pUnk1 != TNULL) {
                    if (pUnk2 == TNULL || pUnk3 == TNULL) {
                        pUnk1->Reset();
                    } else {
                        TFLOAT fUnk = a_bUnk != 0 ? lbl_8019599C->m_pUnk34->m_fUnk0C : lbl_8009AC5C;
                        pRing->Unk7F1DA6C0(a_iKey, pUnk1, pUnk2, pUnk3, fUnk);
                        return;
                    }
                }
                if (pUnk2 != TNULL)
                    pUnk2->Reset();
                if (pUnk3 != TNULL)
                    pUnk3->Reset();
            }
        }
    } else {
        pRing->Unk7F1DA7D0();
    }
}

// Spins a particle about z, unless its flags say it has its own orientation.
static inline void SetRotation(AParticle *a_pParticle, TFLOAT a_fAngle)
{
    TUINT32 uiFlags = a_pParticle->m_uiUnk68;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk40.z = a_fAngle;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk40.z = a_fAngle;
        a_pParticle->m_vUnk40.y = 0.0f;
        a_pParticle->m_vUnk40.x = 0.0f;
    }
}

TUnk7F1DA5E4::TUnk7F1DA5E4()
    : m_fTimer(0.0f)
    , m_oUnk1C(0.0f)
    , m_oUnk60(0.0f)
{
    for (TINT i = 2; i >= 0; i--)
        m_apUnk04[i] = TNULL;
    m_fUnk10 = 0.0f;
    m_oUnk1C.Unk7F1E4F90(8.0f, 1.0f);
    m_oUnk1C.Unk7F1E4F90(-40.0f, 0.0f);
    m_oUnk60.Unk7F1E4F90(10.0f, 1.0f);
    m_oUnk60.Unk7F1E4F90(-20.0f, 0.0f);
}

void TUnk7F1DA5E4::Unk7F1DA7D0()
{
    m_fTimer = 0.175f;
    m_fUnk18 = 2.3f;
    m_oUnk1C.Unk7F1E5038();
    m_oUnk60.Unk7F1E5038();
}

void TUnk7F1DA5E4::Unk7F1DA6C0(TINT a_iKey, AParticle *a_pUnk1, AParticle *a_pUnk2, AParticle *a_pUnk3, TFLOAT a_fUnk)
{
    m_apUnk04[1] = a_pUnk2;
    m_apUnk04[2] = a_pUnk3;
    m_fTimer = 0.175f;
    m_fUnk18 = 2.3f;
    m_iKey = a_iKey;
    m_apUnk04[0] = a_pUnk1;
    m_fUnkA4 = a_fUnk;
    a_pUnk1->m_fUnk5C = a_fUnk * 2.3f;
    m_apUnk04[1]->m_fUnk5C = m_fUnk18 * a_fUnk;
    m_apUnk04[2]->m_fUnk5C = a_fUnk * 1.6f;
    TVector4 vColour;
    Unk7F07F95C(a_iKey, &vColour);
    static TUINT32 s_uiColour = MakeColour(0xFF, 0xFF, 0xFF, 0x00);
    for (TINT i = 0; i < 3; i++) {
        m_apUnk04[i]->m_vUnk10 = vColour;
        m_apUnk04[i]->m_uiColour = s_uiColour;
    }
    m_oUnk1C.Unk7F1E5038();
    m_oUnk60.Unk7F1E5038();
}

void TUnk7F1DA5E4::Unk7F1DAA84()
{
    if (!(m_fTimer <= 0.0f)) {
        TVector4 vColour;
        Unk7F07F95C(m_iKey, &vColour);
        for (TINT i = 0; i < 3; i++)
            m_apUnk04[i]->m_vUnk10 = vColour;
    }
}

TINT TUnk7F1DA5E4::Unk7F1DA820(TFLOAT a_fDeltaTime)
{
    if (m_fTimer <= 0.0f)
        return 0;
    m_fTimer -= a_fDeltaTime;
    if (!(m_fTimer > 0.0f)) {
        for (TINT i = 0; i < 3; i++) {
            m_apUnk04[i]->Reset();
            m_apUnk04[i] = TNULL;
        }
        return 0;
    }
    m_fUnk18 = a_fDeltaTime * -4.2f + m_fUnk18;
    m_apUnk04[0]->m_fUnk5C = m_fUnk18 * m_fUnkA4;
    TUnk7F1E4F50 *pFirst = &m_oUnk1C;
    TUnk7F1E4F50 *pSecond = &m_oUnk60;
    m_apUnk04[1]->m_fUnk5C = m_fUnk18 * m_fUnkA4;
    pFirst->Unk7F1E504C(a_fDeltaTime);
    TFLOAT fValue = pFirst->m_fUnk38;
    TMath::Clip(fValue, 0.0f, 1.0f);
    TFLOAT fScale = 255.0f;
    TINT iMask = 0xFFFFFF00;
    TINT iColour = (TINT)(fValue * fScale) | iMask;
    m_apUnk04[0]->m_uiColour = iColour;
    m_apUnk04[1]->m_uiColour = iColour;
    pSecond->Unk7F1E504C(a_fDeltaTime);
    fValue = pSecond->m_fUnk38;
    TMath::Clip(fValue, 0.0f, 1.0f);
    m_apUnk04[2]->m_uiColour = (TINT)(fValue * fScale) | iMask;
    TFLOAT fAngle = a_fDeltaTime * 0.5f + m_fUnk10;
    m_fUnk10 = fAngle;
    if (!(lbl_801984D0 > fAngle)) {
        do {
            fAngle -= lbl_801984D0;
        } while (lbl_801984D0 <= fAngle);
        m_fUnk10 = fAngle;
    }
    SetRotation(m_apUnk04[0], m_fUnk10);
    SetRotation(m_apUnk04[1], m_fUnk10);
    SetRotation(m_apUnk04[2], -m_fUnk10);
    return 1;
}

TUnk7F1D9EBC::TUnk7F1D9EBC()
    : m_iKey(0)
    , m_fTimer(0.0f)
    , m_oUnk08(0.5f)
    , m_oUnk4C(0.0f)
    , m_oUnk90(1.0f)
    , m_oUnkD4(0.0f)
{
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_phaseglow", 0);
        m_apModels[0] = pManager->Unk7F05F25C(oName);
    }
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_phaseglowadd", 0);
        m_apModels[1] = pManager->Unk7F05F25C(oName);
    }
    for (TINT i = 0; i < 2; i++) {
        m_apModels[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_apModels[i]->m_uiUnk14 |= 0x10;
        m_apModels[i]->Unk7F05C808();
        m_apModels[i]->Unk7F05CD80(1);
        m_apModels[i]->Unk7F05C010(0);
        Unk7F05D374(m_apModels[i]);
    }
    m_oUnk08.Unk7F1E4F90(30.3f, 2.5f);
    m_oUnk08.Unk7F1E4F90(-7.58f, 0.5f);
    m_oUnk08.Unk7F1E4F90(-2.94f, 0.0f);
    m_oUnk4C.Unk7F1E4F90(1.52f, 0.1f);
    m_oUnk4C.Unk7F1E4F90(7.2f, 2.0f);
    m_oUnk4C.Unk7F1E4F90(5.88f, 3.0f);
    m_oUnk90.Unk7F1E4F90(2.72f, 1.5f);
    m_oUnk90.Unk7F1E4F90(-4.0f, 0.5f);
    m_oUnkD4.Unk7F1E4F90(5.38f, 0.99f);
    m_oUnkD4.Unk7F1E4F90(0.125f, 1.0f);
    m_oUnkD4.Unk7F1E4F90(-5.88f, 0.0f);
}

void TUnk7F1D9EBC::Unk7F1DA2C8()
{
    m_fTimer = 0.5f;
    m_oUnk08.Unk7F1E5038();
    m_oUnk4C.Unk7F1E5038();
    m_oUnk90.Unk7F1E5038();
    m_oUnkD4.Unk7F1E5038();
    m_apModels[1]->Unk7F05C010(0);
}

TUnk7F1D9EBC::~TUnk7F1D9EBC()
{
    for (TINT i = 0; i < 2; i++) {
        lbl_801958A0->Unk7F05F410(m_apModels[i]);
        m_apModels[i] = TNULL;
    }
}

TUnk7F1D9754::~TUnk7F1D9754() {}

void TUnk7F1D9EBC::Unk7F1DA1A4(TINT a_iKey)
{
    TUnk7F1E4F50 *pFirst = &m_oUnk08;
    m_iKey = a_iKey;
    m_fTimer = 0.5f;
    pFirst->Unk7F1E5038();
    TUnk7F1E4F50 *pSecond = &m_oUnk4C;
    pSecond->Unk7F1E5038();
    m_oUnk90.Unk7F1E5038();
    m_oUnkD4.Unk7F1E5038();
    TVector4 vColour;
    Unk7F07F95C(a_iKey, &vColour);
    m_apModels[0]->Unk7F05BEC0(vColour);
    m_apModels[0]->Unk7F05C5A0(1.0f);
    TFLOAT fFirst = pFirst->m_fUnk38;
    TMath::Clip(fFirst, 0.001f, 3.0f);
    TFLOAT fSecond = pSecond->m_fUnk38;
    TMath::Clip(fSecond, 0.001f, 3.0f);
    TVector4 vScale(fFirst, 1.0f, fSecond, 1.0f);
    m_apModels[0]->m_vUnk20 = vScale;
    m_apModels[0]->Unk7F05C010(1);
    m_apModels[1]->Unk7F05C010(0);
}

void TUnk7F1D9EBC::Unk7F1DA56C()
{
    if (!(m_fTimer <= 0.0f)) {
        TVector4 vColour;
        Unk7F07F95C(m_iKey, &vColour);
        for (TINT i = 0; i < 2; i++) {
            m_apModels[i]->Unk7F05BEC0(vColour);
            m_apModels[i]->Unk7F05D8B4();
        }
    }
}

TUnk7F1DAB10::TUnk7F1DAB10()
    : m_pParticle(TNULL)
    , m_pSystem(TNULL)
    , m_pSystem2(TNULL)
{
}

TUnk7F1DAB10::TUnk7F1DAB10(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName)
    : m_fMin(a_fMin)
    , m_fMax(a_fMax)
    , m_pParticle(TNULL)
    , m_pSystem(TNULL)
    , m_pSystem2(TNULL)
    , m_oName1(a_rName)
    , m_oName2(lbl_80197118)
{
}

void TUnk7F1DAB10::Set(const TPString8 &a_rName1, const TPString8 &a_rName2, TFLOAT a_fMin, TFLOAT a_fMax)
{
    m_fMin = a_fMin;
    m_fMax = a_fMax;
    m_oName1 = a_rName1;
    m_oName2 = a_rName2;
}

void TUnk7F1DAB10::Set(const TPString8 &a_rName1, TFLOAT a_fMin, TFLOAT a_fMax)
{
    Set(a_rName1, lbl_80197118, a_fMin, a_fMax);
}

void TUnk7F1DAB10::SetPosition(const TVector4 &a_rPosition)
{
    if (m_pParticle != TNULL)
        m_pParticle->m_vUnk10 = a_rPosition;
    if (m_pSystem2 != TNULL)
        m_pSystem2->m_vUnk20 = a_rPosition;
}

void TUnk7F1DAB10::SetDirection(const TVector4 &a_rDirection)
{
    if (m_pSystem2 != TNULL)
        m_pSystem2->m_vUnk30 = a_rDirection;
}

void TUnk7F1DAB10::Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection, TINT a_iMode)
{
    m_pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_oName1, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pSystem != TNULL) {
        AParticleEmitter *pEmitter = m_pSystem->Unk7F22CE88(m_oName1);
        if (a_iMode == 1) {
            AParticleEmitterType *pType = pEmitter->m_pUnkC->m_pUnk4;
            m_fMin = pType->m_fUnk64;
            m_fMax = pType->m_fUnk68;
        }
        m_pParticle = pEmitter->Unk7F233D80();
        if (m_pParticle != TNULL) {
            m_pParticle->m_vUnk10 = a_rPosition;
            TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
            TFLOAT fMin = m_fMin;
            TFLOAT fMax = m_fMax;
            m_pParticle->m_fUnk5C = pRandom->GetFloatMinMax(fMin, fMax);
        }
    }
    m_pSystem2 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_oName2, a_rPosition, a_rDirection, TTRUE);
    m_iFlip = 0;
}

void TUnk7F1DAB10::Stop()
{
    if (m_pSystem != TNULL) {
        if (m_pParticle != TNULL) {
            m_pParticle->Reset();
            m_pParticle = TNULL;
        }
        m_pSystem->Unk7F22CF78();
        m_pSystem = TNULL;
    }
    if (m_pSystem2 != TNULL) {
        m_pSystem2->Unk7F22CF48(0, 1);
        m_pSystem2 = TNULL;
    }
}

void TUnk7F1DAB10::Update(TFLOAT a_fDeltaTime)
{
    if (m_iFlip != 0 && m_pParticle != TNULL) {
        TFLOAT fMin = m_fMin;
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        TFLOAT fMax = m_fMax;
        m_pParticle->m_fUnk5C = pRandom->GetFloatMinMax(fMin, fMax);
    }
    m_iFlip ^= 1;
}

TUnk7F1DAB10::~TUnk7F1DAB10() {}

TUnk7F1DB0E0::TUnk7F1DB0E0(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName, TFLOAT a_fPeriod)
    : TUnk7F1DAB10(a_fMin, a_fMax, a_rName)
{
    m_fPeriod = a_fPeriod * 0.5f;
    m_fPhase = a_fPeriod * 0.25f;
}

void TUnk7F1DB0E0::Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection, TINT a_iMode)
{
    TUnk7F1DAB10::Init(a_rPosition, a_rDirection, 0);
    m_fPhase = m_fPeriod * 0.5f;
}

void TUnk7F1DB0E0::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fPeriod = m_fPeriod;
    TFLOAT fPhase = m_fPhase + a_fDeltaTime;
    m_fPhase = fPhase;
    if (!(2.0f * fPeriod > fPhase)) {
        TFLOAT fWrapped = fPhase;
        do {
            fWrapped -= 2.0f * fPeriod;
        } while (2.0f * fPeriod <= fWrapped);
        m_fPhase = fWrapped;
    }
    TFLOAT fScale;
    if (!(m_fPeriod < m_fPhase))
        fScale = (m_fMax - m_fMin) * (m_fPhase / m_fPeriod) + m_fMin;
    else
        fScale = (m_fMax - m_fMin) * (1.0f - (m_fPhase / m_fPeriod - 1.0f)) + m_fMin;
    m_pParticle->m_fUnk5C = fScale;
}

TUnk7F1DB0E0::~TUnk7F1DB0E0() {}

TUnk7F1DC898Beam::TUnk7F1DC898Beam()
    : m_pOwner(TNULL)
{
    m_pSystem78 = TNULL;
    m_fUnk70 = -1.0f;
    m_iUnkB0 = 1;
    m_iUnk6C = 0;
    m_pSystem74 = TNULL;
}

void TUnk7F1DC898Beam::Unk7F1DD880()
{
    for (TINT i = 0; i < m_iCount; i++) {
        for (TINT j = 0; j < 2; j++)
            m_aoModels[i][j]->Unk7F05D8B4();
    }
}

void TUnk7F1DC898Beam::Unk7F1DD8F0()
{
    m_oEffect.Stop();
    if (m_pSystem74 != TNULL) {
        m_pSystem74->Unk7F22CF48(0, 1);
        m_pSystem74 = TNULL;
    }
    if (m_pSystem78 != TNULL) {
        m_pSystem78->Unk7F22CF48(0, 1);
        m_pSystem78 = TNULL;
    }
}

void TUnk7F1DC898Beam::Unk7F1DD960()
{
    m_oEffect.SetPosition(m_vUnkA0);
    TVector4 vPosition = m_vUnkA0;
    AParticleSystemGeneric *pSystem74 = m_pSystem74;
    vPosition.w += -0.02f;
    if (pSystem74 != TNULL)
        pSystem74->m_vUnk20 = vPosition;
    if (m_pSystem78 != TNULL)
        m_pSystem78->m_vUnk20 = vPosition;
}

void TUnk7F1DC898Beam::Unk7F1DDA30()
{
    m_iUnk6C = 0;
    m_fUnk70 = 0.0f;
    for (TINT i = 0; i < 3; i++) {
        m_aoModels[i][0]->Unk7F05C010(0);
        m_aoModels[i][1]->Unk7F05C010(0);
    }
    m_oEffect.Stop();
    Unk7F1DD8F0();
}

TUnk7F1DF694::TUnk7F1DF694()
{
    m_iOn = 1;
    m_iUnk20 = 0;
    TUnk7F1DF694Slot *pSlot = m_aSlots;
    for (TINT i = 0; i < 4; i++, pSlot++) {
        pSlot->m_iId = 0;
        pSlot->m_pParticle = TNULL;
    }
}

TUnk7F1DF694::~TUnk7F1DF694() {}

void TUnk7F1DF694::Unk7F1DF6DC(AParticle *a_pParticle, TINT a_iCharacter)
{
    if (a_iCharacter == 0) {
        a_pParticle->m_uiColour = 0xFFFFFF00;
        return;
    }
    a_pParticle->m_uiColour = TUnk80195D14::ms_pSingleton->Unk7F1C7440(a_iCharacter - 1);
    a_pParticle->SetAlpha(m_iOn != 0 ? 1.0f : 0.0f);
}

void TUnk7F1DF694::Unk7F1DF864(TINT a_iSlot)
{
    TUnk7F1DF694Slot *pSlot = &m_aSlots[a_iSlot];
    if (pSlot->m_iId != 0) {
        pSlot->m_iId = 0;
        if (pSlot->m_pParticle != TNULL)
            Unk7F1DF6DC(pSlot->m_pParticle, 0);
    }
}

void TUnk7F1DF694::Unk7F1DFD80(TINT a_iOn)
{
    if (a_iOn != m_iOn) {
        m_iOn = a_iOn;
        for (TINT i = 0; i < 4; i++) {
            if (m_aSlots[i].m_iId != 0) {
                TFLOAT fAlpha = 1.0f;
                if (m_iOn == 0)
                    fAlpha = 0.0f;
                m_aSlots[i].m_pParticle->SetAlpha(fAlpha);
            }
        }
    }
}

void TUnk7F1DF694::Unk7F1DFDFC(TINT a_iId, TINT a_iOn)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aSlots[i].m_iId != 0 && m_aSlots[i].m_iId == a_iId)
            m_aSlots[i].m_pParticle->SetAlpha(a_iOn != 0 ? 1.0f : 0.0f);
    }
}

TUnk7F1DDAA8Aim::TUnk7F1DDAA8Aim()
    : m_pTarget(TNULL)
{
    m_iUnk6C = 0;
    m_fUnk70 = -1.0f;
}

TUnk7F1DE9D0::TUnk7F1DE9D0()
{
    m_iUnk78 = 0;
    m_fUnk7C = -1.0f;
}

void TUnk7F1DDAA8Aim::Unk7F1DE964()
{
    for (TINT i = 0; i < m_iCount; i++) {
        for (TINT j = 0; j < 2; j++)
            m_aoModels[i][j]->Unk7F05D8B4();
    }
}
