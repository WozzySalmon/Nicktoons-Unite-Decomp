// Unit 0x7F157BDC-0x7F1582C8 (was game/APropSwitchQuarterBackSmash.cpp):
// APropSwitchQuarterBackSmash (include/game/APropSwitchQuarterBackSmash.h).

#include <new>
// The original's .rodata has this header's "[ERROR]" message before
// "wallslam", as in game/APropSwitchSlam.cpp.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AJimmy.h"
#include "game/AEnemy.h"
#include "game/APropSwitchQuarterBackSmash.h"

extern TPString8 g_strHit;
extern T2GlobalAllocator g_oGlobalAllocator;
extern TINT g_strSwitch;

TDEFINE_CLASS(APropSwitchQuarterBackSmash, APropSwitch, 0x10000, 16);

APropSwitchQuarterBackSmash::APropSwitchQuarterBackSmash()
    : APropSwitch(TPString8::Create(TStringPools::GetTPString8Pool(), "wallslam")),
      m_pSmashAnimation(TNULL),
      m_iFired(0)
{
}

APropSwitchQuarterBackSmash::~APropSwitchQuarterBackSmash()
{
    if (m_pAnimatable && m_pSmashAnimation) {
        {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pSmashAnimation);
        }
        if (m_pSmashAnimation)
            delete m_pSmashAnimation;
    }
}

void APropSwitchQuarterBackSmash::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TBOOL bSkip = 1;
    if (g_strSwitch == *(TINT *)a_pUnk3)
        bSkip = 0;
    if (bSkip == 0 && (IsEnemyLaunched(a_rObject) == 1 || IsJimmySmashing(a_rObject) == 1) && m_iFired == 0) {
        m_iFired = 1;
        if (m_pSmashAnimation)
            m_pAnimatable->PlayAnimation(g_strHit);
        APropSwitch::HandleMessage(&a_rObject, 0x71, TNULL);
    }
}

void APropSwitchQuarterBackSmash::PostCreate()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pSmashAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    if (m_pSmashAnimation->Create(&g_strHit, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec) == 1) {
        pSet->AddAnimation(m_pSmashAnimation);
    } else {
        if (m_pSmashAnimation)
            delete m_pSmashAnimation;
        m_pSmashAnimation = TNULL;
    }
    ANTWorldEntityAnimated::PostCreate();
}

TBOOL APropSwitchQuarterBackSmash::IsJimmySmashing(TObject &a_rObject)
{
    TClass *pClass = &AJimmy::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass) == 1) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        if (rEntity.GetState() == 0x87 || rEntity.GetState() == 0x88)
            return 1;
    }
    return 0;
}

TBOOL APropSwitchQuarterBackSmash::IsEnemyLaunched(TObject &a_rObject)
{
    TClass *pClass = &AEnemy::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass) == 1) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        if (rEntity.GetState() == 0xC)
            return 1;
    }
    return 0;
}
