// Unit 0x7F18B300-0x7F18BB00: AWeapon, the base of the weapons.

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeapon.h"
#include "game/AWeaponGhostPhaseableImpl.h"
// Declares fn_7F196500 as TINT, as its other caller in the game uses it.
#include "game/AWeaponFlareGunImpl.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk801959A0.h"
#include "game/TUnk801956B8.h"

TDEFINE_CLASS(AWeapon, TObject, 0x10000, 4);

// The callback the entity search calls for each candidate. Its vtable is the
// table at 0x8008C9E8; the object keeps the weapon's entity at +4.
class TUnk8008C9E8 : public TUnk801959A0Callback {
public:
    TUnk8008C9E8(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) __asm__("fn_7F18BA20");

    ANTWorldEntity *m_pEntity; // 0x4
};

AWeapon::AWeapon()
    : m_pUnk04(TNULL), m_pEntity(TNULL), m_iUnk0C(0)
{
}

AWeapon::~AWeapon()
{
    AModelInstance *pNull = TNULL;
    AModelInstance **ppModel = &m_pUnk04;
    AModelInstance *pModel = *ppModel;
    if (pModel != pNull) {
        if (pModel->m_iRefCount-- == 1)
            delete (TUnk7F05D870Delete *)m_pUnk04;
        *ppModel = pNull;
        if (pNull)
            pNull->m_iRefCount++;
    }
}

AModelInstance *AWeapon::Unk7F18B468() { return m_pUnk04; }

TBOOL AWeapon::Unk7F18B470()
{
    if (m_pUnk04)
        return m_pUnk04->m_uiUnk14 & 1;
    return TFALSE;
}

void AWeapon::Unk7F18B490(TBOOL a_bUnk)
{
    if (m_pUnk04)
        m_pUnk04->Unk7F05C010(a_bUnk);
}

TBOOL AWeapon::Unk7F18B4BC()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    TINT iParam = Unk7F18BA04();
    void *pEntity = (void *)Unk7F196500(iParam);
    if (pManager->Unk7F196290((TINT)pEntity, iParam) == 0)
        return TFALSE;
    return TTRUE;
}

TINT AWeapon::Unk7F18B524(TBOOL a_bUnk1, TBOOL a_bUnk2)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (((ANTWorldEntity *)m_pEntity)->GetClass()->IsA(pClass)) {
        TBOOL bUnk = TFALSE;
        APlayerEntity *pEntity = (APlayerEntity *)m_pEntity;
        if (pEntity->m_iUnk2F8 != 0 || pEntity->m_iUnk2E8 != 0 || lbl_80195A0C != 0)
            bUnk = TTRUE;
        if (bUnk != 1) {
            void *pModel;
            TINT iFlags;
            TUnk80195C40 *pManager;
            if (a_bUnk1 == 1) {
                pManager = TUnk80195C40::ms_pSingleton;
                pModel = (void *)Unk7F18BA04();
                iFlags = 2;
            }
            else {
                pManager = TUnk80195C40::ms_pSingleton;
                pModel = (void *)Unk7F18BA04();
                iFlags = 0;
            }
            TINT iValue = pManager->Unk7F1965B0((TINT)pModel, iFlags);
            if (a_bUnk2 == 1)
                ((APlayerEntity *)m_pEntity)->Unk7F0A0190(-iValue);
            return iValue;
        }
    }
    return 0;
}

TINT AWeapon::Unk7F18B644(void *a_pVec, TINT a_iUnk, TFLOAT a_fDotLimit, TFLOAT a_fMaxDist)
{
    void *pVec = a_pVec;
    TINT iParam = a_iUnk;
    TUnk8008C9E8 oSearch((ANTWorldEntity *)m_pEntity);

    TUINT32 uiCount;
    void *pResults = TUnk801959A0::ms_pSingleton->Unk7F075B94((TUINT8 *)m_pEntity + 0x60,
                                                                &uiCount, &oSearch, 0, 0x1F4, 0);
    TUINT32 iByte = 0; // the running count of targets actually handled
    TUINT32 i = 0;
    TUINT32 iFound = 0; // byte offset into the results
    for (;;) {
        if (iByte >= uiCount)
            break;
        APlayerEntity *pTarget = *(APlayerEntity **)((TUINT8 *)pResults + iFound);
        void *pTargetFlags = *(void **)((TUINT8 *)pTarget + 0x20);
        if (pTargetFlags) {
            void *pFlags = ((APlayerEntity *)m_pEntity)->Unk7F0803B8();
            TINT iMask = 0xC1;
            if (pFlags)
                iMask = 0x10;
            if ((*(TINT *)((TUINT8 *)pTargetFlags + 0x38) & iMask) != 0) {
                TFLOAT fRadius = *(TFLOAT *)((TUINT8 *)pTarget + 0x80);
                TFLOAT fDist = TVector4::Distance(((ANTWorldEntity *)m_pEntity)->m_vTranslation,
                                                  ((ANTWorldEntity *)pTarget)->m_vTranslation);
                if (fDist - fRadius >= a_fMaxDist)
                    continue;
                TVector4 oDir = ((ANTWorldEntity *)pTarget)->m_vTranslation -
                                ((ANTWorldEntity *)m_pEntity)->m_vTranslation;
                oDir.Normalise();
                TFLOAT fDot = ((TVector4 *)pVec)->Unk7F299154(oDir);
                if (fDot <= a_fDotLimit)
                    continue;
                TVector4 oPos = ((ANTWorldEntity *)pTarget)->Unk7F0847A8();
                TVector4 oScaled;
                oScaled.Multiply(oDir, fRadius);
                TVector4 oDelta = oPos - oScaled;
                ((ANTWorldEntity *)pTarget)->Unk7F084650(
                    m_pEntity ? (void *)((TUINT8 *)m_pEntity + 0x18) : TNULL, iParam, &oDelta);
                ++iByte;
            }
        }
        ++i;
        iFound += 8;
        if (i >= uiCount)
            break;
    }
    return iByte;
}

void AWeapon::Unk7F18B8E0(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (((ANTWorldEntity *)m_pEntity)->GetClass()->IsA(pClass)) {
        TUnk801956B8::ms_pSingleton->Unk7F02F6F4(((APlayerEntity *)m_pEntity)->m_pUnk318,
                                                  a_iUnk1, a_iUnk2, a_iUnk3, 0);
    }
}

TBOOL TUnk8008C9E8::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pEntity == a_pEntity)
        goto zero;
    bResult = TFALSE;
    if (a_pEntity->Unk7F0846BC() != 0) {
        bResult = TTRUE;
        goto done;
    }
    if (a_pEntity->Unk7F084694() != 0) {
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
