// Unit 0x7F13C34C-0x7F13CC30 (was game/APropWaterCrater.cpp): APropWaterCrater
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
#include "game/AEntityParams.h"
#include "game/AStaticMeshManager.h"
#include "game/ANTEntityManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern TPString8 g_strHarvesterCraterBubbles __asm__("g_strHarvesterCraterBubbles");
extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

TDEFINE_CLASS(APropWaterCrater, AWorldPropStatic, 0x10000, 16);

APropWaterCrater::APropWaterCrater()
    : m_pWater(TNULL), m_fWaterOffset(0.0f), m_iNozzleBone(-1), m_pEffect(TNULL)
{
}

APropWaterCrater::~APropWaterCrater()
{
    if (m_pEffect != TNULL) {
        m_pEffect->Kill();
        m_pEffect = TNULL;
    }
}

void APropWaterCrater::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pWater != TNULL)
        m_pWater->Tick(a_fDeltaTime);

    AWorldPropStatic::Tick(a_fDeltaTime);

    if ((m_ucEntityBits & 0x10) && IsVisible() != 0 && m_iNozzleBone > 0) {
        if (m_pEffect == TNULL) {
            TMatrix44 oMatrix;
            m_oStaticMesh.m_pModelInstance->GetBoneMatrix(m_iNozzleBone, oMatrix);
            m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                g_strHarvesterCraterBubbles, oMatrix.GetTranslation(), TVector4::VEC_NEGY, 1);
        }
    } else if (m_pEffect != TNULL) {
        m_pEffect->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void APropWaterCrater::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    TPString8 oWaterName(TNULL);
    a_pProperties->GetValue(oWaterName, "WaterName");
    TPString8 oWaterModel(TNULL);
    a_pProperties->GetValue(oWaterModel, "WaterModel");
    TPString8 oWaterLevel(TNULL);
    a_pProperties->GetValue(oWaterLevel, "WaterLevel");
    TFLOAT fWaterDepth;
    TINT iInfiniteWater;
    TFLOAT fWaterScaleX;
    TFLOAT fWaterScaleY;
    a_pProperties->GetValue(fWaterDepth, "WaterDepth");
    a_pProperties->GetFlag(iInfiniteWater, "InfiniteWater");
    a_pProperties->GetValue(fWaterScaleX, "WaterScaleX");
    a_pProperties->GetValue(fWaterScaleY, "WaterScaleY");
    a_pProperties->GetValue(m_fWaterOffset, "WaterOffset");

    m_pCollision->m_iFlags = 0;
}

void APropWaterCrater::Create(const TVector4 &a_rUnk1, const TVector4 &a_rColour,
                                   const TCHAR *a_szCreator, const TVector4 &a_rUnk2,
                                   const TCHAR *a_szWaterProp, TINT a_iUnk6, TINT a_iUnk7,
                                   TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3)
{
    m_fWaterOffset = 0.15f;
    m_pWater = (APropWater *)ANTEntityManager::ms_pSingleton->CreateEntity(&APropWater::ms_oClass);

    m_pWater->Create(TVector4(a_rUnk1), TVector4(a_rUnk2), a_szWaterProp, a_iUnk6, a_fUnk1, a_iUnk7, a_fUnk2, a_fUnk3);

    TString8 strCreator((T2Allocator *)TNULL);
    strCreator = a_szCreator;
    SetHalfSize(a_rColour);
    UpdateRadius();

    AStaticMeshManager *pManager = AStaticMeshManager::ms_pSingleton;
    {
        TString8 strWaterProp(strCreator.m_pBuffer);
        pManager->RegisterMesh(&strWaterProp, &m_oStaticMesh);
    }

    SetVisible(1);

    ACollisionModelSet *pSet = m_oStaticMesh.GetModel()->m_pModel->m_pCollision;
    if (pSet) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Create(pSet, (AModelInstanceView *)m_oStaticMesh.GetModel()->m_pSceneObject);
        m_pCollision->m_pList = pList;
    } else {
        m_pCollision->m_vHalfSize = a_rColour;
    }
    m_pCollision->m_iFlags = g_uiCharacterCollisionFlags;

    m_iNozzleBone = m_oStaticMesh.m_pModelInstance->GetBone(TString8("ch_nozzle"));
}

void APropWaterCrater::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 oResult = a_rcPosition + TVector4::VEC_NEGY * m_fWaterOffset;
    m_pWater->SetPosition(oResult);
    AWorldPropStatic::SetPosition(a_rcPosition);
}

void APropWaterCrater::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TMatrix44 oMatrix = m_pWater->GetTransform();
    oMatrix.LookAtDirection(TVector4::VEC_NEGX, TVector4::VEC_NEGY);
    m_pWater->SetMatrix(oMatrix);
    AWorldPropStatic::SetMatrix(a_rcTransform);
}

void APropWaterCrater::SetVisible(TINT a_iUnk)
{
    m_pWater->SetVisible(a_iUnk);
    AWorldPropStatic::SetVisible(a_iUnk);
}

// A stand-in for a function the original linker removed: the -1.0f just
// before the vtables in this unit's .rodata is its constant.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
