// Unit 0x7F0E76A0-0x7F0E7EE0: AJellyFishHarvesterBehaviour
// (include/game/AJellyFishHarvesterBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the first float.
#include "toshi/TRenderName.h"
#include "game/AJellyFishHarvesterBehaviour.h"
#include "game/AJellyFishHarvesterSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponShrinkGunTargets.h"

// A free function in game/Unk7F0E25F8.cpp: it tests whether the harvester
// (the entity at m_pUnk0C minus its 0x10-byte AEnemy list-node base) can be
// harpooned.

// Written out instead of TDEFINE_CLASS: the original puts the constructor,
// the destructor and the create functions before the initialise functions.
TClass *AJellyFishHarvesterBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvesterBehaviour::CreateTObject() { return new AJellyFishHarvesterBehaviour(); }
TObject *AJellyFishHarvesterBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvesterBehaviour(); }

AJellyFishHarvesterBehaviour::AJellyFishHarvesterBehaviour()
{
    m_iUnk120 = 0;
}

AJellyFishHarvesterBehaviour::~AJellyFishHarvesterBehaviour() {}

void AJellyFishHarvesterBehaviour::InitialiseClass() {}
void AJellyFishHarvesterBehaviour::DeinitialiseClass() {}

TClass AJellyFishHarvesterBehaviour::ms_oClass("AJellyFishHarvesterBehaviour", &AEnemyBehaviour::ms_oClass,
                                               AJellyFishHarvesterBehaviour::CreateTObject,
                                               AJellyFishHarvesterBehaviour::CreateTObjectInPlace,
                                               AJellyFishHarvesterBehaviour::InitialiseClass,
                                               AJellyFishHarvesterBehaviour::DeinitialiseClass, 0x10000,
                                               sizeof(AJellyFishHarvesterBehaviour), 16);

void AJellyFishHarvesterBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    AEnemyBehaviour::Unk7F1B7740(a_iUnk, a_pUnk);
}

void AJellyFishHarvesterBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == 0) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084688() != 0)
        return;

    Unk7F1B8028();
    if (Unk7F1B9338() == 0) {
        Unk7F1B9C64(Unk7F1B9C6C());
    }

    TINT iStateId;
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F08466C() != 0) {
        iStateId = 1;
        Unk7F0E7DB8(1);
    } else {
        const TVector4 &vPos = ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
        TVector4 v = vPos - Unk7F1B93D4();
        v.y = 0.0f;
        TFLOAT fMagnitude = v.Magnitude();

        switch (m_iUnk120) {
        case 1:
            Unk7F0E7DB8(2);
            iStateId = 0x42;
            Unk7F0E77A4();
            if (Unk7F0E7C6C())
                iStateId = 0x41;
            break;
        case 2:
                        if (!(fMagnitude >= 1.4f)) {
                if (((AJellyFishHarvester *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0E4A24() != 0) {
                    Unk7F0E7DB8(3);
                    iStateId = 0x43;
                } else {
                    iStateId = 0x41;
                    Unk7F1B9434();
                    Unk7F0E77A4();
                }
            } else {
                iStateId = 0x42;
                if (Unk7F0E7C6C())
                    iStateId = 0x41;
            }
            break;
        case 3:
            if (((AJellyFishHarvester *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0E4A24() != 0) {
                iStateId = 0x43;
            } else {
                Unk7F0E7DB8(2);
                iStateId = 0x41;
                Unk7F1B9434();
                Unk7F0E77A4();
            }
            break;
        default:
            Unk7F0E7DB8(1);
            iStateId = 1;
            break;
        }
    }

    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AJellyFishHarvesterSchedule>()->Unk7F1C1548(iStateId);
}

void AJellyFishHarvesterBehaviour::Unk7F0E77A4()
{
    TVector4 v = Unk7F1B93D4();
    TVector4 *pV = &v;

    TBOOL bSame = pV->IsEqual(TVector4::VEC_ZERO);
    if (bSame)
        Unk7F1B7F84(&m_vec130);
    else
        m_vec130 = *pV;
}

TVector4 AJellyFishHarvesterBehaviour::Unk7F0E7C08()
{
    TVector4 v = m_vec130;
    v.y = ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.y;
    return v;
}

TBOOL AJellyFishHarvesterBehaviour::Unk7F0E7C6C()
{
    TVector4 vFacing;
    TVector4 vDirection;
    vDirection = m_vec130 - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
    vDirection.NormaliseXZ();
    vFacing = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
    vFacing.NormaliseXZ();
    return vFacing.GetAngleBetweenVector(vDirection) >= 0.3f;
}


// Stand-in for an inline member the original linker stripped: its -1.0f
// follows the other float constants in this unit's .rodata.
TFLOAT AJellyFishHarvesterBehaviour::UnkStripped() { return -1.0f; }

void AJellyFishHarvesterBehaviour::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    AEnemyBehaviour::Unk7F1B88AC(a_pSender, a_iId, a_rcUnk);
    Unk7F0E7DB8(3);
}

void AJellyFishHarvesterBehaviour::Unk7F0E7DB8(TINT a_iState)
{
    m_iUnk120 = a_iState;
}
