// Unit 0x7F1F3524-0x7F1F399C (was part of game/ACalamitousShieldEffect.cpp):
// AShieldCalamitous, a shield for the Calamitous boss
// (include/game/AShieldCalamitous.h). Its impact effect is the source file
// before it, game/ACalamitousShieldEffect.cpp.
#include <new>
// Nothing here uses it, but the original's .rodata has its "" and
// "[ERROR] %s is to long..." after "bad_alloc" (as in the other shields).
#include "toshi/TRenderName.h"
#include "game/ACalamitous.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AShield.h"
#include "game/AShieldCalamitous.h"
#include "game/AShieldEffect.h"
#include "game/APropShieldGenerator.h"


TDEFINE_CLASS_NORUNTIME(AShieldCalamitous, AShield, 0x10000, 1);

AShieldCalamitous::AShieldCalamitous(void *a_pOwner, const TVector4 &a_rVec)
    : AShieldJimmy(a_pOwner, 1.0f)
{
    UpdateRadius();
    m_iHumCue = -1;
    m_vOffset = a_rVec;
}

AShieldCalamitous::~AShieldCalamitous()
{
}

void AShieldCalamitous::Raise()
{
    AShield::Raise();
    m_pCollision->m_iFlags = 0x80;
    TVector4 v = m_vTranslation;
    v.Add(m_vOffset);
    AShieldTurningEffect *pUnk = m_aTurningEffects;
    TINT i = 3;
    do {
        pUnk->Start(v);
        pUnk++;
    } while (--i);
}

void AShieldCalamitous::Lower()
{
    AShieldJimmy::Lower();
}

void AShieldCalamitous::Tick(TFLOAT a_fDeltaTime)
{
    AShieldJimmy::Tick(a_fDeltaTime);
}

void AShieldCalamitous::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 v = a_rcPosition;
    v.Add(m_vOffset);
    AShield::SetPosition(v);
    v.y += m_fSize * APropShieldGenerator::ms_fShieldHeight;
    AShieldTurningEffect *pUnk = m_aTurningEffects;
    TINT i = 3;
    do {
        pUnk->SetPosition(v);
        pUnk++;
    } while (--i);
}

void AShieldCalamitous::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (m_iShieldUp == 0)
        return;
    const TClass *pBossClass = &ACalamitous::ms_oClass;
    TObject *pObject = (TObject *)a_pSender;
    if (pObject->GetClass()->IsA(pBossClass))
        return;
    if (HasEffectFor((TObject *)a_pSender))
        return;
    AShieldEffect *pEffect = FindFreeEffect();
    if (!pEffect)
        return;
    TVector4 v = m_vTranslation;
    v.y += m_fSize * APropShieldGenerator::ms_fShieldHeight;
    pEffect->Start(v, a_pPosition, a_pSender);
}

TFLOAT AShieldCalamitous::UnkStrippedNegOne() { return -1.0f; }
TFLOAT AShieldCalamitous::UnkStrippedZero() { return 0.0f; }
