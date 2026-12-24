// Unit 0x7F089CDC-0x7F08A78C: the marker object of a player component
// (include/game/AShrinkMarker.h).

#include <new>
// The original's .rodata is "bad_alloc", the error string, "" and
// TTextureFactory.h's two HAL names (as in game/ATargetMarker.cpp).
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"
#include "game/AShrinkMarker.h"
#include "game/AModelInstance.h"
#include "game/TModelSceneObjectView.h"
#include "game/AModelManager.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ANTWorldEntity.h"
#include "game/ACollisionObject.h"
#include "toshi/TMath.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ACamera.h"

// The "prop_shrink" model name (the static at 0x80126D40).
static TPString8Static s_strPropShrink = "prop_shrink";

AShrinkMarker::AShrinkMarker()
    : ATargetMarker(1)
{
    m_fUnk3C = 0.0f;
    m_fUnk40 = 0.0f;
    m_fUnk44 = 0.0f;
    m_fUnk48 = 0.0f;
    m_iUnk4C = 0;
    CreateModels();
}

AShrinkMarker::~AShrinkMarker()
{
    if (m_pUnk30)
        AModelManager::ms_pSingleton->DestroyInstance(m_pUnk30);
    if (m_pUnk34)
        AModelManager::ms_pSingleton->DestroyInstance(m_pUnk34);
    if (m_pUnk38)
        AModelManager::ms_pSingleton->DestroyInstance(m_pUnk38);
}

void AShrinkMarker::CreateModels()
{
    m_pUnk30 = AModelManager::ms_pSingleton->CreateInstance(*s_strPropShrink.m_oString);
    m_pUnk30->SetBlendModeAlpha();
    m_pUnk30->m_iFlags |= 0x10;
    m_pUnk30->m_vUnk50 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
    m_pUnk34 = AModelManager::ms_pSingleton->CreateInstance(*s_strPropShrink.m_oString);
    m_pUnk34->SetBlendModeAlpha();
    m_pUnk34->m_iFlags |= 0x10;
    m_pUnk34->m_vUnk50 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
    m_pUnk38 = AModelManager::ms_pSingleton->CreateInstance(*s_strPropShrink.m_oString);
    m_pUnk38->SetBlendModeAlpha();
    m_pUnk38->m_iFlags |= 0x10;
    m_pUnk38->m_vUnk50 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
}

void AShrinkMarker::Reset()
{
    SetUnk18(0);
    m_iUnk4C = 0;
    ATargetMarker::Reset();
}

void AShrinkMarker::Update(TFLOAT a_fDeltaTime)
{
    m_fUnk48 += a_fDeltaTime;
    if (m_fUnk48 > 1.33f)
        m_fUnk48 -= 1.33f;

    if (m_fUnk48 < 0.5f)
        m_fUnk3C = 1.0f - (m_fUnk48 + m_fUnk48);
    else if (m_fUnk48 > 1.16f)
        m_fUnk3C = (m_fUnk48 - 1.16f) * 6.0f;
    else
        m_fUnk3C = 0.0f;

    if (m_fUnk48 < 0.33f)
        m_fUnk40 = m_fUnk48 * 3.0f;
    else if (m_fUnk48 < 0.83f)
        m_fUnk40 = 1.0f - ((m_fUnk48 - 0.33f) + (m_fUnk48 - 0.33f));
    else
        m_fUnk40 = 0.0f;

    if (m_fUnk48 < 0.66f)
        m_fUnk44 = m_fUnk48 * 1.5f;
    else if (m_fUnk48 < 1.16f)
        m_fUnk44 = 1.0f - ((m_fUnk48 - 0.66f) + (m_fUnk48 - 0.66f));
    else
        m_fUnk44 = 0.0f;

    TMath::Clip(m_fUnk3C, 0.0f, 1.0f);
    TMath::Clip(m_fUnk40, 0.0f, 1.0f);
    TMath::Clip(m_fUnk44, 0.0f, 1.0f);
}

// The sweep of a ray against the world (ACollisionObject::CollideSweptSphere), as game/ACollisionManager2.cpp
// declares it.
TBOOL CollideSweptSphere(ACollisionObject *a_pObject, const TVector4 &a_rStart, TFLOAT a_fRadius, void *a_pUnk,
                  TFLOAT *a_pfDistance, void *a_pUnk2, TFLOAT a_fExtra, void *a_pUnk3,
                  void *a_pFilter, TINT a_iType) __asm__("CollideSweptSphere__16ACollisionObjectRC8TVector4T1PfP8TVector4iiiff");

inline void GetRotation(TQuaternion &a_rResult, const TMatrix44 &a_rMatrix)
{
    TMatrix44::MatToQuat(a_rResult, a_rMatrix);
}

void AShrinkMarker::UpdateModel()
{
    TVector2 vScreen;
    TVector4 vPos;

    if (m_iUnk4C == 1) {
        m_pUnk30->SetVisible(1);
        m_pUnk34->SetVisible(1);
        m_pUnk38->SetVisible(1);
        m_iUnk4C = 0;
    }

    TINT iResult = ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(&m_vPos, (TVector4 *)&vScreen, 40.0f, 40.0f, 40.0f, 40.0f);
    if (iResult == 0) {
        vPos = m_vPos;
    } else if (iResult != 9) {
        AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetUnk4();
        TVector4 vCamera = pCamera->GetMatrix().GetTranslation();
        TQuaternion qCamera;
        TVector3 vOrigin;
        TVector3 vDirection;
        GetRotation(qCamera, pCamera->GetMatrix());
        ARenderer::ms_pSingleton->GetScreenRay(&vCamera.AsVector3(), &qCamera, &vScreen, &vOrigin, &vDirection);

        TVector4 vRayStart;
        vRayStart.Set(vOrigin);
        TVector4 vRayDirection;
        vRayDirection.Set(vDirection);

        TFLOAT fDistance = TVector3::Distance(vOrigin, m_vPos.AsVector3());
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_iUnk1C;
        TVector4 vHitInfo;
        TFLOAT fRadius = m_pUnk30->m_pSceneObject->m_pModelRef->GetModel()->m_LODs[0].m_BoundingSphere.m_fRadius;
        TFLOAT fHit = fDistance + pEntity->m_fEntityRadius;
        TFLOAT fUnk;
        if (CollideSweptSphere(pEntity->m_pCollision, vRayStart, fRadius, &vRayDirection, &fHit, &vHitInfo, 0.0f, &fUnk, TNULL, 0x27) == 1) {
            vPos = vRayStart + vRayDirection * fHit;
            vPos.w = 1.0f;
        } else {
            m_iUnk4C = 1;
        }
    } else {
        m_iUnk4C = 1;
    }

    if (m_iUnk4C == 1) {
        m_pUnk30->SetVisible(0);
        m_pUnk34->SetVisible(0);
        m_pUnk38->SetVisible(0);
    } else {
        TFLOAT fScale = GetDistanceScale();
        m_pUnk30->SetPosition(vPos);
        m_pUnk30->SetUnk20(TVector4(fScale, fScale, fScale, 1.0f));
        m_pUnk30->SetOpacity(m_fUnk10 * m_fUnk3C);
        m_pUnk30->UpdateBillboard();

        TFLOAT fScale34 = fScale * 0.8f;
        m_pUnk34->SetUnk20(TVector4(fScale34, fScale34, fScale34, 1.0f));
        m_pUnk34->SetPosition(vPos + TVector4(0.0f, 0.076f, 0.0f, 1.0f));
        m_pUnk34->SetOpacity(m_fUnk10 * m_fUnk40);
        m_pUnk34->UpdateBillboard();

        TFLOAT fScale38 = fScale * 0.6f;
        m_pUnk38->SetUnk20(TVector4(fScale38, fScale38, fScale38, 1.0f));
        m_pUnk38->SetPosition(vPos + TVector4(0.0f, 0.152f, 0.0f, 1.0f));
        m_pUnk38->SetOpacity(m_fUnk10 * m_fUnk44);
        m_pUnk38->UpdateBillboard();
    }
}

void AShrinkMarker::SetUnk18(TINT a_iUnk)
{
    m_pUnk30->SetVisible(a_iUnk);
    m_pUnk34->SetVisible(a_iUnk);
    m_pUnk38->SetVisible(a_iUnk);
    m_iUnk18 = a_iUnk;
}

// The original's .rodata has a -1.0f after the functions' constants that no
// function here uses: a function the linker removed left it behind.
static TSTRIPPED TFLOAT Unk7F089CDC_StrippedConstant() { return -1.0f; }
