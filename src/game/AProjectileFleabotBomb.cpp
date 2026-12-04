// Unit 0x7F18146C-0x7F1820F8 (was game/Unk7F18146C.cpp):
// AProjectileFleabotBomb (include/game/AProjectileFleabotBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TRef.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ANTCharEntity.h"
#include "game/AShield.h"
#include "game/AAnimatableObject.h"
#include "game/APropPlatform.h"
#include "game/ASoundManager.h"
#include "game/TUnk801958E8.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/AProjectileFleabotBomb.h"

extern TPString8 lbl_80196FC4;
extern TPString8 lbl_80196FC8;
extern TPString8 lbl_80196F70;
extern const TINT lbl_80198068;

TDEFINE_CLASS(AProjectileFleabotBomb, AProjectile, 0x10000, 16);

AProjectileFleabotBomb::AProjectileFleabotBomb()
    : AProjectile(0x18),
      m_pOwner40(TNULL),
      m_pUnk44(TNULL),
      m_iUnk50(0),
      m_iUnk54(-1),
      m_fUnk58(-1.0f),
      m_pUnk5C(TNULL),
      m_oUnk60(this, 0xF48723FF, 3.0f)
{
    m_apUnk48[0] = TNULL;
    m_apUnk48[1] = TNULL;
}

AProjectileFleabotBomb::~AProjectileFleabotBomb() {}

// Set a particle's angles (m_vUnk40) or its 0x30 vector, unless its flags
// say otherwise: bit 0 takes z only, bit 2 keeps the old values. The zeros
// are parameters (loaded once, before the flag test), and ProDG emits the
// three stores in reverse order (z, y, x).
static inline void SetRotation(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiUnk68;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk40.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk40.x = a_fX;
        a_pParticle->m_vUnk40.y = a_fY;
        a_pParticle->m_vUnk40.z = a_fZ;
    }
}

static inline void SetUnk30(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiUnk68;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk30.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk30.x = a_fX;
        a_pParticle->m_vUnk30.y = a_fY;
        a_pParticle->m_vUnk30.z = a_fZ;
    }
}

void AProjectileFleabotBomb::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_fUnk58 = 0.0f;
    m_pUnk44 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FC4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk44) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk44)->Unk7F22CE88(lbl_80196FC4);
        for (TINT i = 0; i <= 1; i++) {
            m_apUnk48[i] = pObj->Unk7F233D80();
            if (m_apUnk48[i] == TNULL)
                continue;

            m_apUnk48[i]->m_vUnk10 = a_rUnk10;
            m_apUnk48[i]->m_fUnk5C = m_fUnk58;
            SetRotation(m_apUnk48[i], 0.0f, 0.0f, (TFLOAT)i * lbl_801984C8);
        }
    }

    if (m_apUnk48[0])
        SetUnk30(m_apUnk48[0], 0.0f, 0.0f, lbl_801984C8);
    if (m_apUnk48[1])
        SetUnk30(m_apUnk48[1], 0.0f, 0.0f, -lbl_801984C8);

    m_oUnk60.Unk7F1E1740();
}

void AProjectileFleabotBomb::Unk7F181800(const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_iUnk50 = 0;
    m_pUnk5C = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FC8, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectileFleabotBomb::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    m_oUnk60.Unk7F1E187C();
    for (TINT i = 0; i < 2; ++i) {
        if (m_apUnk48[i]) {
            m_apUnk48[i]->Reset();
            m_apUnk48[i] = TNULL;
        }
    }
    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF78();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->Unk7F22CF48(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Unk06();
    m_iUnk54 = -1;
    m_pOwner40 = TNULL;
    m_iUnk50 = 0;
}

void AProjectileFleabotBomb::Unk07()
{
    Unk06();
}

void AProjectileFleabotBomb::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50) {
        m_fUnk58 += a_fDeltaTime;
        if (!(m_fUnk58 <= 1.0f))
            m_fUnk58 = 1.0f;

        TMatrix44 oMatrix;
        TRef<AModelInstance> oRef(m_pOwner40->m_pAnimD0->GetModelInstance());
        oRef->Unk7F05C25C(m_iUnk54, oMatrix);
        m_vUnk10 = oMatrix.GetTranslation();

        for (TINT i = 0; i < 2; ++i) {
            if (m_apUnk48[i]) {
                m_apUnk48[i]->m_vUnk10 = m_vUnk10;
                m_apUnk48[i]->m_fUnk5C = m_fUnk58;
            }
        }
        Unk7F16C540();
    } else {
        m_vUnk20.y += a_fDeltaTime * 13.0f;

        TVector4 oStart(m_vUnk10);
        TVector4 oDirection(m_vUnk20);
        oDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_apUnk48[0])
            m_apUnk48[0]->m_vUnk10 = m_vUnk10;
        if (m_apUnk48[1])
            m_apUnk48[1]->m_vUnk10 = m_vUnk10;
        if (m_pUnk5C)
            m_pUnk5C->m_vUnk20 = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(oStart, m_vUnk10);

        TUnk7F0649List oList;
        TUnk7F0649Hit aHits[256];
        oList.m_pUnk0 = TNULL;
        for (TINT i = 0; i < 256; ++i) {
            aHits[i].m_iUnk0 = 0;
            aHits[i].m_iUnk4 = -1;
            aHits[i].m_iUnk8 = -1;
            aHits[i].m_fUnkC = -1.0f;
            aHits[i].m_iUnk10 = 0;
        }

        TUnk7F068444 *pHit = (TUnk7F068444 *)TUnk801958E8::ms_pSingleton->Unk7F063540(
            oStart, oDirection, fDistance, aHits, m_pOwner40->m_pUnk20,
            (void *)lbl_80198068, 0, -0x93, lbl_80198068);
        if (pHit) {
            TVector4 oImpact = oStart + oDirection * fDistance;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, oImpact.AsVector3(), -1.0f);

            ANTWorldEntity &rHitEntity = static_cast<ANTWorldEntity &>(*pHit->m_pUnk34);
            if (rHitEntity.GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity *pChar = static_cast<ANTCharEntity *>(&rHitEntity);
                if (!pChar->Unk7F0803B8())
                    pChar->Unk7F084650(m_pOwner40 ? static_cast<TObject *>(m_pOwner40) : TNULL, 0x54, &oImpact);
            } else {
                if (rHitEntity.GetClass()->IsA(&AShield::ms_oClass)) {
                    AShield *pShield = static_cast<AShield *>(&rHitEntity);
                    pShield->Unk7F084650(m_pOwner40 ? static_cast<TObject *>(m_pOwner40) : TNULL, 0x54, &oImpact);
                }
            }

            TVector4 oBack = oDirection;
            oBack.x = -oBack.x;
            oBack.y = -oBack.y;
            oBack.z = -oBack.z;
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F70, oImpact, oBack, TTRUE);

            TUnk7F0649Iterator oCurrent;
            TUnk7F0649Iterator oEnd;
            oEnd.m_iUnk0 = 0;
            oEnd.m_pUnk4 = TNULL;
            Unk7F0649E0(&oCurrent, &oList);
            for (;;) {
                Unk7F0649F4(&oCurrent, &oList);
                if (oCurrent.m_iUnk0 == oEnd.m_iUnk0 && oCurrent.m_pUnk4 == oEnd.m_pUnk4)
                    break;

                TUnk7F0649Node *pNode = &((TUnk7F0649Node *)oCurrent.m_pUnk4)[oCurrent.m_iUnk0];
                if (pNode->m_oHit.m_iUnk10 == 0 ||
                    static_cast<ANTWorldEntity &>(*(TObject *)pNode->m_oHit.m_iUnk10).GetClass()->IsA(&APropPlatform::ms_oClass)) {
                    TUnk80195D50::ms_pSingleton->Unk7F1E0B30(
                        static_cast<ANTCharEntity *>(m_pOwner40), 0x54, &oImpact, 2,
                        1.0f, 16.0f, -90.0f, 0.35f);
                    break;
                }
                ++oCurrent.m_iUnk0;
            }
        }
    }

    if (m_oUnk60.m_pUnk8)
        m_oUnk60.Unk7F1E18F0();
}

// The original has a function here that nothing calls, so the linker left it
// out: its constants, -1.0f and 0.0f, stayed in .rodata before the vtable.
TSTRIPPED TFLOAT AProjectileFleabotBomb::UnkStripped(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return -1.0f;
    return 0.0f;
}
