// Unit 0x7F074BFC-0x7F075134: AEntityAnimUnitTest
// (include/game/AEntityAnimUnitTest.h). The code before it (the EntityData.trb
// loader, the activity predicates and AEntityComponentList) is three other files, each
// with its own "bad_alloc" in .rodata.

#include <new>
// The original has TSkeleton's "[ERROR]" string right after "bad_alloc".
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/AAIBehaviour.h"
#include "game/AActorComponent.h"
#include "game/AMotorComponent.h"
#include "game/AEntityAnimUnitTest.h"
#include "game/AMotorComponentView.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"

TDEFINE_CLASS(AEntityAnimUnitTest, ANTWorldEntity, 0x10000, 16);

TFLOAT AEntityAnimUnitTest::UnkStripped1() { return 0.0f; }

AEntityAnimUnitTest::AEntityAnimUnitTest()
{
    m_fEntityRadius = 0.4f;
    TFLOAT fOne = 1.0f;
    TFLOAT fHalf = 0.5f;
    SetHalfSize(TVector4(fOne, fHalf, fOne, fOne));
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), -1);
    m_pCollision->m_vHalfSize = TVector4(fOne, fHalf, fOne, fOne);
}

AEntityAnimUnitTest::~AEntityAnimUnitTest()
{
    delete m_pCollision;
}

void AEntityAnimUnitTest::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fDelta = a_fDeltaTime;
    ANTWorldEntity::Tick(fDelta);

    TVector4 oOut18;
    TINT iOut4C;
    TFLOAT fDistance = fDelta;
    ACollisionObject *pHit = (ACollisionObject *)ACollisionManager2::ms_pSingleton->CollideSweptAABB(
        m_pCollision->m_vCentre, m_pCollision->m_vHalfSize, TVector4::VEC_NEGY,
        &fDistance, &oOut18, 0.0f, &iOut4C, m_pCollision, 0, 0, -0xB1, 0x27);

    if (pHit && pHit->m_iOwnerKind == 2) {
        // m_pUnk34 is the entity's TObject part at +0x18. GCC knows the
        // address of a reference is not null, so this adds no null test.
        TObject &rObject = *pHit->m_pOwner;
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(&rObject);
        TVector4 oHit = pEntity->m_vTranslation;
        oHit.y -= fDelta;
        pEntity->SetPosition(oHit);
    }

    TVector4 oVector = GetTranslation();
    oVector.y -= fDelta;
    if (oVector.y < m_fGroundHeight - 4.0f)
        oVector.y = m_fGroundHeight;
    SetPosition(oVector);
    TVector4 oResult = GetCentre();
    m_pCollision->SetCentre(oResult);
}

TVector4 AEntityAnimUnitTest::GetReactionForce(const TVector4 &a_rVec, AMotorComponent *a_pMotor)
{
    TFLOAT fOne = 1.0f;
    TFLOAT fZero = 0.0f;
    return TVector4(fZero, -a_rVec.y - fOne, fZero, fOne);
}

// Stand-in for a removed inline member: the five floats it used are between
// the constants of slot 31 and the class's vtable in the original's .rodata.
void AEntityAnimUnitTest::UnkStripped2() { TVector4(2.0f, 4.0f, -1.0f, 0.0f); }

static TPString8Static s_strSoak1 = "soak_01";
static TPString8Static s_strSoak2 = "soak_02";
static TPString8Static s_strSoak3 = "soak_03";
