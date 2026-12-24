// Unit 0x7F16B3A8-0x7F16BF6C (was game/Unk7F16B3A8.cpp): APropShrinkable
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
    : m_oUnk110(&m_qRotation, &m_vTranslation)
{
    m_vUnk150 = TVector4::VEC_ZERO;
    m_iUnk160 = 0;
    m_fUnk164 = 0.0f;
    m_fUnk168 = 20.0f;
    TVector4 *pScale = &m_vUnk170;
    pScale->x = 0.5f;
    pScale->y = 0.5f;
    pScale->z = 0.5f;
    pScale->w = 1.0f;
    m_iUnk180 = 0;
    m_fUnk184 = 0.0f;
    m_pFilter = new ACollisionObject(this, -1);
    m_pUnk144 = m_pCollision;
}

APropShrinkable::~APropShrinkable()
{
    m_pCollision = m_pUnk144;

    if (m_oUnk110.Unk2C())
        AStaticMeshManager::ms_pSingleton->RemoveMesh(&m_oUnk110);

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
        pManager->RegisterMesh(&strName, &m_oUnk110);
    }

    m_oUnk110.m_iUnk20 = 0;
    ACollisionModelSet *pSet = m_oUnk110.GetModel()->m_pModel->m_pCollision;
    ACollisionModelInstance *pList = new ACollisionModelInstance();
    pList->Create(pSet, (AModelInstanceView *)m_oUnk110.GetModel()->m_pSceneObject);
    m_pFilter->m_pList = pList;

    a_pProperties->GetValue(m_fUnk168, "ShrinkTime");

    TFLOAT fScale;
    if (a_pProperties->GetFloat(fScale, "ShrinkScale") == TTRUE && fScale > 0.0f) {
        m_vUnk170.z = fScale * 0.01f;
        m_vUnk170.y = fScale * 0.01f;
        m_vUnk170.x = fScale * 0.01f;
    } else {
        a_pProperties->GetFloat(m_vUnk170.x, "ShrinkScaleX");
        a_pProperties->GetFloat(m_vUnk170.y, "ShrinkScaleY");
        a_pProperties->GetFloat(m_vUnk170.z, "ShrinkScaleZ");
        m_vUnk170.x *= 0.01f;
        m_vUnk170.y *= 0.01f;
        m_vUnk170.z *= 0.01f;
    }
    if (m_fUnk168 == 0.0f)
        m_iUnk180 = 1;
}

void APropShrinkable::SetHalfSize(const TVector4 &a_rcColour)
{
    AWorldPropStatic::SetHalfSize(a_rcColour);
    m_vUnk150 = a_rcColour;
}

void APropShrinkable::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk160) {
    case 1:
        if (m_fUnk184 < 1.0f) {
            m_fUnk184 += a_fDeltaTime;
            TFLOAT fTime = m_fUnk184;
            TFLOAT fScale = TMath::Min(fTime, 1.0f);
            TVector4 vPos = ms_vUnk - (ms_vUnk - m_vUnk170) * fScale;
            m_oUnkD0.m_vUnk10 = vPos;
            AWorldPropStatic::SetHalfSize(m_vUnk150 * vPos);
        } else {
            m_iUnk160 = 3;
            m_oUnk110.m_iUnk20 = 1;
            m_oUnkD0.m_iUnk20 = 0;
            m_fUnk184 = 0.0f;
        }
        break;
    case 2:
        if (2.0f * m_fUnk184 < 1.0f) {
            m_fUnk184 += a_fDeltaTime;
            TFLOAT fTime = 2.0f * m_fUnk184;
            TFLOAT fScale = TMath::Min(fTime, 1.0f);
            m_oUnkD0.m_vUnk10 = m_vUnk170 + (ms_vUnk - m_vUnk170) * fScale;
        } else {
            m_iUnk160 = 0;
        }
        // fall through
    case 3:
        if (m_iUnk180 == 0) {
            m_fUnk164 -= a_fDeltaTime;
            if (m_fUnk164 <= 0.0f) {
                if (HasRoomToGrow() != 0) {
                    m_iUnk160 = 2;
                    m_pCollision = m_pUnk144;
                    m_oUnk110.m_iUnk20 = 0;
                    m_oUnkD0.m_iUnk20 = 1;
                    AWorldPropStatic::SetHalfSize(m_vUnk150);
                    ASoundManager::ms_pSingleton->PlayCue3D(0x49, m_vTranslation.AsVector3(), -1.0f);
                } else {
                    m_fUnk164 = 0.5f;
                }
            }
        }
        break;
    }
    AWorldPropStatic::Tick(a_fDeltaTime);
}

void APropShrinkable::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    switch (a_iUnk) {
    case 4:
    case 5:
        if (m_iUnk160 == 0) {
            ACollisionObject *pFilter = m_pFilter;
            m_fUnk164 = m_fUnk168;
            m_iUnk160 = 1;
            m_pCollision = pFilter;
            ASoundManager::ms_pSingleton->PlayCue3D(0x48, m_vTranslation.AsVector3(), -1.0f);
            m_fUnk184 = 0.0f;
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
    vStart.y -= m_vUnk150.y;
    return ACollisionManager2::ms_pSingleton->CollideAABB(vStart, &m_vUnk150, m_pCollision, TNULL, 2, 1, 0x27) == 0;
}

TVector4 APropShrinkable::ms_vUnk(1.0f, 1.0f, 1.0f, 1.0f);

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropShrinkable_StrippedMinusOne() { return -1.0f; }
