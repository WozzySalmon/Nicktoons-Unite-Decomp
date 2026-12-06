// Unit 0x7F105464-0x7F105A7C: APopperBehaviour, the popper enemy's AI behaviour.

#include <new>
// The original's .rodata has this header's "[ERROR] %s..." string between
// "bad_alloc" and the constructor's -1.0f.
#include "toshi/TRenderName.h"
#include "game/APopperBehaviour.h"
#include "game/APopperSchedule.h"
#include "game/AEnemy.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/TUnk80195B70.h"

TClass *APopperBehaviour::GetClass() const { return &ms_oClass; }
TObject *APopperBehaviour::CreateTObject() { return new APopperBehaviour(); }
TObject *APopperBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APopperBehaviour(); }
void APopperBehaviour::InitialiseClass() {}
void APopperBehaviour::DeinitialiseClass() {}

APopperBehaviour::APopperBehaviour()
{
    m_fUnk120 = -1.0f;
}

APopperBehaviour::~APopperBehaviour() {}

void APopperBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    AEnemyBehaviour::Unk7F1B7740(a_iUnk, a_pUnk);
}

void APopperBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == 0) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;
    AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
    if (pEnemy->Unk7F0C0840() == 1)
        return;

    Unk7F1B8028();
    TINT iSchedule = 1;
    TUINT32 uiFlags = m_oFlags20.m_Values[0];
    TBOOL bFlag = TTRUE;
    if (!(uiFlags & 1))
        bFlag = TFALSE;
    if (bFlag) {
        TVector4 vTarget;
        Unk7F1B7F84(&vTarget);
        TVector4 vDir;
        TVector4 vForwardNorm;
        TVector4 vDiff;
        vDiff.x = vTarget.x - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.x;
        vDiff.y = vTarget.y - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.y;
        vDiff.z = vTarget.z - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.z;
        vDiff.w = vTarget.w;
        TFLOAT fDistSq = vDiff.x * vDiff.x + vDiff.z * vDiff.z;
        vDir = vDiff;
        vDir.NormaliseXZ();
        TVector4 vForward = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
        vForwardNorm = vForward;
        vForwardNorm.NormaliseXZ();
        if (!(vForwardNorm.GetAngleBetweenVector(vDir) <= 0.785f)) {
            iSchedule = 0x6C;
        } else {
            TUnk80195B70 *pTable = TUnk80195B70::ms_pSingleton;
            if (m_fUnk120 >= 0.0f ||
                fDistSq < pTable->m_pUnk4->m_fUnk8 * pTable->m_pUnk4->m_fUnk8) {
                if (fDistSq >= pTable->m_pUnk4->m_fUnk4 * pTable->m_pUnk4->m_fUnk4) {
                    iSchedule = 0xD;
                } else if (!(fDistSq < pTable->m_pUnk4->m_fUnk8 * pTable->m_pUnk4->m_fUnk8)) {
                    iSchedule = 0x6D;
                } else if (!(m_fUnk120 < 0.0f)) {
                    if (ARandom::GetSingleton()->m_oRandom.GetInt(3) <= 1)
                        iSchedule = 1;
                    else
                        iSchedule = 0x6D;
                } else {
                    iSchedule = 0x6E;
                    m_fUnk120 = pTable->m_pUnk0->m_fUnk4;
                }
            } else {
                iSchedule = 0x6E;
                m_fUnk120 = pTable->m_pUnk0->m_fUnk24;
            }
        }
    }
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<APopperSchedule>()->Unk7F1C1548(iSchedule);
}

void APopperBehaviour::Unk9(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk120 <= 0.0f))
        m_fUnk120 -= a_fDeltaTime;
    AEnemyBehaviour::Unk9(a_fDeltaTime);
}

TBOOL APopperBehaviour::Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1A:
        *a_pf1 = 0.25f;
        *a_pf2 = 2.0f;
        return TTRUE;
    default:
        return TFALSE;
    }
}

TFLOAT APopperBehaviour::UnkStripped() { return -1.0f; }

TClass APopperBehaviour::ms_oClass("APopperBehaviour", &AEnemyBehaviour::ms_oClass,
                                   APopperBehaviour::CreateTObject, APopperBehaviour::CreateTObjectInPlace,
                                   APopperBehaviour::InitialiseClass, APopperBehaviour::DeinitialiseClass,
                                   0x10000, sizeof(APopperBehaviour), 16);

// Inline: emitted after the static initialiser.
inline TFLOAT APopperBehaviour::Unk7F1B9C14()
{
    return TUnk80195B70::ms_pSingleton->m_pUnk4->m_fUnk0;
}
