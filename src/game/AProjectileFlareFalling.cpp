// Unit 0x7F180A14-0x7F18146C: AProjectileFlareFalling
// (include/game/AProjectileFlareFalling.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"
#include "game/AProjectileFlareFalling.h"
#include "game/ACollisionManager2.h"
#include "game/AEnemy.h"
#include "game/ARandom.h"
#include "game/APropIgnitableBreakable.h"
#include "game/APropInteractable.h"
#include "game/AEntityHash.h"

// A pooled name (a TPString8Initialiser table fills it in).
extern TPString8 lbl_80196F94;


TDEFINE_CLASS(AProjectileFlareFalling, AProjectile, 0x10000, 16);

AProjectileFlareFalling::AProjectileFlareFalling()
    : AProjectile(0xC), m_iUnk40(0), m_pUnk44(TNULL), m_pUnk48(TNULL),
      m_oUnk4C(), m_oUnk5C(this, 0xFFD3FCFF, 3.0f), m_iUnk6C(0)
{
}

AProjectileFlareFalling::~AProjectileFlareFalling() {}

void AProjectileFlareFalling::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();

    m_fUnk58 = 4.0f;
    m_pUnk48 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        lbl_80196F94, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk48) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk48)->GetEmitter(lbl_80196F94);
        m_pUnk44 = (AParticle *)pObj->EmitOne();
        if (m_pUnk44) {
            m_pUnk44->m_vUnk10 = a_rUnk10;
            m_pUnk44->m_fUnk5C = 1.5625f;
        }
    }
    m_oUnk5C.Start();
}

void AProjectileFlareFalling::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk58 -= a_fDeltaTime;
    if (m_fUnk58 <= 0.0f) {
        Finish();
        return;
    }

    if (m_pUnk44) {
        m_pUnk44->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, GetShadowScale());
    }

    if (m_iUnk6C != 0 && m_pUnk44) {
        TFLOAT fScale = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.75f, 1.25f) * 0.25f;
        m_pUnk44->m_fUnk5C = fScale * m_fUnk58 / 0.64f;
    }

    m_iUnk6C ^= 1;
    m_vUnk20.y += a_fDeltaTime * 4.0f;
    m_vUnk20.Add(m_vUnk20 * -4.0f * a_fDeltaTime);

    TVector4 vOld(m_vUnk10);
    AProjectile::Update(a_fDeltaTime);

    TVector4 vDelta = m_vUnk10 - vOld;
    TFLOAT fMagnitude = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fMagnitude);

    if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vOld, vDelta, fMagnitude, TNULL, TNULL, 8, 0x41, 0x27) != TNULL) {
        m_vUnk20 = TVector4::VEC_ZERO;
        m_vUnk10 = vOld;
        Finish();
        return;
    }

    if (m_pUnk44) {
        m_pUnk44->m_vUnk10 = m_vUnk10;
    }
    m_oUnk5C.UpdateBelowOwner();
    IgniteNearby(5.0f);
}

void AProjectileFlareFalling::IgniteNearby(TFLOAT a_fUnk)
{
    TVector4 oBox(m_vUnk10);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&oBox, a_fUnk, &uiCount, TNULL, 0, 500, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&APropIgnitableBreakable::ms_oClass) ||
            apFound[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
            apFound[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 7, &oBox);
        } else if (apFound[i].m_pEntity->IsA(&AEnemy::ms_oClass)) {
            // The search result points at the ANTCharEntity part of the enemy,
            // whose AEnemy owner sits 0x10 before it.
            ANTWorldEntity &rEntity = *apFound[i].m_pEntity;
            AEnemy &rEnemy = static_cast<AEnemy &>(rEntity);
            // A stunned or otherwise busy enemy is only lit when slot 85
            // returns something.
            if ((rEnemy.IsKnockedDown() == 0 && rEnemy.IsResized() == 0 &&
                 rEnemy.IsResizing() == 0) ||
                rEnemy.GetPhasedOut() != TNULL) {
                rEnemy.HandleMessage(static_cast<TObject *>(this), 7, &oBox);
            }
        }
    }
}

void AProjectileFlareFalling::Finish()
{
    AProjectile::Finish();

    if (m_pUnk44) {
        m_pUnk44->Reset();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk48) {
        m_pUnk48->Kill();
        m_pUnk48 = TNULL;
    }
    m_oUnk5C.Stop();
    m_iUnk40 = 0;
}

void AProjectileFlareFalling::OnLifeTimeEnd()
{
    Finish();
}

TFLOAT AProjectileFlareFalling::GetShadowHeight()
{
    if (m_pUnk44 != TNULL)
        return m_pUnk44->m_fUnk5C;
    return 0.0f;
}

TFLOAT AProjectileFlareFalling::GetShadowScale()
{
    TFLOAT fMin = 1.0f;
    TFLOAT fValue = (m_fUnk58 + m_fUnk58) * 0.25f;
    return TMath::Min(fMin, fValue);
}

TFLOAT AProjectileFlareFalling::UnkStripped()
{
    return -1.0f;
}
