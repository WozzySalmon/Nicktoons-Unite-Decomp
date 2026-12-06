// Unit 0x7F1F69B8-0x7F1F8024 (was game/Unk7F1F69B8.cpp): AWalkerShield
// (include/game/AWalkerShield.h), the walker's shield effect. This unit also
// holds the animated-value helpers in include/game/TUnk7F1F6E64.h and
// include/game/TUnk7F1F6A24.h.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWalkerShield.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F1F6A24.h"
#include "toshi/TStringManager.h"

extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80197034 __asm__("lbl_80197034");
void Unk7F0246C8(TFLOAT a_fUnk) __asm__("Unk7F0246C8__12TUnk7F02496Cf");

TDEFINE_CLASS_NORUNTIME(AWalkerShield, ANTWorldEntityAnimated, 0x10000, 1);

// ---------------------------------------------------------------------------
// The value with two floats and a vtable at 0x8.

TUnk7F1F69B8::TUnk7F1F69B8()
    : m_fUnk0(0.0f), m_fUnk4(0.0f)
{
}

void TUnk7F1F69B8::Unk7F1F69DC()
{
    m_fUnk0 = 0.0f;
    m_fUnk4 = 0.0f;
}

TUnk7F1F6E64::TUnk7F1F6E64()
    : TUnk7F1F69B8(), m_fUnkC(0.0f), m_fUnk10(0.0f)
{
}

TUnk7F1F6E64::TUnk7F1F6E64(TFLOAT a_fUnk0, TFLOAT a_fUnk4)
    : TUnk7F1F69B8(), m_fUnkC(a_fUnk0), m_fUnk10(a_fUnk4)
{
}

void TUnk7F1F6E64::Set(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    m_fUnkC = a_fFirst;
    m_fUnk10 = a_fSecond;
}

TFLOAT TUnk7F1F6E64::GetUnkC() const
{
    return m_fUnkC;
}

void TUnk7F1F6E64::Unk7F1F6ED4(TFLOAT a_fDelta)
{
    if (m_fUnkC != 0.0f) {
        m_fUnk0 = m_fUnkC * a_fDelta + m_fUnk0;
        while (!(m_fUnk0 <= 1.0f))
            m_fUnk0 -= 1.0f;
        if (!(m_fUnk0 >= 0.0f)) {
            do {
                m_fUnk0 += 1.0f;
            } while (m_fUnk0 < 0.0f);
        }
    }
    if (m_fUnk10 != 0.0f) {
        m_fUnk4 = m_fUnk10 * a_fDelta + m_fUnk4;
        while (!(m_fUnk4 <= 1.0f))
            m_fUnk4 -= 1.0f;
        if (!(m_fUnk4 >= 0.0f)) {
            do {
                m_fUnk4 += 1.0f;
            } while (m_fUnk4 < 0.0f);
        }
    }
}

// ---------------------------------------------------------------------------
// The value driven by a vector of (duration, value) pairs.

TUnk7F1F6A24::TUnk7F1F6A24(TFLOAT a_fDuration)
    : TUnk7F1F69B8(), m_oVector(&lbl_80197624, 4, 4),
      m_fDuration(a_fDuration), m_fElapsed(0.0f), m_iIndex(0)
{
}

inline TUnk7F1F6A24::~TUnk7F1F6A24()
{
}

void TUnk7F1F6A24::SetElapsed(TFLOAT a_fElapsed)
{
    m_fElapsed = a_fElapsed;
}

void TUnk7F1F6A24::Add(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    TUnk7F1F6A94 oPair;
    oPair.m_fFirst = a_fFirst;
    oPair.m_fSecond = a_fSecond;
    m_oVector.PushBack(oPair);
}

void TUnk7F1F6A24::SetIndex(TINT a_iIndex)
{
    m_iIndex = a_iIndex;
}

void TUnk7F1F6A24::Unk7F1F6ED4(TFLOAT a_fDelta)
{
    m_fElapsed = m_fElapsed + a_fDelta;
    if (!(m_fDuration > m_fElapsed)) {
        do {
            m_fElapsed = m_fElapsed - m_fDuration;
            m_iIndex = (m_iIndex + 1) % m_oVector.Size();
        } while (!(m_fDuration > m_fElapsed));
    }
    TUnk7F1F6A94 &rPair = m_oVector[m_iIndex];
    m_fUnk0 = rPair.m_fFirst;
    m_fUnk4 = rPair.m_fSecond;
}

TUnk7F1F6C94::TUnk7F1F6C94(TFLOAT a_fDuration)
    : TUnk7F1F6A24(a_fDuration)
{
}

TUnk7F1F6C94::~TUnk7F1F6C94()
{
}

void TUnk7F1F6C94::Unk7F1F6ED4(TFLOAT a_fDelta)
{
    m_fElapsed = m_fElapsed + a_fDelta;
    if (!(m_fDuration > m_fElapsed)) {
        do {
            m_fElapsed = m_fElapsed - m_fDuration;
            TINT iRandom;
            do {
                iRandom = ARandom::ms_pSingleton->m_oRandom.GetInt(m_oVector.Size());
            } while (iRandom == m_iIndex);
            m_iIndex = iRandom;
        } while (!(m_fDuration > m_fElapsed));
    }
    TUnk7F1F6A94 &rPair = m_oVector[m_iIndex];
    m_fUnk0 = rPair.m_fFirst;
    m_fUnk4 = rPair.m_fSecond;
}

// ---------------------------------------------------------------------------
// AWalkerShield.

AWalkerShield::AWalkerShield()
    : ANTWorldEntityAnimated(lbl_80197034), m_iUnk150(0), m_pAnimation154(TNULL),
      m_fUnk158(0.0f), m_oModel15C(TNULL), m_oValue160(0.33f, 0.0f),
      m_fUnk174(0.0f), m_oModel178(TNULL), m_fUnk1AC(0.0f), m_iSound1B0(-1)
{
    for (TINT i = 0; i < 3; i++)
        m_aObjects17C[i].Initialise();

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C808();
    }

    BuildAnimation();
    m_pAnimD0->PlayAnimation(lbl_80196E60);
    Unk7F0246C8(2.0f);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_walkershieldadd", 0);
        m_oModel15C = pManager->Unk7F05F25C(oName);
    }
    m_oModel15C->Unk7F05CBEC();
    m_oModel15C->Unk7F05CEC8(0, 0);

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_walkershieldglow", 0);
        m_oModel178 = pManager->Unk7F05F25C(oName);
    }
    m_oModel178->Unk7F05C808();

    for (TINT i = 0; i < 3; i++) {
        TString8 oName(0);
        oName.Format("dummy0%d", i + 1);
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            TString8 oCopy(oName, 0);
            m_aiIndices1A0[i] = oModel->Unk7F05C1C0(oCopy);
        }
        m_aObjects17C[i].Set(i, 0.5f * (TFLOAT)i * 0.333333f);
    }
    Unk7F08461C(0);
}

AWalkerShield::~AWalkerShield()
{
    if (m_oModel178) {
        AModelInstance *pModel = m_oModel178.Get();
        m_oModel178 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oModel15C) {
        AModelInstance *pModel = m_oModel15C.Get();
        m_oModel15C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pAnimation154);
    }
    if (m_pAnimation154) {
        delete m_pAnimation154;
        m_pAnimation154 = TNULL;
    }
    for (TINT i = 2; i >= 0; i--)
        m_aObjects17C[i].Unk7F1F8128(0);
    m_oModel178 = TNULL;
    m_oModel15C = TNULL;
    this->ANTWorldEntityAnimated::~ANTWorldEntityAnimated();
}

void AWalkerShield::BuildAnimation()
{
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        if (m_pAnimation154 != TNULL) {
            delete m_pAnimation154;
        }
        m_pAnimation154 = new TUnk7F022F6C(&lbl_80197624);
    }
    TUnk7F023748 oVec;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_pAnimation154->Unk7F02322C(&lbl_80196E60, oModel->Unk7F05BBAC(), oVec);
    }
    TRef<ANamedAnimationSet> oSet2(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
    oSet2->Unk7F023B34(m_pAnimation154);
}

void AWalkerShield::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    m_oModel15C->Unk7F05C010(a_iUnk);
    m_oModel178->Unk7F05C010(a_iUnk);
    for (TINT i = 0; i < 3; i++)
        m_aObjects17C[i].Unk7F1F8244(a_iUnk);
}

void AWalkerShield::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntityAnimated::Unk7F083FF4(a_rcTransform);
    m_oModel15C->Unk7F05BBDC(a_rcTransform);
    m_oModel178->Unk7F05BBDC(a_rcTransform);
    for (TINT i = 0; i < 3; i++) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_aiIndices1A0[i], oMatrix);
        m_aObjects17C[i].Unk7F1F8268(oMatrix);
    }
}

void AWalkerShield::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::Unk7F084118(a_rcPosition);
    m_oModel15C->Unk7F05BEC0(a_rcPosition);
    m_oModel178->Unk7F05BEC0(a_rcPosition);
    for (TINT i = 0; i < 3; i++) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_aiIndices1A0[i], oMatrix);
        m_aObjects17C[i].Unk7F1F828C(*(const TVector4 *)&oMatrix);
    }
}

void AWalkerShield::Unk7F1F7B64()
{
    if (m_iUnk150 == 0) {
        m_iUnk150 = 1;
        m_fUnk158 = 1.0f;
        m_fUnk174 = 0.0f;
        m_fUnk1AC = 0.0f;
        m_oValue160.Unk7F1F69DC();
        m_iSound1B0 = ASoundManager::ms_pSingleton->Unk7F03CE84(0x33, m_vTranslation.AsVector3(), -1.0f);
    }
}

void AWalkerShield::Unk7F1F7BE0()
{
    if (((TUINT)(m_iUnk150 - 1) <= 1U) && m_iSound1B0 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound1B0);
        m_iSound1B0 = -1;
    }
    if (m_iUnk150 == 2) {
        m_iUnk150 = 3;
        m_fUnk158 = 0.33f;
    } else if (m_iUnk150 == 1) {
        m_iUnk150 = 3;
        m_fUnk158 = (1.0f - m_fUnk158) * 0.33f;
    }
}

void AWalkerShield::Unk7F082B5C(TFLOAT a_fDelta)
{
    if (m_iUnk150 == 0)
        return;

    ANTWorldEntityAnimated::Unk7F082B5C(a_fDelta);
    TFLOAT fStrength = 1.0f;
    if (m_iUnk150 == 1) {
        if (m_fUnk158 == 1.0f)
            Unk7F08461C(1);
        TFLOAT fTime = m_fUnk158 - a_fDelta;
        m_fUnk158 = fTime;
        if (!(fTime > 0.0f)) {
            m_iUnk150 = 2;
        } else {
            fStrength = 1.0f - fTime;
        }
    } else if (m_iUnk150 == 3) {
        TFLOAT fTime = m_fUnk158 - a_fDelta;
        m_fUnk158 = fTime;
        if (!(fTime > 0.0f)) {
            m_iUnk150 = 0;
            Unk7F08461C(0);
            return;
        }
        fStrength = fTime * 3.030303f;
    }

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C5A0(fStrength);
    }
    m_oModel178->Unk7F05C5A0(fStrength);

    m_fUnk1AC += a_fDelta;
    while (!(0.5f > m_fUnk1AC))
        m_fUnk1AC -= 0.5f;
    for (TINT i = 0; i < 3; i++)
        m_aObjects17C[i].Unk7F1F82B0(m_fUnk1AC, fStrength);

    m_fUnk174 += a_fDelta;
    while (!(m_fUnk174 < 1.0f))
        m_fUnk174 -= 1.0f;

    TFLOAT fScale;
    if (!(0.5f <= m_fUnk174))
        fScale = ((1.0f - ((m_fUnk174 / 0.5f) - 1.0f)) * 0.5f) + 0.5f;
    else
        fScale = ((m_fUnk174 / 0.5f) * 0.5f) + 0.5f;

    m_oModel15C->Unk7F05C5A0(fStrength * fScale);
    m_oValue160.Unk7F1F6ED4(a_fDelta);
    m_oModel15C->Unk7F05CFAC(0, 0, m_oValue160.m_fUnk0, m_oValue160.m_fUnk4);
}
