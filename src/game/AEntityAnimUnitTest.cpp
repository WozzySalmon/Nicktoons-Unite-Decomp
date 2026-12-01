// Unit 0x7F07496C-0x7F075134 (was game/Unk7F07496C.cpp):
// AEntityAnimUnitTest (include/game/AEntityAnimUnitTest.h).
// Also holds the EntityData.trb loader, the entity's component list helper
// and the player-index predicates that the game's other units call.

#include <new>
// The original has TRenderName's "[ERROR]" string after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "toshi/TPString8Static.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/AAIBehaviour.h"
#include "game/AActorComponent.h"
#include "game/AMotorComponent.h"
#include "game/AEntityAnimUnitTest.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk7F063110.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195998.h"

TTRB *TUnk80195998::ms_pTRB = TNULL;

void Unk7F07496C();
void Unk7F07496C()
{
    TUnk80195998::ms_pTRB = new TTRB;
    if (TUnk80195998::ms_pTRB->Load("data/EntityData.trb", 0) != TTRB::ERROR_OK) {
        if (TUnk80195998::ms_pTRB)
            delete TUnk80195998::ms_pTRB;
        TUnk80195998::ms_pTRB = TNULL;
    } else {
        TUnk8019599C::ms_pSingleton = (TUnk8019599C *)TUnk80195998::ms_pTRB->GetSymbolAddress("Main");
    }
}

void Unk7F0749F4();
void Unk7F0749F4()
{
    if (TUnk80195998::ms_pTRB)
        delete TUnk80195998::ms_pTRB;
    TUnk80195998::ms_pTRB = TNULL;
    TUnk8019599C::ms_pSingleton = TNULL;
}

TBOOL Unk7F074A30(TINT a_iIndex);
TBOOL Unk7F074A30(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0x14: case 0x15: case 0x16: case 0x17:
    case 0x85: case 0x86:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TBOOL Unk7F074A60(TINT a_iIndex);
TBOOL Unk7F074A60(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0: case 1: case 0xF: case 0x10:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TUnk7F074AC0::TUnk7F074AC0()
{
    m_pMotor = TNULL;
    m_pBehaviour = TNULL;
    m_pMoveProbe = TNULL;
    m_pNavigator = TNULL;
    m_pSteer = TNULL;
    m_pUnk14 = TNULL;
}

void TUnk7F074AC0::Unk7F074AB4(TObject *a_pOwner)
{
    // Each slot is filled through a TObject reference (one function serves
    // all six types).
    if (!Unk7F074B94(&AMotorComponent::ms_oClass, a_pOwner, (TObject *&)m_pMotor) &&
        !Unk7F074B94(&AAIBehaviour::ms_oClass, a_pOwner, (TObject *&)m_pBehaviour) &&
        !Unk7F074B94(&AAIMoveProbe::ms_oClass, a_pOwner, (TObject *&)m_pMoveProbe) &&
        !Unk7F074B94(&AAINavigator::ms_oClass, a_pOwner, (TObject *&)m_pNavigator) &&
        !Unk7F074B94(&AAISteer::ms_oClass, a_pOwner, (TObject *&)m_pSteer)) {
        Unk7F074B94(&AActorComponent::ms_oClass, a_pOwner, (TObject *&)m_pUnk14);
    }
}

TBOOL TUnk7F074AC0::Unk7F074B94(const TClass *a_pClass, TObject *a_pOwner, TObject *&a_rpOut)
{
    if (a_pOwner->GetClass()->IsA(a_pClass)) {
        a_rpOut = a_pOwner;
        return TTRUE;
    }
    return TFALSE;
}

TDEFINE_CLASS(AEntityAnimUnitTest, ANTWorldEntity, 0x10000, 16);

TFLOAT AEntityAnimUnitTest::UnkStripped1() { return 0.0f; }

AEntityAnimUnitTest::AEntityAnimUnitTest()
{
    m_fUnk80 = 0.4f;
    TFLOAT fOne = 1.0f;
    TFLOAT fHalf = 0.5f;
    Unk7F082B04(TVector4(fOne, fHalf, fOne, fOne));
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), -1);
    m_pUnk20->m_vUnk20 = TVector4(fOne, fHalf, fOne, fOne);
}

AEntityAnimUnitTest::~AEntityAnimUnitTest()
{
    delete m_pUnk20;
}

void AEntityAnimUnitTest::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TFLOAT fDelta = a_fDeltaTime;
    ANTWorldEntity::Unk7F082B5C(fDelta);

    TVector4 oOut18;
    TINT iOut4C;
    TFLOAT fDistance = fDelta;
    TUnk7F063110Hit *pHit = (TUnk7F063110Hit *)TUnk801958E8::ms_pSingleton->Unk7F063110(
        m_pUnk20->m_vUnk10, m_pUnk20->m_vUnk20, TVector4::VEC_NEGY,
        &fDistance, &oOut18, &iOut4C, m_pUnk20, 0.0f, 0, 0, -0xB1, 0x27);

    if (pHit && pHit->m_iUnk3C == 2) {
        // m_pUnk34 is the entity's TObject part at +0x18. GCC knows the
        // address of a reference is not null, so this adds no null test.
        TObject &rObject = *pHit->m_pUnk34;
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(&rObject);
        TVector4 oHit = pEntity->m_vTranslation;
        oHit.y -= fDelta;
        pEntity->Unk7F084118(oHit);
    }

    TVector4 oVector = m_vTranslation;
    oVector.y -= fDelta;
    if (!(oVector.y >= m_fUnkD0 - 4.0f))
        oVector.y = m_fUnkD0;
    Unk7F084118(oVector);
    TVector4 oResult = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oResult;
}

TVector4 AEntityAnimUnitTest::Unk7F084834(const TVector4 &a_rVec, AMotorComponent *a_pMotor)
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
