// Unit 0x7F16B3A8-0x7F16BF6C (was game/APropShrinkable.cpp): APropShrinkable
// (include/game/APropShrinkable.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's inline
// SetName strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "game/APropShrinkable.h"
#include "game/AEntityParams.h"
#include "game/AStaticMeshManager.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/ASoundManager.h"
#include "game/ACollisionManager2.h"

TDEFINE_CLASS(APropShrinkable, AWorldPropStatic, 0x10000, 16);

APropShrinkable::APropShrinkable()
    : m_oPropMesh(&m_qRotation, &m_vTranslation)
{
    m_vFullHalfSize = TVector4::VEC_ZERO;
    m_iShrinkState = 0;
    m_fShrinkTimeLeft = 0.0f;
    m_fShrinkTime = 20.0f;
    TVector4 *pScale = &m_vShrinkScale;
    pScale->x = 0.5f;
    pScale->y = 0.5f;
    pScale->z = 0.5f;
    pScale->w = 1.0f;
    m_iShrinkForever = 0;
    m_fShrinkAnimationTime = 0.0f;
    m_pFilter = new ACollisionObject(this, -1);
    m_pFullSizeCollision = m_pCollision;
}

APropShrinkable::~APropShrinkable()
{
    m_pCollision = m_pFullSizeCollision;

    if (m_oPropMesh.HasModelInstance())
        AStaticMeshManager::ms_pSingleton->RemoveMesh(&m_oPropMesh);

    if (m_pFilter->m_pList != TNULL)
        m_pFilter->m_pList->Destruct(3);

    delete m_pFilter;
}

void APropShrinkable::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);

    TPString8 strModel;
    a_pProperties->GetValue(strModel, "ShrukenModel");
    AStaticMeshManager *pManager = AStaticMeshManager::ms_pSingleton;
    {
        TString8 strName(strModel.GetString8().m_pBuffer);
        pManager->RegisterMesh(&strName, &m_oPropMesh);
    }

    m_oPropMesh.m_iVisible = 0;
    ACollisionModelSet *pSet = m_oPropMesh.GetModel()->m_pModel->m_pCollision;
    ACollisionModelInstance *pList = new ACollisionModelInstance();
    pList->Create(pSet, m_oPropMesh.GetModel()->m_pSceneObject);
    m_pFilter->m_pList = pList;

    a_pProperties->GetValue(m_fShrinkTime, "ShrinkTime");

    TFLOAT fScale;
    if (a_pProperties->GetFloat(fScale, "ShrinkScale") == TTRUE && fScale > 0.0f) {
        m_vShrinkScale.z = fScale * 0.01f;
        m_vShrinkScale.y = fScale * 0.01f;
        m_vShrinkScale.x = fScale * 0.01f;
    } else {
        a_pProperties->GetFloat(m_vShrinkScale.x, "ShrinkScaleX");
        a_pProperties->GetFloat(m_vShrinkScale.y, "ShrinkScaleY");
        a_pProperties->GetFloat(m_vShrinkScale.z, "ShrinkScaleZ");
        m_vShrinkScale.x *= 0.01f;
        m_vShrinkScale.y *= 0.01f;
        m_vShrinkScale.z *= 0.01f;
    }
    if (m_fShrinkTime == 0.0f)
        m_iShrinkForever = 1;
}

void APropShrinkable::SetHalfSize(const TVector4 &a_rcColour)
{
    AWorldPropStatic::SetHalfSize(a_rcColour);
    m_vFullHalfSize = a_rcColour;
}

void APropShrinkable::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_iShrinkState) {
    case 1:
        if (m_fShrinkAnimationTime < 1.0f) {
            m_fShrinkAnimationTime += a_fDeltaTime;
            TFLOAT fTime = m_fShrinkAnimationTime;
            TFLOAT fScale = TMath::Min(fTime, 1.0f);
            TVector4 vPos = ms_vUnk - (ms_vUnk - m_vShrinkScale) * fScale;
            m_oStaticMesh.m_vScale = vPos;
            AWorldPropStatic::SetHalfSize(m_vFullHalfSize * vPos);
        } else {
            m_iShrinkState = 3;
            m_oPropMesh.m_iVisible = 1;
            m_oStaticMesh.m_iVisible = 0;
            m_fShrinkAnimationTime = 0.0f;
        }
        break;
    case 2:
        if (2.0f * m_fShrinkAnimationTime < 1.0f) {
            m_fShrinkAnimationTime += a_fDeltaTime;
            TFLOAT fTime = 2.0f * m_fShrinkAnimationTime;
            TFLOAT fScale = TMath::Min(fTime, 1.0f);
            m_oStaticMesh.m_vScale = m_vShrinkScale + (ms_vUnk - m_vShrinkScale) * fScale;
        } else {
            m_iShrinkState = 0;
        }
        // fall through
    case 3:
        if (m_iShrinkForever == 0) {
            m_fShrinkTimeLeft -= a_fDeltaTime;
            if (m_fShrinkTimeLeft <= 0.0f) {
                if (HasRoomToGrow() != 0) {
                    m_iShrinkState = 2;
                    m_pCollision = m_pFullSizeCollision;
                    m_oPropMesh.m_iVisible = 0;
                    m_oStaticMesh.m_iVisible = 1;
                    AWorldPropStatic::SetHalfSize(m_vFullHalfSize);
                    ASoundManager::ms_pSingleton->PlayCue3D(0x49, m_vTranslation.AsVector3(), -1.0f);
                } else {
                    m_fShrinkTimeLeft = 0.5f;
                }
            }
        }
        break;
    }
    AWorldPropStatic::Tick(a_fDeltaTime);
}

void APropShrinkable::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    switch (a_iMessage) {
    case 4:
    case 5:
        if (m_iShrinkState == 0) {
            ACollisionObject *pFilter = m_pFilter;
            m_fShrinkTimeLeft = m_fShrinkTime;
            m_iShrinkState = 1;
            m_pCollision = pFilter;
            ASoundManager::ms_pSingleton->PlayCue3D(0x48, m_vTranslation.AsVector3(), -1.0f);
            m_fShrinkAnimationTime = 0.0f;
        }
        break;
    }
}

void APropShrinkable::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropStatic::SetMatrix(a_rcTransform);
    m_pFilter->m_vCentre = m_vTranslation;
}

void APropShrinkable::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::SetPosition(a_rcPosition);
    m_pFilter->m_vCentre = m_vTranslation;
}

TBOOL APropShrinkable::HasRoomToGrow()
{
    TVector4 vStart = m_vTranslation;
    vStart.y -= m_vFullHalfSize.y;
    return ACollisionManager2::ms_pSingleton->CollideAABB(vStart, &m_vFullHalfSize, m_pCollision, TNULL, 2, 1, 0x27) == 0;
}

TVector4 APropShrinkable::ms_vUnk(1.0f, 1.0f, 1.0f, 1.0f);

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropShrinkable_StrippedMinusOne() { return -1.0f; }
