// Unit 0x7F1F2CDC-0x7F1F31EC: AShieldDoomsday (include/game/AShieldDoomsday.h).
// The Vlad shield: an AShield with three shield-impact effects at 0x150.

#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AShieldDoomsday.h"
#include "game/APlayerEntity.h"

TDEFINE_CLASS_NORUNTIME(AShieldDoomsday, AShield, 0x10000, 1);

AShieldDoomsday::AShieldDoomsday(void *a_pOwner)
    : AShield(g_strFxVladshield, TString8("fx_vladshieldglow", TNULL), a_pOwner, 1.25f)
{
    AShieldEffect **pp = m_apEffects;
    for (TINT i = 3; i != 0; i--) {
        *pp = new ADoomsdayShieldEffect;
        pp++;
    }
    m_iHumCue = 0xA0;
}

AShieldDoomsday::~AShieldDoomsday()
{
    AShieldDoomsday::Lower();

    AShieldEffect **pp = m_apEffects;
    TINT i = 3;
    do {
        AShieldEffect *p = *pp++;
        if (p)
            delete p;
    } while (--i);
}

void AShieldDoomsday::Raise()
{
    AShield::Raise();
    m_iShieldUp = 1;
    SetVisible(1);
    m_pCollision->m_iFlags = 0;

    {
        TRef<AModelInstance> refModel(m_pAnimatable->GetModelRef());
        refModel->SetOpacity(g_fShieldRaisedOpacity);
    }

    TVector4 vec;
    ((APlayerEntity *)m_pProtected)->GetPosition(vec);
    SetPosition(vec);
    m_pModel168->SetVisible(1);
    SetInHash(1);
}

void AShieldDoomsday::Lower()
{
    if (m_iShieldUp)
        AShield::Lower();
}

void AShieldDoomsday::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (!m_iShieldUp)
        return;
    switch (a_iMessage) {
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 0x6F:
        Lower();
        return;
    default:
        break;
    }
    if (HasEffectFor(a_pSender))
        return;
    AShieldEffect *pEffect = FindFreeEffect();
    if (!pEffect)
        return;
    TVector4 vec = m_vTranslation;
    vec.y += APropShieldGenerator::ms_fShieldHeight * 1.25f;
    pEffect->Start(vec, a_pPosition, a_pSender);
}

TFLOAT AShieldDoomsday::UnkStrippedMinusOne()
{
    return -1.0f;
}

void AShieldDoomsday::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iShieldUp)
        AShield::Tick(a_fDeltaTime);
}

void AShieldDoomsday::SetPosition(const TVector4 &a_rcPosition)
{
    AShield::SetPosition(a_rcPosition);
}
