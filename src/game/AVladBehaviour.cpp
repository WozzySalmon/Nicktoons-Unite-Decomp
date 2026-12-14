// Unit 0x7F0F16A4-0x7F0F1E5C (was game/Unk7F0F16A4.cpp): AVladBehaviour
// (include/game/AVladBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] ..." string and its ""
// between "bad_alloc" and the slot-14 floats.
#include "toshi/TRenderName.h"
#include "game/AVladBehaviour.h"
#include "game/AGhostGuard.h"
#include "game/ANTWorldEntity.h"
#include "game/AVlad.h"
#include "game/AVladSchedule.h"
#include "game/AEntityHash.h"
#include "game/TUnk7F076068.h"
#include "game/TUnk80195D48.h"

// Written out instead of TDEFINE_CLASS: the original has the initialise
// functions before the constructor and destructor.
TClass *AVladBehaviour::GetClass() const { return &ms_oClass; }
TObject *AVladBehaviour::CreateTObject() { return new AVladBehaviour(); }
TObject *AVladBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AVladBehaviour(); }
void AVladBehaviour::InitialiseClass() {}
void AVladBehaviour::DeinitialiseClass() {}

AVladBehaviour::AVladBehaviour() {}
AVladBehaviour::~AVladBehaviour() {}

void AVladBehaviour::Unk7F1B7760()
{
    if (((AVlad *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk498 == 8) {
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AVladSchedule>()->Unk7F1C1548(1);
        return;
    }
    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == 0
        && ((AVlad *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk498 != 6) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() != 0x83) {
        Unk7F1B8028();
        TINT iSchedule;
        // The original materialises this bit as 0/1 before testing it.
        TBOOL bFlag = 1;
        if ((m_oFlags20.m_Values[0] & 1) == 0)
            bFlag = 0;
        if (bFlag != 0) {
            AVlad *pVlad = (AVlad *)((TUINT8 *)m_pUnk0C - 0x10);
            if (pVlad->m_iUnk414 == 1)
                iSchedule = 0x53;
            else if (pVlad->m_iUnk498 == 2)
                iSchedule = 0x51;
            else if (pVlad->m_iUnk498 == 4)
                iSchedule = 0x52;
            else if (Unk7F0F1A54() <= 3)
                iSchedule = 0x4F;
            else
                iSchedule = 1;
        } else {
            iSchedule = 1;
        }
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AVladSchedule>()->Unk7F1C1548(iSchedule);
    }
}

TINT AVladBehaviour::Unk7F0F1A54()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    TUnk7F076068 oCallback(pOwner);
    TUINT32 uiCount;
    AEntityHash *pSingleton = AEntityHash::ms_pSingleton;
    TVector4 *pPosition = &pOwner->m_vTranslation;
    TFLOAT fRadius = Unk7F1B9C14();
    AEntityHashResult *apFound = pSingleton->Unk7F075B94(pPosition, &uiCount, &oCallback, 0, 0x1F4, 0, fRadius);
    TINT iCount = 0;
    for (TUINT32 i = 0; i < uiCount; ++i) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&AGhostGuard::ms_oClass))
            iCount++;
    }
    return iCount;
}

void AVladBehaviour::Unk7F1B88AC(TObject *, TINT, const TVector4 &)
{
    AVlad *pVlad = (AVlad *)((TUINT8 *)m_pUnk0C - 0x10);
    if (pVlad->m_iUnk180 <= 0) {
        if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() != 0x83) {
            ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AVladSchedule>()->Unk7F1C1548(7);
            ((ANTWorldEntity *)m_pUnk0C)->Unk7F084690();
        }
    } else if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() != 3) {
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AVladSchedule>()->Unk7F1C1548(4);
        TUnk80195D48::ms_pSingleton->Unk7F1D9870(m_pUnk0C);
    }
}

TClass AVladBehaviour::ms_oClass("AVladBehaviour", &AEnemyBehaviour::ms_oClass,
                                 AVladBehaviour::CreateTObject,
                                 AVladBehaviour::CreateTObjectInPlace,
                                 AVladBehaviour::InitialiseClass,
                                 AVladBehaviour::DeinitialiseClass, 0x10000,
                                 sizeof(AVladBehaviour), 16);

// Dead-stripped in the retail binary; only its -1.0f constant survives, after
// the 0.0f and 0.2f of Unk7F1B7760.
TSTRIPPED static TFLOAT AVladBehaviour_StrippedMinusOne() { return -1.0f; }
