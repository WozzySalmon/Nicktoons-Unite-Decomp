// Unit 0x7F18AE9C-0x7F18B300: ATimmyWeapon (include/game/ATimmyWeapon.h)
// and the powerup helpers. The "PowerupData" loader before it is its own
// unit, game/APowerupDataFile.cpp.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/AToshiAnimationInterface.h"

extern T2GlobalAllocator g_oGlobalAllocator;

extern AAnimatableObjectManagerView *s_pUnk __asm__("_t10TSingleton1Z24AAnimatableObjectManager.ms_pSingleton");

TDEFINE_CLASS(ATimmyWeapon, AWeapon, 0x10000, 4);

AAnimatableObject *ATimmyWeapon::CreateModel(TPString8 *a_pString)
{
    AAnimatableObjectManagerView *pUnk = s_pUnk;
    void *pFound = pUnk->FindType(a_pString);
    if (pFound == TNULL) {
        const TCHAR *szName = a_pString->GetString8().m_pBuffer;
        return pUnk->CreateObjectFromModel(szName, 0, 0);
    }
    return pUnk->CreateObjectFromType(pFound, 0, 0);
}

void ATimmyWeapon::DestroyModel(void *a_pObj)
{
    if (a_pObj)
        s_pUnk->DestroyObject(a_pObj);
}

void ATimmyWeapon::AddNamedAnimation(AAnimatableObject *a_pData, TPString8 *a_pName, TBOOL a_bFlag)
{
    ANamedAnimationSet *pSet = a_pData->m_oAnimations.GetNamedAnimationSet();

    ANamedAnimation *pObj = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    oVec.m_oVec.w = 1.0f;
    oVec.m_iUnk10 = a_bFlag;
    pObj->Create(a_pName, a_pData->GetModelRef()->GetSkeleton(), oVec);

    pSet->AddAnimation(pObj);
}

// Inline: the original emits these after the static initialiser.
inline void *ATimmyWeapon::GetEntity() { return m_pEntity; }
inline void ATimmyWeapon::AttachTo(void *a_pUnk) { m_pEntity = a_pUnk; }
inline void ATimmyWeapon::SetVisible(TBOOL a_bUnk) {}
inline void ATimmyWeapon::SetFiring(TINT a_iUnk) {}
inline void *ATimmyWeapon::GetWeaponModel() { return TNULL; }
inline void ATimmyWeapon::UpdateAttachments() {}
inline TVector4 ATimmyWeapon::GetMuzzlePosition() { const TVector4 *p = &TVector4::VEC_ZERO; return *p; }
