// Unit 0x7F1240DC-0x7F124A04 (will be game/APropBall.cpp): APropBall
// (include/game/APropBall.h), a pickupable ball.

#include <new>
// The original has TRenderName.h's message after its "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropBall.h"
#include "game/ANTCharEntity.h"
#include "game/AMotorComponent.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObjectView.h"
#include "game/AAnimatableObject.h"
#include "game/AModelManager.h"

extern TPString8 g_strBubbleBomb __asm__("g_strBubbleBomb");
extern AAnimatableObjectManagerView *g_pAnimatableObjectManager __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");
extern TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TDEFINE_CLASS(APropBall, APropPickupable, 0x10000, 16);

APropBall::APropBall()
    : APropPickupable(1.0f, 0, 1, 0.65f, 0.05f)
{
    TVector4 v(0.2f, 0.2f, 0.2f, 1.0f);
    SetHalfSize(v);
    CreateModel(g_strBubbleBomb);
    CreateCollision();
}

APropBall::~APropBall()
{
    AAnimatableObjectView *pD0 = (AAnimatableObjectView *)m_pAnimatable;
    if (pD0) {
        g_pAnimatableObjectManager->DestroyObject(pD0);
        m_pAnimatable = TNULL;
    }
    if (m_oRef258) {
        AModelInstance *pModel = m_oRef258.Get();
        m_oRef258 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void APropBall::Tick(TFLOAT a_fDeltaTime)
{
    APropPickupable::Tick(a_fDeltaTime);
}

void APropBall::CreateCollision()
{
    if (!m_pCollision) {
        m_pCollision = new ACollisionObject((ACameraCollisionEdge *)(TObject *)this, g_uiCharacterCollisionFlags);
        TUINT32 iSet = (TUINT32)m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
        if (iSet != 0) {
            ACollisionModelInstance *pList = new ACollisionModelInstance();
            pList->Create((ACollisionModelSet *)iSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
            m_pCollision->m_pList = pList;
        } else {
            m_pCollision->m_vHalfSize = *GetHalfSize();
        }
    }
}

void APropBall::CreateModel(TPString8 &a_rName)
{
    AAnimatableObjectManagerView *pTable = g_pAnimatableObjectManager;
    void *pFound = pTable->FindType(&a_rName);
    if (pFound == TNULL)
        m_pAnimatable = (AAnimatableObject *)pTable->CreateObjectFromModel(a_rName.GetString8().m_pBuffer, m_iUnk254, 0);
    else
        m_pAnimatable = (AAnimatableObject *)pTable->CreateObjectFromType(pFound, m_iUnk254, 0);
    SetAnimatable(m_pAnimatable);
    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
}

void APropBall::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    if (m_pAnimatable)
        m_pAnimatable->SetVisible(a_iUnk);
}

void APropBall::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TClass *pOtherClass = &ANTCharEntity::ms_oClass;
    TClass *pClass = a_rObject.GetClass();
    if (pClass->IsA(pOtherClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        rEntity.m_oComponents.m_pMotor->GetVelocity(m_vPropVelocity);
        m_vPropVelocity.y = -4.0f;
    }
}

void APropBall::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    APropPickupable::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

// Stands in for a function the linker stripped: its -1.0f is the last
// constant before the vtables.
TFLOAT APropBall::UnkStripped() { return -1.0f; }

inline TBOOL APropBall::CanBePickedUpBy(ANTWorldEntity *)
{
    return TFALSE;
}
