// Unit 0x7F11BE1C-0x7F11C6BC (was game/Unk7F11BE1C.cpp): ACalamitousTurret
// (include/game/ACalamitousTurret.h).

#include <new>
#include "game/ACalamitousTurret.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TPString8.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196C68;
extern TPString8 lbl_80196D78;

TDEFINE_CLASS(ACalamitousTurret, ANTWorldEntityAnimated, 0x10000, 16);

ACalamitousTurret::ACalamitousTurret()
    : ANTWorldEntityAnimated()
{
    m_fUnk158 = 0.0f;
}

ACalamitousTurret::ACalamitousTurret(const TPString8 &a_rName)
    : ANTWorldEntityAnimated(a_rName)
{
    m_iUnk15C = 0;
    m_fUnk158 = 0.0f;
    Unk7F11C214();
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->Unk7F05D0AC();
}

ACalamitousTurret::~ACalamitousTurret()
{
    if (m_pUnk20) {
        if (m_pUnk20->m_pList)
            m_pUnk20->m_pList->Unk7F067DFC(3);
    }
    if (m_pUnk20)
        delete m_pUnk20;
}

void ACalamitousTurret::Unk7F11C0A0()
{
    if (m_iUnk15C == 0) {
        m_pAnimD0->PlayAnimation(lbl_80196C68);
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->m_vUnk50 = TVector4(1.0f, -1.0f, -1.0f, 1.0f);
        }
        m_fUnk158 = 0.2f;
    }
}

void ACalamitousTurret::Unk7F11C1CC()
{
    if (m_iUnk15C == 0) {
        m_pAnimD0->PlayAnimation(lbl_80196D78);
        m_iUnk15C = 1;
    }
}

void ACalamitousTurret::Unk7F11C214()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pSet = oSet.Get();
    }

    m_pUnk150 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 0;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_pUnk150->Unk7F02322C(&lbl_80196C68, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pUnk150);

    TUnk7F022F6C *pSecond = new TUnk7F022F6C(&lbl_80197624);
    oVec.m_iUnk10 = 1;
    m_pUnk154 = pSecond;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        pSecond->Unk7F02322C(&lbl_80196D78, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(pSecond);
}

void ACalamitousTurret::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk158 <= 0.0f)) {
        m_fUnk158 -= a_fDeltaTime;
        if (!(m_fUnk158 >= 0.0f)) {
            m_fUnk158 = 0.0f;
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->m_vUnk50 = TVector4::VEC_ZERO;
        }
    }
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
}
