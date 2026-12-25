// Unit 0x7F1F399C-0x7F1F3E1C (was game/AShieldCalamitousCrocker.cpp):
// AShieldCalamitousCrocker (include/game/AShieldCalamitousCrocker.h).
#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/ACrockerShieldEffect.h"
#include "game/ACalamitous.h"
#include "game/ACameraCollisionEdge.h"

// The shield's pooled name.
extern TPString8 g_strFxCrockershield __asm__("g_strFxCrockershield");
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");

TDEFINE_CLASS_NORUNTIME(AShieldCalamitousCrocker, AShield, 0x10000, 1);

AShieldCalamitousCrocker::AShieldCalamitousCrocker(void *a_pUnk, const TVector4 &a_rUnk)
    : AShield(g_strFxCrockershield, TString8("fx_crockershieldglow"), a_pUnk, 1.0f)
{
    UpdateRadius();
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        *pp = new ACrockerShieldEffect();
        pp++;
    } while (--i);
    m_vOffset = a_rUnk;
    m_iHumCue = -1;
}

AShieldCalamitousCrocker::~AShieldCalamitousCrocker()
{
    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldCalamitousCrocker::Raise()
{
    AShield::Raise();
    m_pCollision->m_iFlags = 0x80;
}

void AShieldCalamitousCrocker::Lower()
{
    AShield::Lower();
}

void AShieldCalamitousCrocker::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp == 1)
        AShield::Tick(a_fDeltaTime);
}

void AShieldCalamitousCrocker::SetPosition(const TVector4 &a_rcPosition)
{
    // The shield sits at the position plus its offset at 0x180.
    TVector4 vPosition = a_rcPosition;
    vPosition.Add(m_vOffset);
    AShield::SetPosition(vPosition);
}

void AShieldCalamitousCrocker::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    TObject *pObject = (TObject *)a_pUnk;
    if (m_iShieldUp != 0) {
        TClass *pClass = &ACalamitous::ms_oClass;
        if (!pObject->GetClass()->IsA(pClass) && !HasEffectFor(pObject)) {
            AShieldEffect *p = FindFreeEffect();
            if (p) {
                TVector4 v = m_vTranslation;
                v.y += m_fSize * g_fShieldHeight;
                p->Start(v, a_pOut, a_pUnk);
            }
        }
    }
}

TFLOAT AShieldCalamitousCrocker::UnkStrippedNegOne() { return -1.0f; }
TFLOAT AShieldCalamitousCrocker::UnkStrippedZero() { return 0.0f; }
