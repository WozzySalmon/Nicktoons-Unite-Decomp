// Unit 0x7F13C34C-0x7F13CC30 (was game/Unk7F13C34C.cpp): APropWaterCrater
// (include/game/APropWaterCrater.h).

#include <new>
// Nothing here uses them, but the original's .rodata has TRenderName's
// message and TTextureFactory's two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/APropWaterCrater.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195870.h"
#include "game/ANTEntityManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern TPString8 lbl_8019707C __asm__("lbl_8019707C");
extern const TINT lbl_80197CFC __asm__("lbl_80197CFC");

TDEFINE_CLASS(APropWaterCrater, AWorldPropStatic, 0x10000, 16);

APropWaterCrater::APropWaterCrater()
    : m_pUnk110(TNULL), m_fUnk114(0.0f), m_iUnk118(-1), m_pEffect(TNULL)
{
}

APropWaterCrater::~APropWaterCrater()
{
    if (m_pEffect != TNULL) {
        m_pEffect->Unk7F22CF78();
        m_pEffect = TNULL;
    }
}

void APropWaterCrater::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_pUnk110 != TNULL)
        m_pUnk110->Unk7F082B5C(a_fDeltaTime);

    AWorldPropStatic::Unk7F082B5C(a_fDeltaTime);

    if ((m_ucUnkB8 & 0x10) && Unk7F084614() != 0 && m_iUnk118 > 0) {
        if (m_pEffect == TNULL) {
            TMatrix44 oMatrix;
            m_oUnkD0.m_pUnk2C->Unk7F05C25C(m_iUnk118, oMatrix);
            m_pEffect = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_8019707C, oMatrix.GetTranslation(), TVector4::VEC_NEGY, 1);
        }
    } else if (m_pEffect != TNULL) {
        m_pEffect->Unk7F22CF48(0, 1);
        m_pEffect = TNULL;
    }
}

void APropWaterCrater::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropStatic::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);

    TPString8 oWaterName;
    a_pProperties->Unk7F06A0D4(oWaterName, "WaterName");
    TPString8 oWaterModel;
    a_pProperties->Unk7F06A0D4(oWaterModel, "WaterModel");
    TPString8 oWaterLevel;
    a_pProperties->Unk7F06A0D4(oWaterLevel, "WaterLevel");
    TFLOAT fWaterDepth;
    TINT iInfiniteWater;
    TFLOAT fWaterScaleX;
    TFLOAT fWaterScaleY;
    a_pProperties->Unk7F069E78(fWaterDepth, "WaterDepth");
    a_pProperties->Unk7F069E98(iInfiniteWater, "InfiniteWater");
    a_pProperties->Unk7F069E78(fWaterScaleX, "WaterScaleX");
    a_pProperties->Unk7F069E78(fWaterScaleY, "WaterScaleY");
    a_pProperties->Unk7F069E78(m_fUnk114, "WaterOffset");

    // DUMMYLOCAL: the original stores this zero with a fresh li r0 rather
    // than the r31 zero of the string constructors, so CSE's path ended
    // between the third string and this store. A dead read of one of the
    // strings here (`const TCHAR *szName = oWaterName.GetString();`, or
    // `oWaterLevel.GetString();`) does that and the function is VERIFIED:
    // GetString8's test ends the path and the dead value is deleted later.
    // Not written (no unused locals or statements).
    m_pUnk20->m_iUnk38 = 0;
}

void APropWaterCrater::Unk7F13C748(const TVector4 &a_rUnk1, const TVector4 &a_rColour,
                                   const TCHAR *a_szCreator, const TVector4 &a_rUnk2,
                                   const TCHAR *a_szWaterProp, TINT a_iUnk6, TINT a_iUnk7,
                                   TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3)
{
    m_fUnk114 = 0.15f;
    m_pUnk110 = (APropWater *)ANTEntityManager::ms_pSingleton->Unk7F080774(&APropWater::ms_oClass);

    m_pUnk110->Unk7F13B418(TVector4(a_rUnk1), TVector4(a_rUnk2), a_szWaterProp, a_iUnk6, a_fUnk1, a_iUnk7, a_fUnk2, a_fUnk3);

    TString8 strCreator((T2Allocator *)TNULL);
    strCreator = a_szCreator;
    Unk7F082B04(a_rColour);
    Unk7F0827A0();

    TUnk80195870 *pManager = TUnk80195870::ms_pSingleton;
    {
        TString8 strWaterProp(strCreator.m_pBuffer);
        pManager->Unk7F059F60(&strWaterProp, &m_oUnkD0);
    }

    Unk7F08461C(1);

    TUnk7F067434 *pSet = m_oUnkD0.GetModel()->m_pUnk18->m_pCollision;
    if (pSet) {
        TUnk7F067DE0 *pList = new TUnk7F067DE0();
        pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_oUnkD0.GetModel()->m_pUnk04);
        m_pUnk20->m_pList = pList;
    } else {
        m_pUnk20->m_vUnk20 = a_rColour;
    }
    m_pUnk20->m_iUnk38 = lbl_80197CFC;

    m_iUnk118 = m_oUnkD0.m_pUnk2C->Unk7F05C1C0(TString8("ch_nozzle"));
}

void APropWaterCrater::Unk7F084118(const TVector4 &a_rcPosition)
{
    TVector4 oResult = a_rcPosition + TVector4::VEC_NEGY * m_fUnk114;
    m_pUnk110->Unk7F084118(oResult);
    AWorldPropStatic::Unk7F084118(a_rcPosition);
}

void APropWaterCrater::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TMatrix44 oMatrix = m_pUnk110->Unk7F083F24();
    oMatrix.Unk7F2933F8(TVector4::VEC_NEGX, TVector4::VEC_NEGY);
    m_pUnk110->Unk7F083FF4(oMatrix);
    AWorldPropStatic::Unk7F083FF4(a_rcTransform);
}

void APropWaterCrater::Unk7F08461C(TINT a_iUnk)
{
    m_pUnk110->Unk7F08461C(a_iUnk);
    AWorldPropStatic::Unk7F08461C(a_iUnk);
}

// A stand-in for a function the original linker removed: the -1.0f just
// before the vtables in this unit's .rodata is its constant.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
