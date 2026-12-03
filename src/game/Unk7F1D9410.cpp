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
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F1D9410.h"
#include "game/TUnk7F1DB3D8.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern TUnk8019599C *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TPString8 lbl_80197184 __asm__("lbl_80197184");
extern TPString8 lbl_80197188 __asm__("lbl_80197188");
extern TPString8 lbl_8019718C __asm__("lbl_8019718C");
extern TPString8 lbl_80197190 __asm__("lbl_80197190");
extern TPString8 lbl_801971F4 __asm__("lbl_801971F4");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
void Unk7F05D374(AModelInstance *a_pModel) __asm__("fn_7F05D374");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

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


TUnk7F1DB0E0::TUnk7F1DB0E0(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName, TFLOAT a_fPeriod)
    : TUnk7F1DAB10(a_fMin, a_fMax, a_rName)
{
    m_fPeriod = a_fPeriod * 0.5f;
    m_fPhase = a_fPeriod * 0.25f;
}

void TUnk7F1DB0E0::Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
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


TUnk7F1DB3D8::TUnk7F1DB3D8(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                           TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : m_pOwner(TNULL)
    , m_oEffect(a_f1, a_f2, a_rEffectName, (a_f3 + 0.25f + 0.25f) * 0.33333334f)
    , m_iUnk7C(0)
    , m_fUnk80(-1.0f)
    , m_iUnk84(0)
    , m_fUnk88(a_f3)
{
    m_aoModels[0] = lbl_801958A0->Unk7F05F25C(a_rName1);
    m_aoModels[1] = lbl_801958A0->Unk7F05F25C(a_rName2);
    for (TINT i = 0; i < 2; i++) {
        m_aoModels[i]->Unk7F05C010(0);
        m_aoModels[i]->m_uiUnk14 |= 0x10;
        m_aoModels[i]->Unk7F05C808();
        m_aoModels[i]->Unk7F05CEC8(0, 0);
        TVector4 vScale(0.0f, 0.0f, 0.0f, g_pUnk80195B1C->m_pUnk8->m_fUnk00);
        m_aoModels[i]->Unk7F05D2F0(vScale);
    }
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_glowgreen", 0);
        m_oEnd = pManager->Unk7F05F25C(oName);
    }
    m_oEnd->Unk7F05C010(0);
    m_oEnd->m_uiUnk14 |= 0x10;
    m_oEnd->Unk7F05C808();
    m_oEnd->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    m_oEnd->m_vUnk20 = TVector4(1.0f, 0.4f, 1.0f, 1.0f);
}

TUnk7F1DB3D8::~TUnk7F1DB3D8()
{
    if (m_oEnd != TNULL) {
        AModelInstance *pModel = m_oEnd;
        m_oEnd = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aoModels[i];
        if (pModel != TNULL) {
            m_aoModels[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void TUnk7F1DB3D8::Unk7F1DBA54(const TVector4 &a_rStart, ANTCharEntity *a_pOwner)
{
    m_pOwner = a_pOwner;
    {
        TVector4 vTarget = a_pOwner->m_pUnk16C->Unk7F0847A8();
        m_vUnk40 = vTarget;
    }
    m_iUnk7C = 1;
    m_fUnk80 = 0.25f;
    TVector4 vDirection = m_vUnk40 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude() + 0.075f;
    vDirection.Normalise();

    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    for (TINT i = 0; i < 0x100; i++) {
        TUnk7F0649Hit *pHit = &oHits.m_aHits[i];
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
    }
    if (TUnk801958E8::ms_pSingleton->Unk7F063540(a_rStart, vDirection, fLength, &oHits,
                                                 m_pOwner != TNULL ? m_pOwner->m_pUnk20 : TNULL,
                                                 TNULL, 0, -0x93, 0x27) != TNULL) {
        TVector4 vScaled = vDirection * fLength;
        TVector4 vHit = a_rStart + vScaled;
        m_vUnk40 = vHit;
    }

    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rStart;
    TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
    for (TINT i = 0; i < 2; i++) {
        m_aoModels[i]->m_vUnk20 = vScale;
        m_aoModels[i]->Unk7F05D584(vDirection);
        m_aoModels[i]->Unk7F05BBDC(mTransform);
        m_aoModels[i]->Unk7F05C010(1);
        m_aoModels[i]->Unk7F05C5A0(0.0f);
    }
    m_oEnd->Unk7F05BEC0(a_rStart);
    m_oEnd->Unk7F05C5A0(0.0f);
    m_oEnd->Unk7F05C010(1);
    m_iUnk84 = 0;
}

void TUnk7F1DB3D8::Unk7F1DBDFC(const TVector4 &a_rVec, TFLOAT a_fDeltaTime)
{
    if (m_iUnk7C == 0)
        return;
    m_fUnk80 -= a_fDeltaTime;
    switch (m_iUnk7C) {
    case 1:
        if (!(m_fUnk80 > 0.0f)) {
            m_iUnk7C = 2;
            m_fUnk80 = m_fUnk88;
            TVector4 vDirection = a_rVec - m_vUnk40;
            vDirection.Multiply(1.0f / vDirection.Magnitude());
            m_oEffect.Init(m_vUnk40, vDirection);
            Unk7F1DC20C(a_rVec);
        }
        break;
    case 2:
        if (!(m_fUnk80 > 0.0f)) {
            m_iUnk7C = 3;
            m_fUnk80 = 0.25f;
            m_oEffect.Stop();
            if (m_iUnk84 == 0) {
                TClass *pClass = &AWalker::ms_oClass;
                if (m_pOwner->GetClass()->IsA(pClass))
                    m_pOwner->FindComponent<AWalkerSchedule>()->Unk7F0F71C4();
            }
        } else {
            Unk7F1DC20C(a_rVec);
        }
        break;
    default:
        if (!(m_fUnk80 > 0.0f)) {
            m_iUnk7C = 0;
            m_aoModels[0]->Unk7F05C010(0);
            m_aoModels[1]->Unk7F05C010(0);
            m_oEnd->Unk7F05C010(0);
            return;
        }
        break;
    }

    Unk7F1DC66C(a_rVec, a_fDeltaTime);
    switch (m_iUnk7C) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk80 * 4.0f;
        m_aoModels[0]->Unk7F05C5A0(fFade);
        m_aoModels[1]->Unk7F05C5A0(fFade);
        m_oEnd->Unk7F05C5A0(fFade);
        break;
    }
    case 2: {
        m_oEffect.SetPosition(m_vUnk40);
        TVector4 vDirection = a_rVec - m_vUnk40;
        vDirection.Multiply(1.0f / vDirection.Magnitude());
        m_oEffect.SetDirection(vDirection);
        m_oEffect.TUnk7F1DB0E0::Update(a_fDeltaTime);
        break;
    }
    default: {
        TFLOAT fFade = m_fUnk80 * 4.0f;
        m_aoModels[0]->Unk7F05C5A0(fFade);
        m_aoModels[1]->Unk7F05C5A0(fFade);
        m_oEnd->Unk7F05C5A0(fFade);
        break;
    }
    }
}

static inline TBOOL HitIsCharacter(TUnk7F063540WaterBombResult *a_pHit)
{
    if (a_pHit == TNULL)
        return 0;
    TClass *pClass = &ANTCharEntity::ms_oClass;
    return a_pHit->m_pUnk34->GetClass()->IsA(pClass);
}

void TUnk7F1DB3D8::Unk7F1DC20C(TVector4 a_vTarget)
{
    if (m_iUnk84 != 0)
        return;

    ANTCharEntity *pEntity = TNULL;
    TVector4 vLeft = a_vTarget;
    TVector4 vRight = a_vTarget;
    TVector4 vDirection = m_vUnk40 - a_vTarget;
    TFLOAT fLength = vDirection.Magnitude() + 0.075f;
    vDirection.Normalise();
    TVector4 vSide = vDirection;
    vSide.Multiply(0.4f);
    vSide.RotateY(-lbl_801984CC);
    vLeft.x += vSide.x;
    vLeft.y += vSide.y;
    vLeft.z += vSide.z;
    vSide.RotateY(lbl_801984C8);
    vRight.x += vSide.x;
    vRight.y += vSide.y;
    vRight.z += vSide.z;

    void *pFilter = TNULL;
    if (m_pOwner != TNULL)
        pFilter = m_pOwner->m_pUnk20;
    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    for (TINT i = 0; i < 0x100; i++) {
        TUnk7F0649Hit *pHit = &oHits.m_aHits[i];
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
    }
    TUnk7F063540WaterBombResult *pHitA = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
        a_vTarget, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);
    fLength = vDirection.Magnitude() + 0.075f;
    TUnk7F063540WaterBombResult *pHitB = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
        vLeft, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);
    fLength = vDirection.Magnitude() + 0.075f;
    TUnk7F063540WaterBombResult *pHitC = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
        vRight, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);

    if (pHitA != TNULL) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (pHitA->m_pUnk34->GetClass()->IsA(pClass)) {
            pEntity = (ANTCharEntity *)((TUINT8 *)pHitA->m_pUnk34 - 0x18);
            goto found;
        }
    }
    if (pHitB != TNULL) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (pHitB->m_pUnk34->GetClass()->IsA(pClass)) {
            pEntity = (ANTCharEntity *)((TUINT8 *)pHitB->m_pUnk34 - 0x18);
            goto found;
        }
    }
    if (pHitC != TNULL) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (pHitC->m_pUnk34->GetClass()->IsA(pClass))
            pEntity = (ANTCharEntity *)((TUINT8 *)pHitC->m_pUnk34 - 0x18);
    }
found:
    if (pEntity != TNULL) {
        TClass *pPlayerClass = &APlayerEntity::ms_oClass;
        if (pEntity->GetClass()->IsA(pPlayerClass)) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            if (pPlayer->Unk7F0A5660()->Unk7F1ED4DC() == 0) {
                ((AWalker *)((TUINT8 *)m_pOwner - 0x10))->Unk7F0F363C(1, (TINT)pEntity);
                m_iUnk84 = 1;
                return;
            }
        }
        TClass *pEnemyClass = &AEnemy::ms_oClass;
        if (pEntity->GetClass()->IsA(pEnemyClass) && pEntity->m_iUnk2B4 != 0) {
            ((APlayerEntity *)(void *)pEntity->m_pUnk2B8)->Unk7F0A5E1C();
            m_iUnk84 = 1;
        }
    }
}

void TUnk7F1DB3D8::Unk7F1DC66C(const TVector4 &a_rTarget, TFLOAT a_fDeltaTime)
{
    TVector4 vDirection = m_vUnk40 - a_rTarget;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength * 0.33333334f;
    static const TFLOAT s_afWeights[2] = {0.5f, 1.0f};
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afWeights[i] / fStretch, 0.0f);
        m_aoValues[i].Unk7F1F6ED4(a_fDeltaTime);
    }
    TFLOAT fMin = 0.0001f;
    TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
    TUnk7F1F6E64 *pValue = m_aoValues;
    for (TINT i = 0; i < 2; i++) {
        m_aoModels[i]->m_vUnk20 = vScale;
        m_aoModels[i]->Unk7F05D584(vDirection);
        m_aoModels[i]->Unk7F05BEC0(a_rTarget);
        m_aoModels[i]->Unk7F05CFAC(0, 0, pValue->m_fUnk0, pValue->m_fUnk4);
        pValue++;
    }
    m_oEnd->Unk7F05BEC0(a_rTarget);
}

void TUnk7F1DB3D8::Unk7F1DC84C()
{
    for (TINT i = 0; i < 2; i++)
        m_aoModels[i]->Unk7F05D8B4();
    m_oEnd->Unk7F05D8B4();
}

TUnk7F1DC898Beam::TUnk7F1DC898Beam()
    : m_pOwner(TNULL)
{
    m_pSystem78 = TNULL;
    m_fUnk70 = -1.0f;
    m_iUnkB0 = 1;
    m_iUnk6C = 0;
    m_pSystem74 = TNULL;
}

TUnk7F1DC898Beam::~TUnk7F1DC898Beam()
{
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 2; j++) {
            AModelInstance *pModel = m_aoModels[i][j];
            if (pModel != TNULL) {
                m_aoModels[i][j] = TNULL;
                lbl_801958A0->Unk7F05F410(pModel);
            }
        }
    }
    Unk7F1DD8F0();
}

void TUnk7F1DC898Beam::Unk7F1DC960(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_oEffect.Set(lbl_8019718C, lbl_80197188, 1.0f, 2.0f);
    m_fUnk7C = a_f1;
    m_fUnk80 = a_f2;
    m_fUnk84 = a_f3;
    for (TINT i = 0; i < 3; i++) {
        {
            TUnk7F05EF50 *pManager = lbl_801958A0;
            TString8 oName("fx_laserbeam", 0);
            m_aoModels[i][0] = pManager->Unk7F05F25C(oName);
        }
        {
            TUnk7F05EF50 *pManager = lbl_801958A0;
            TString8 oName("fx_laserbeamadd", 0);
            m_aoModels[i][1] = pManager->Unk7F05F25C(oName);
        }
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->Unk7F05C010(0);
            m_aoModels[i][j]->m_uiUnk14 |= 0x10;
            m_aoModels[i][j]->Unk7F05C808();
            m_aoModels[i][j]->Unk7F05CEC8(0, 0);
            TVector4 vScale(0.0f, 0.0f, 0.0f, TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98);
            m_aoModels[i][j]->Unk7F05D2F0(vScale);
        }
    }
    m_iUnkB0 = a_iUnk;
    m_pOwner = TNULL;
}

void TUnk7F1DC898Beam::Unk7F1DCDE4(const TVector4 &a_rStart, const TVector4 &a_rEnd)
{
    m_vUnkA0 = a_rEnd;
    m_iUnk6C = 1;
    m_fUnk70 = m_fUnk7C;
    m_vUnk90 = a_rStart;
    TVector4 vDirection = m_vUnkA0 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    m_iCount = TMath::FloorToInt(fLength * 0.33333334f);
    if (m_iCount == 0)
        m_iCount = 1;
    else if (m_iCount > 3)
        m_iCount = 3;
    vDirection.Multiply(1.0f / fLength);
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rStart;
    for (TINT i = 0; i < m_iCount; i++) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->m_vUnk20 = vScale;
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BBDC(mTransform);
            m_aoModels[i][j]->Unk7F05C010(1);
            m_aoModels[i][j]->Unk7F05C5A0(0.0f);
        }
    }
}

void TUnk7F1DC898Beam::Unk7F1DD554(const TVector4 &a_rStart, TFLOAT a_fDeltaTime)
{
    if (m_vUnkA0.IsEqual(a_rStart)) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT i = 0; i < m_iCount; i++) {
            for (TINT j = 0; j < 2; j++)
                m_aoModels[i][j]->m_vUnk20 = vScale;
        }
        return;
    }
    TVector4 vDirection = m_vUnkA0 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength / (TFLOAT)m_iCount * 0.33333334f;
    static const TFLOAT s_afWeights[2] = {1.0f, 2.0f};
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afWeights[i] / fStretch, 0.0f);
        m_aoValues[i].Unk7F1F6ED4(a_fDeltaTime);
    }
    for (TINT i = 0; i < m_iCount; i++) {
        TFLOAT fMin = 0.0001f;
        TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
        TVector4 vPosition;
        vPosition.Lerp4(a_rStart, m_vUnkA0, (TFLOAT)i / (TFLOAT)m_iCount);
        TUnk7F1F6E64 *pValue = m_aoValues;
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->m_vUnk20 = vScale;
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BEC0(vPosition);
            m_aoModels[i][j]->Unk7F05CFAC(0, 0, pValue->m_fUnk0, pValue->m_fUnk4);
            pValue++;
        }
    }
}

void TUnk7F1DC898Beam::Unk7F1DD090(const TVector4 &a_rStart, TFLOAT a_fDeltaTime)
{
    if (m_iUnk6C == 0)
        return;
    TVector4 vDirection = m_vUnkA0 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    if (fLength == 0.0f)
        return;
    vDirection.Multiply(1.0f / fLength);

    void *pFilter = TNULL;
    if (m_pOwner != TNULL)
        pFilter = ((ANTWorldEntity *)m_pOwner)->m_pUnk20;
    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    for (TINT i = 0; i < 0x100; i++) {
        TUnk7F0649Hit *pHit = &oHits.m_aHits[i];
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
    }
    TUnk7F063540WaterBombResult *pHit = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
        a_rStart, vDirection, fLength, &oHits, pFilter, TNULL, 0, -0x93, 0x27);
    if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U) {
        TVector4 vScaled = vDirection * fLength;
        TVector4 vHit = a_rStart + vScaled;
        TVector4 vHitPosition = vHit;
        ANTCharEntity *pEntity = (ANTCharEntity *)((TUINT8 *)pHit->m_pUnk34 - 0x18);
        void *pSource = TNULL;
        if (m_pOwner != TNULL)
            pSource = (TUINT8 *)m_pOwner + 0x18;
        pEntity->Unk7F084650(pSource, 0x60, &vHitPosition);
    }

    m_fUnk70 -= a_fDeltaTime;
    switch (m_iUnk6C) {
    case 1:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 2;
            m_fUnk70 = m_fUnk80;
            m_oEffect.Init(m_vUnkA0, TVector4::VEC_NEGY, 1);
            TVector4 vPosition = m_vUnkA0;
            vPosition.y += -0.02f;
            m_pSystem74 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197190, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (m_iUnkB0 == 1)
                m_pSystem78 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197184, vPosition, TVector4::VEC_NEGY, TTRUE);
            else
                m_pSystem78 = TNULL;
        }
        break;
    case 2:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 3;
            m_fUnk70 = m_fUnk84;
        }
        Unk7F1DD960();
        break;
    default:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 0;
            for (TINT i = 0; i < 3; i++) {
                m_aoModels[i][0]->Unk7F05C010(0);
                m_aoModels[i][1]->Unk7F05C010(0);
            }
            Unk7F1DD8F0();
            return;
        }
        Unk7F1DD960();
        break;
    }

    Unk7F1DD554(a_rStart, a_fDeltaTime);
    switch (m_iUnk6C) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk70 / m_fUnk7C;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    case 2:
        m_oEffect.Update(a_fDeltaTime);
        break;
    default: {
        TFLOAT fFade = m_fUnk70 / m_fUnk84;
        TUnk7F1DAB10 *pEffect = &m_oEffect;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        pEffect->Update(a_fDeltaTime);
        break;
    }
    }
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
    m_pEmitter = TNULL;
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

void TUnk7F1DF694::Unk7F1DF754(TINT a_iSlot, ANTWorldEntity *a_pEntity, TINT a_iCharacter)
{
    TUnk7F1DF694Slot *pSlot = &m_aSlots[a_iSlot];
    AParticle *pParticle = pSlot->m_pParticle;
    if (pParticle == TNULL) {
        if (m_pEmitter == TNULL) {
            AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_801971F4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            m_pEmitter = pSystem->Unk7F22CE88(lbl_801971F4);
        }
        pParticle = m_pEmitter->Unk7F233D80();
        pSlot->m_pParticle = pParticle;
    }
    if (pParticle != TNULL) {
        TVector4 vPosition = a_pEntity->m_vTranslation;
        vPosition.y += -0.02f;
        pParticle->m_vUnk10 = vPosition;
        Unk7F1DF6DC(pParticle, a_iCharacter + 1);
    }
    m_aSlots[a_iSlot].m_iId = (TINT)a_pEntity;
}

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static TFLOAT s_fMaxTilt = DegreesToRadians(50.0f);

void TUnk7F1DF694::Unk7F1DF8B0()
{
    TFLOAT fMaxTilt = s_fMaxTilt;
    for (TINT i = 0; i < 4; i++) {
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_aSlots[i].m_iId;
        if (pEntity == TNULL)
            continue;
        AParticle *pParticle = m_aSlots[i].m_pParticle;
        if (pParticle == TNULL)
            continue;

        TVector4 vPosition = pEntity->m_vTranslation;
        TBOOL bPlaced = TFALSE;
        TUnk7F063540Hits oHits;
        TFLOAT fDistance = 10.0f;
        oHits.m_iCount = 0;
        for (TINT j = 0; j < 0x100; j++) {
            TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
            pHitData->m_iUnk0 = 0;
            pHitData->m_iUnk4 = -1;
            pHitData->m_iUnk8 = -1;
            pHitData->m_fUnkC = -1.0f;
            pHitData->m_iUnk10 = 0;
        }
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            vPosition, TVector4::VEC_POSY, fDistance, &oHits, pEntity->m_pUnk20, TNULL, 2, -0xB1, 0x27);
        if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U && !(fDistance < 0.0f)) {
            if (Unk7F069704(pHit)->m_ucUnkB8 & 0x80) {
                TVector4 vOffset = TVector4::VEC_POSY * fDistance;
                TVector4 vGround = vPosition + vOffset;
                vGround.y += -0.02f;
                pParticle->m_vUnk10 = vGround;
                if (pParticle->m_uiUnk68 & 1) {
                    pParticle->m_vUnk40.z = 0.0f;
                } else if (!(pParticle->m_uiUnk68 & 4)) {
                    pParticle->m_vUnk40.x = -lbl_801984CC;
                    pParticle->m_vUnk40.z = 0.0f;
                    pParticle->m_vUnk40.y = 0.0f;
                }
                bPlaced = TTRUE;
            }
        }
        if (!bPlaced) {
            TFLOAT fDistance2 = 10.0f;
            oHits.m_iCount = 0;
            for (TINT j = 0; j < 0x100; j++) {
                TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
                pHitData->m_iUnk0 = 0;
                pHitData->m_iUnk4 = -1;
                pHitData->m_iUnk8 = -1;
                pHitData->m_fUnkC = -1.0f;
                pHitData->m_iUnk10 = 0;
            }
            TUnk7F0649Iterator oCur;
            TUnk7F0649Iterator oEnd;
            TUnk7F068444 *pHit2 = TUnk801958E8::ms_pSingleton->Unk7F063540(
                vPosition, TVector4::VEC_POSY, fDistance2, &oHits, pEntity->m_pUnk20, TNULL, 1, -0xB1, 0x27);
            Unk7F0649E0(&oCur, &oHits);
            if (pHit2 != TNULL) {
                Unk7F0649F4(&oEnd, &oHits);
                if (oCur.m_iUnk0 != oEnd.m_iUnk0 || oCur.m_pUnk4 != oEnd.m_pUnk4) {
                    TFLOAT fNegTilt = -fMaxTilt;
                    TVector4 vOffset = TVector4::VEC_POSY * fDistance2;
                    TVector4 vGround = vPosition + vOffset;
                    vGround.y += -0.02f;
                    pParticle->m_vUnk10 = vGround;
                    TUnk7F0649Hit *pHitData = &((TUnk7F0649Node *)oCur.m_pUnk4)[oCur.m_iUnk0].m_oHit;
                    TVector4 vNormal = Unk7F067D3C(pHitData);
                    TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                    TMath::Clip(fAngleX, fNegTilt, fMaxTilt);
                    TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                    TMath::Clip(fAngleZ, fNegTilt, fMaxTilt);
                    TFLOAT fX = -fAngleX - lbl_801984CC;
                    TFLOAT fZ = -fAngleZ - lbl_801984C8;
                    if (pParticle->m_uiUnk68 & 1) {
                        pParticle->m_vUnk40.z = fZ;
                    } else if (!(pParticle->m_uiUnk68 & 4)) {
                        pParticle->m_vUnk40.x = fX;
                        pParticle->m_vUnk40.y = 0.0f;
                        pParticle->m_vUnk40.z = fZ;
                    }
                    bPlaced = TTRUE;
                }
            }
        }
        if (!bPlaced) {
            vPosition.y += -0.02f;
            pParticle->m_vUnk10 = vPosition;
        }
    }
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

TUnk7F1DDAA8Aim::~TUnk7F1DDAA8Aim()
{
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 2; j++) {
            AModelInstance *pModel = m_aoModels[i][j];
            if (pModel != TNULL) {
                m_aoModels[i][j] = TNULL;
                lbl_801958A0->Unk7F05F410(pModel);
            }
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DDB58(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                                  TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_oEffect.Set(a_rEffectName, a_f1, a_f2);
    m_fUnk78 = a_f3;
    for (TINT i = 0; i < 3; i++) {
        m_aoModels[i][0] = lbl_801958A0->Unk7F05F25C(a_rName1);
        m_aoModels[i][1] = lbl_801958A0->Unk7F05F25C(a_rName2);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->Unk7F05C010(0);
            m_aoModels[i][j]->m_uiUnk14 |= 0x10;
            m_aoModels[i][j]->Unk7F05C808();
            m_aoModels[i][j]->Unk7F05CEC8(0, 0);
            TVector4 vScale(0.0f, 0.0f, 0.0f, TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98);
            m_aoModels[i][j]->Unk7F05D2F0(vScale);
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DDF50(const TVector4 &a_rPos, ANTWorldEntity *a_pTarget)
{
    m_pTarget = a_pTarget;
    m_fUnk70 = 0.25f;
    m_iUnk6C = 1;
    TVector4 vTarget = a_pTarget->m_vTranslation;
    TFLOAT fHeight = a_rPos.y;
    TFLOAT fExtent = a_pTarget->Unk7F084640()->y;
    TMath::Clip(fHeight, vTarget.y - (fExtent + fExtent), vTarget.y);
    m_vUnk80 = a_rPos;
    vTarget.y = fHeight;
    TVector4 vDirection = vTarget - a_rPos;
    TFLOAT fLength = vDirection.Magnitude();
    m_iCount = TMath::FloorToInt(fLength * 0.33333334f);
    if (m_iCount == 0)
        m_iCount = 1;
    else if (m_iCount > 3)
        m_iCount = 3;
    vDirection.Multiply(1.0f / fLength);
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rPos;
    for (TINT i = 0; i < m_iCount; i++) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->m_vUnk20 = vScale;
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BBDC(mTransform);
            m_aoModels[i][j]->Unk7F05C010(1);
            m_aoModels[i][j]->Unk7F05C5A0(0.0f);
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DE254(const TVector4 &a_rPos, TFLOAT a_fDeltaTime)
{
    if (m_iUnk6C == 0)
        return;
    m_fUnk70 -= a_fDeltaTime;
    switch (m_iUnk6C) {
    case 1:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 2;
            m_fUnk70 = m_fUnk78;
            TVector4 vTarget = m_pTarget->m_vTranslation;
            TFLOAT fHeight = a_rPos.y;
            TFLOAT fExtent = m_pTarget->Unk7F084640()->y;
            TMath::Clip(fHeight, vTarget.y - (fExtent + fExtent), vTarget.y);
            vTarget.y = fHeight;
            TVector4 vDirection = vTarget - a_rPos;
            TFLOAT fLength = vDirection.Magnitude();
            vDirection.Multiply(1.0f / fLength);
            TVector4 vPosition;
            if (m_pTarget->m_pUnk20->Unk7F068684(a_rPos, vDirection, fLength, 2) == 1) {
                TVector4 vScaled = vDirection * fLength;
                TVector4 vHit = a_rPos + vScaled;
                vPosition = vHit;
            } else {
                vPosition = vTarget;
            }
            vDirection.Set(-vDirection.x, -vDirection.y, -vDirection.z, vDirection.w);
            m_oEffect.Init(vPosition, vDirection, 0);
        }
        break;
    case 2:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 3;
            m_fUnk70 = 0.25f;
            m_oEffect.Stop();
        }
        break;
    default:
        if (!(m_fUnk70 > 0.0f)) {
            m_iUnk6C = 0;
            for (TINT i = 0; i < 3; i++) {
                m_aoModels[i][0]->Unk7F05C010(0);
                m_aoModels[i][1]->Unk7F05C010(0);
            }
            return;
        }
        break;
    }

    Unk7F1DE668(a_rPos, a_fDeltaTime);
    switch (m_iUnk6C) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk70 * 4.0f;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    case 2:
        m_oEffect.Update(a_fDeltaTime);
        break;
    default: {
        TFLOAT fFade = m_fUnk70 * 4.0f;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DE668(const TVector4 &a_rPos, TFLOAT a_fDeltaTime)
{
    TVector4 vTarget = m_pTarget->m_vTranslation;
    TFLOAT fHeight = a_rPos.y;
    TFLOAT fExtent = m_pTarget->Unk7F084640()->y;
    TMath::Clip(fHeight, vTarget.y - (fExtent + fExtent), vTarget.y);
    vTarget.y = fHeight;
    TVector4 vDirection = vTarget - a_rPos;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength / (TFLOAT)m_iCount * 0.33333334f;
    static const TFLOAT s_afWeights[2] = {0.5f, 1.0f};
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afWeights[i] / fStretch, 0.0f);
        m_aoValues[i].Unk7F1F6ED4(a_fDeltaTime);
    }
    for (TINT i = 0; i < m_iCount; i++) {
        TFLOAT fMin = 0.0001f;
        TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
        TVector4 vPosition;
        vPosition.Lerp4(a_rPos, vTarget, (TFLOAT)i / (TFLOAT)m_iCount);
        TUnk7F1F6E64 *pValue = m_aoValues;
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->m_vUnk20 = vScale;
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BEC0(vPosition);
            m_aoModels[i][j]->Unk7F05CFAC(0, 0, pValue->m_fUnk0, pValue->m_fUnk4);
            pValue++;
        }
    }
}

TUnk7F1DE9D0::~TUnk7F1DE9D0()
{
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 2; j++) {
            AModelInstance *pModel = m_aoModels[i][j];
            if (pModel != TNULL) {
                m_aoModels[i][j] = TNULL;
                lbl_801958A0->Unk7F05F410(pModel);
            }
        }
    }
}

void TUnk7F1DE9D0::Unk7F1DEA7C(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                               TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_oEffect.Set(a_rEffectName, a_f1, a_f2);
    m_fUnk84 = a_f3;
    for (TINT i = 0; i < 3; i++) {
        m_aoModels[i][0] = lbl_801958A0->Unk7F05F25C(a_rName1);
        m_aoModels[i][1] = lbl_801958A0->Unk7F05F25C(a_rName2);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->Unk7F05C010(0);
            m_aoModels[i][j]->m_uiUnk14 |= 0x10;
            m_aoModels[i][j]->Unk7F05C808();
            m_aoModels[i][j]->Unk7F05CEC8(0, 0);
            TVector4 vScale(0.0f, 0.0f, 0.0f, TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98);
            m_aoModels[i][j]->Unk7F05D2F0(vScale);
        }
    }
}

void TUnk7F1DE9D0::Unk7F1DEE74(const TVector4 &a_rStart, const TVector4 &a_rEnd)
{
    m_vUnk40 = a_rEnd;
    m_iUnk78 = 1;
    m_fUnk7C = 1.0f;
    m_vUnk90 = a_rStart;
    Unk7F1DEEFC();
}

void TUnk7F1DE9D0::Unk7F1DEEFC()
{
    TVector4 vDirection = m_vUnk40 - m_vUnk90;
    TFLOAT fLength = vDirection.Magnitude();
    m_iCount = TMath::FloorToInt(fLength * 0.33333334f);
    if (m_iCount == 0)
        m_iCount = 1;
    else if (m_iCount > 3)
        m_iCount = 3;
    vDirection.Multiply(1.0f / fLength);
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = m_vUnk90;
    for (TINT i = 0; i < m_iCount; i++) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->m_vUnk20 = vScale;
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BBDC(mTransform);
            m_aoModels[i][j]->Unk7F05C010(1);
            m_aoModels[i][j]->Unk7F05C5A0(0.0f);
        }
    }
}

void TUnk7F1DE9D0::Unk7F1DF154(const TVector4 &a_rStart, TFLOAT a_fDeltaTime)
{
    if (m_iUnk78 == 0)
        return;
    m_fUnk7C -= a_fDeltaTime;
    switch (m_iUnk78) {
    case 1:
        if (!(m_fUnk7C > 0.0f)) {
            m_iUnk78 = 2;
            m_fUnk7C = m_fUnk84;
            TVector4 vDirection = m_vUnk40 - a_rStart;
            vDirection.Multiply(1.0f / vDirection.Magnitude());
            vDirection.Set(-vDirection.x, -vDirection.y, -vDirection.z, vDirection.w);
            m_oEffect.Init(m_vUnk40, vDirection, 0);
        }
        break;
    case 2:
        if (!(m_fUnk7C > 0.0f)) {
            m_iUnk78 = 3;
            m_fUnk7C = 1.0f;
            m_oEffect.Stop();
        }
        break;
    default:
        if (!(m_fUnk7C > 0.0f)) {
            m_iUnk78 = 0;
            for (TINT i = 0; i < 3; i++) {
                m_aoModels[i][0]->Unk7F05C010(0);
                m_aoModels[i][1]->Unk7F05C010(0);
            }
            return;
        }
        break;
    }

    m_vUnk90 = a_rStart;
    Unk7F1DEEFC();
    Unk7F1DF410(a_rStart, a_fDeltaTime);
    switch (m_iUnk78) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fUnk7C;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    case 2:
        m_oEffect.Update(a_fDeltaTime);
        break;
    default: {
        TFLOAT fFade = m_fUnk7C;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->Unk7F05C5A0(fFade);
            m_aoModels[i][1]->Unk7F05C5A0(fFade);
        }
        break;
    }
    }
}

void TUnk7F1DE9D0::Unk7F1DF410(const TVector4 &a_rStart, TFLOAT a_fDeltaTime)
{
    TVector4 vDirection = m_vUnk40 - a_rStart;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength / (TFLOAT)m_iCount * 0.33333334f;
    static const TFLOAT s_afWeights[2] = {0.5f, 1.0f};
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afWeights[i] / fStretch, 0.0f);
        m_aoValues[i].Unk7F1F6ED4(a_fDeltaTime);
    }
    for (TINT i = 0; i < m_iCount; i++) {
        TFLOAT fMin = 0.0001f;
        TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
        TVector4 vPosition;
        vPosition.Lerp4(a_rStart, m_vUnk40, (TFLOAT)i / (TFLOAT)m_iCount);
        TUnk7F1F6E64 *pValue = m_aoValues;
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->m_vUnk20 = vScale;
            m_aoModels[i][j]->Unk7F05D584(vDirection);
            m_aoModels[i][j]->Unk7F05BEC0(vPosition);
            m_aoModels[i][j]->Unk7F05CFAC(0, 0, pValue->m_fUnk0, pValue->m_fUnk4);
            pValue++;
        }
    }
}

void TUnk7F1DDAA8Aim::Unk7F1DE964()
{
    for (TINT i = 0; i < m_iCount; i++) {
        for (TINT j = 0; j < 2; j++)
            m_aoModels[i][j]->Unk7F05D8B4();
    }
}
