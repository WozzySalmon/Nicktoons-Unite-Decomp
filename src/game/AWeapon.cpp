// Unit 0x7F18B300-0x7F18BB00: AWeapon, the base of the weapons.

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeapon.h"
#include "game/AWeaponGhostPhaseableImpl.h"
// Declares AWeaponManager::GetWeaponOwner as TINT, as its other caller in the game uses it.
#include "game/AWeaponFlareGunImpl.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AWeaponManager.h"
#include "game/AEntityHash.h"
#include "game/AVibrationManager.h"

TDEFINE_CLASS(AWeapon, TObject, 0x10000, 4);

// The callback the entity search calls for each candidate. Its vtable is the
// table at 0x8008C9E8; the object keeps the weapon's entity at +4.
class AWeaponHitCallback : public AEntityHashCallback {
public:
    AWeaponHitCallback(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity; // 0x4
};

AWeapon::AWeapon()
    : m_pEntity(TNULL), m_iUnk0C(0)
{
}

AWeapon::~AWeapon()
{
}

AModelInstance *AWeapon::GetModel() { return m_pWeaponModel; }

TBOOL AWeapon::IsVisible()
{
    if (m_pWeaponModel)
        return m_pWeaponModel->m_iFlags & 1;
    return TFALSE;
}

void AWeapon::SetVisible(TBOOL a_bUnk)
{
    if (m_pWeaponModel)
        m_pWeaponModel->SetVisible(a_bUnk);
}

TBOOL AWeapon::IsUnlocked()
{
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    TINT iParam = GetWeaponType();
    void *pEntity = (void *)AWeaponManager::GetWeaponOwner(iParam);
    if (pManager->GetLevel((TINT)pEntity, iParam) == 0)
        return TFALSE;
    return TTRUE;
}

TINT AWeapon::GetShotCost(TBOOL a_bUnk1, TBOOL a_bUnk2)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (((ANTWorldEntity *)m_pEntity)->GetClass()->IsA(pClass)) {
        TBOOL bUnk = TFALSE;
        APlayerEntity *pEntity = (APlayerEntity *)m_pEntity;
        if (pEntity->m_iInfiniteEnergy != 0 || pEntity->m_iFreeEnergy != 0 || g_iInfinitePower != 0)
            bUnk = TTRUE;
        if (bUnk != 1) {
            void *pModel;
            TINT iFlags;
            AWeaponManager *pManager;
            if (a_bUnk1 == 1) {
                pManager = AWeaponManager::ms_pSingleton;
                pModel = (void *)GetWeaponType();
                iFlags = 2;
            }
            else {
                pManager = AWeaponManager::ms_pSingleton;
                pModel = (void *)GetWeaponType();
                iFlags = 0;
            }
            TINT iValue = pManager->GetEnergyCost((TINT)pModel, iFlags);
            if (a_bUnk2 == 1)
                ((APlayerEntity *)m_pEntity)->AddEnergy(-iValue);
            return iValue;
        }
    }
    return 0;
}

TINT AWeapon::HitEntitiesInFront(const TVector4 &a_rVec, TFLOAT a_fMaxDist, TINT a_iUnk, TFLOAT a_fDotLimit)
{
    AWeaponHitCallback oSearch((ANTWorldEntity *)m_pEntity);

    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius((TUINT8 *)m_pEntity + 0x60, a_fMaxDist,
                                                                          &uiCount, &oSearch, 0, 0x1F4, 0);
    TINT iHandled = 0;
    for (TUINT32 i = 0; i < uiCount; i++) {
        AEntityHashResult &rResult = AEntityHashResultAt(pResults, i);
        ANTWorldEntity *pTarget = rResult.m_pEntity;
        if (*(void **)((TUINT8 *)pTarget + 0x20)) {
            void *pSelfFlags = ((APlayerEntity *)m_pEntity)->GetPhasedOut();
            TUINT8 *pFlags = *(TUINT8 **)((TUINT8 *)pTarget + 0x20);
            TINT iMask = 0xC1;
            if (pSelfFlags)
                iMask = 0x10;
            TBOOL bUsable = (*(TINT *)(pFlags + 0x38) & iMask) != 0;
            if (bUsable) {
                TFLOAT fDist = TVector4::Distance(((ANTWorldEntity *)m_pEntity)->m_vTranslation,
                                                  pTarget->m_vTranslation);
                if (fDist - *(TFLOAT *)((TUINT8 *)pTarget + 0x80) >= a_fMaxDist)
                    continue;
                TVector4 oDir = pTarget->m_vTranslation -
                                ((ANTWorldEntity *)m_pEntity)->m_vTranslation;
                oDir.Normalise();
                TFLOAT fDot = a_rVec.DotProduct3(oDir);
                if (fDot <= a_fDotLimit)
                    continue;
                TVector4 oDelta = pTarget->GetCentre() - oDir * *(TFLOAT *)((TUINT8 *)pTarget + 0x80);
                pTarget->HandleMessage(
                    m_pEntity ? (void *)((TUINT8 *)m_pEntity + 0x18) : TNULL, a_iUnk, &oDelta);
                ++iHandled;
            }
        }
    }
    return iHandled;
}

void AWeapon::Rumble(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (((ANTWorldEntity *)m_pEntity)->GetClass()->IsA(pClass)) {
        AVibrationManager::ms_pSingleton->PlayByStrength(((APlayerEntity *)m_pEntity)->m_iPlayerIndex,
                                                  a_iUnk1, a_iUnk2, a_iUnk3, 0);
    }
}

inline TBOOL AWeaponHitCallback::Accept(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pEntity == a_pEntity)
        goto zero;
    bResult = TFALSE;
    if (a_pEntity->IsHostile() != 0) {
        bResult = TTRUE;
        goto done;
    }
    if (a_pEntity->IsAttackableProp() != 0) {
        bResult = TTRUE;
        goto done;
    }
    goto done;
zero:
    bResult = TFALSE;
done:
    return bResult;
}

// The original's .rodata has these strings and a -1.0f that no function in
// this unit uses: a function removed by the linker left its data behind.
static TSTRIPPED TFLOAT AWeapon_StrippedConstant() { return -1.0f; }
