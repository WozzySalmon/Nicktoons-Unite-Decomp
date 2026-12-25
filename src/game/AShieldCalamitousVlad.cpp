// Unit 0x7F1F429C-0x7F1F4734: AShieldCalamitousVlad
// (include/game/AShieldCalamitousVlad.h). Its parent AShieldVlad is in
// game/ABobShieldImpact.cpp; the Calamitous boss is in game/ACalamitous.cpp.

#include <new>
// The original has TRenderName.h's "" and "[ERROR] ..." after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/ACameraCollisionEdge.h"

// The shared -0.65f in .sdata2, reached through r13.
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");

// Written first so GetClass is the file's first global symbol and the
// _GLOBAL_.I/.D names match the original's.
TDEFINE_CLASS_NORUNTIME(AShieldCalamitousVlad, AShield, 0x10000, 1);

AShieldCalamitousVlad::AShieldCalamitousVlad(TINT a_iUnk, const TVector4 &a_rcVec)
    : AShieldVlad(a_iUnk, 1.0f)
{
    UpdateRadius();
    m_iHumCue = -1;
    m_vecOffset = a_rcVec;
}

TFLOAT AShieldCalamitousVlad::UnkStrippedMinusOne()
{
    return -1.0f;
}

TFLOAT AShieldCalamitousVlad::UnkStrippedZero()
{
    return 0.0f;
}

AShieldCalamitousVlad::~AShieldCalamitousVlad()
{
}

void AShieldCalamitousVlad::Raise()
{
    AShield::Raise();
    m_pCollision->m_iFlags = 0x80;
    TVector4 v = m_vTranslation;
    v.Add(m_vecOffset);
    for (TINT i = 0; i < 3; i++)
        m_aGhostEffects[i].Start(v);
}

void AShieldCalamitousVlad::Lower()
{
    AShieldVlad::Lower();
}

void AShieldCalamitousVlad::Tick(TFLOAT a_fDeltaTime)
{
    AShieldVlad::Tick(a_fDeltaTime);
}

void AShieldCalamitousVlad::SetPosition(const TVector4 &a_rcVec)
{
    TVector4 v = a_rcVec;
    v.Add(m_vecOffset);
    AShield::SetPosition(v);
    v.y += m_fSize * g_fShieldHeight;
    for (TINT i = 0; i < 3; i++)
        m_aGhostEffects[i].SetPosition(v);
}

void AShieldCalamitousVlad::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iShieldUp != 0) {
        TObject *pObject = (TObject *)a_pUnk;
        const TClass *pClass = &ACalamitous::ms_oClass;
        if (!pObject->GetClass()->IsA(pClass) && !HasEffectFor(pObject)) {
            AShieldEffect *pEffect = FindFreeEffect();
            if (pEffect) {
                TVector4 v = m_vTranslation;
                v.Add(m_vecOffset);
                pEffect->Start(v, a_pOut, a_pUnk);
            }
        }
    }
}
