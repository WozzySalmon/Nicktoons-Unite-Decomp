// Unit 0x7F17845C-0x7F17985C (was game/Unk7F17845C.cpp):
// AProjectileAirBlastGrenade (include/game/AProjectileAirBlastGrenade.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings, floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AProjectileAirBlastGrenade.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AEnemy.h"
#include "game/AIceCube.h"
#include "game/APlayerEntity.h"
#include "game/APropInteractable.h"
#include "game/AShield.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195C20.h"

// Pooled names and the debug globals the collision query takes.
extern TPString8 lbl_80196E38;
extern TPString8 lbl_80196E3C;
extern TINT lbl_80198068;
extern TFLOAT lbl_8019806C;
extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984D0;
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern TUnk7F1E6E18VTable lbl_8009C0A8 __asm__("lbl_8009C0A8");

// The vortex's model matrix, returned by value (the other unit declares the
// same function with no result, but the caller here supplies r4).
TMatrix44 Unk7F17A1E0(AProjectileAirBlastVortex *a_pObject);
extern TUnk8019599C *lbl_8019599C __asm__("lbl_8019599C");

TDEFINE_CLASS(AProjectileAirBlastGrenade, AProjectile, 0x10000, 16);

AProjectileAirBlastGrenade::AProjectileAirBlastGrenade()
    : AProjectile(9), m_fUnk4C(-1.0f), m_pUnk48(TNULL), m_iUnk54(0),
      m_oEffect(lbl_80196E38, *(TINT *)&lbl_8019599C->m_pUnk34->m_fUnk04, 0.0f)
{
    m_pUnkC0 = TNULL;
    m_pUnkC4 = TNULL;
    m_fUnkCC = lbl_8019599C->m_pUnk34->m_fUnk50;

    m_oRef40 = lbl_801958A0->Unk7F05F25C(TString8("jimmy_wpnsphere", 0));
    m_oRef40->Unk7F05C010(0);
    m_oRef40->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oRef40->Unk7F05C808();

    m_oRef44 = lbl_801958A0->Unk7F05F25C(TString8("jimmy_weaponglow", 0));
    m_oRef44->Unk7F05C010(0);
    m_oRef44->Unk7F05C808();
    m_oRef44->m_uiUnk14 |= 0x10;
}

AProjectileAirBlastGrenade::~AProjectileAirBlastGrenade()
{
    AModelInstance *pGlow = m_oRef44.Get();
    if (pGlow) {
        m_oRef44 = TNULL;
        lbl_801958A0->Unk7F05F410(pGlow);
    }
    AModelInstance *pSphere = m_oRef40.Get();
    if (pSphere) {
        m_oRef40 = TNULL;
        lbl_801958A0->Unk7F05F410(pSphere);
    }
    // The inline body of ~TUnk7F1E6E18 (fn_7F1E70E4, in the other unit).
    m_oEffect.m_pUnk50 = &lbl_8009C0A8;
    TPooledString8 *pName = m_oEffect.m_pUnk00;
    if (pName) {
        if (pName->DecRefCount() == 0)
            pName->Delete();
        m_oEffect.m_pUnk00 = TNULL;
    }
}

void AProjectileAirBlastGrenade::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_pUnkC4 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196E3C, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectileAirBlastGrenade::Unk7F1789E8(TUnk7F16D7CC *a_pUnk48, TINT a_iUnkC8, TFLOAT a_fUnk50)
{
    m_fUnk50 = a_fUnk50;
    m_iUnk54 = 1;
    m_iUnkC8 = a_iUnkC8;
    m_pUnk48 = a_pUnk48;
    m_oRef40->Unk7F05C5A0(1.0f);
    m_oRef44->Unk7F05C5A0(1.0f);
    TVector4 &vSphere = m_oRef40->m_vUnk20;
    vSphere.x = 1.0f;
    vSphere.y = 1.0f;
    vSphere.z = 1.0f;
    vSphere.w = 1.0f;
    TVector4 &vGlow = m_oRef44->m_vUnk20;
    vGlow.x = 1.0f;
    vGlow.y = 1.0f;
    vGlow.z = 1.0f;
    vGlow.w = 1.0f;
    m_fUnkCC = lbl_8019599C->m_pUnk34->m_fUnk50;
    if (m_iUnkC8 == 100)
        m_fUnkCC = 2.0f;
}

void AProjectileAirBlastGrenade::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk54 == 1) {
        Unk7F178AD0(a_fDeltaTime);
        return;
    }
    Unk7F179210(a_fDeltaTime);
}

void AProjectileAirBlastGrenade::Unk7F178AD0(TFLOAT a_fDeltaTime)
{
    TUnk8019599CInner *pInner = lbl_8019599C->m_pUnk34;
    TVector4 vPrev(m_vUnk10);
    TUnk7F0649List oList;
    TUnk7F0649Hit aHits[0x100];
    TUnk7F0649Iterator itBegin;
    TUnk7F0649Iterator itEnd;
    TUnk7F0649Iterator itHit;
    TUnk7F0649Hit oNormalHit;
    TVector4 vNormal;
    TVector4 vHit;
    TINT i;

    if (lbl_8019806C == m_fUnk34) {
        m_oRef40->Unk7F05C010(1);
        m_oRef44->Unk7F05C010(1);
    }
    m_vUnk20.y += pInner->m_fUnk40 * a_fDeltaTime;
    AProjectile::Unk03(a_fDeltaTime);

    TVector4 vDelta = m_vUnk10 - vPrev;
    TFLOAT fDistance = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fDistance);

    TMatrix44 oDirection;
    oDirection.Unk7F2933F8(vDelta, TVector4::VEC_NEGY);
    TVector4 vPosition(m_vUnk10);
    m_fUnk50 += pInner->m_fUnk24 * a_fDeltaTime;
    if (!(lbl_801984D0 > m_fUnk50))
        m_fUnk50 -= lbl_801984D0;
    oDirection.Unk7F293358(m_fUnk50);
    m_oRef40->Unk7F05BBDC(oDirection);
    m_oRef44->Unk7F05BEC0(m_vUnk10);

    if (m_pUnkC4) {
        AParticleSystemGeneric *pEffect = (AParticleSystemGeneric *)m_pUnkC4;
        pEffect->m_vUnk20 = m_vUnk10;
    }

    TFLOAT fScale = m_oRef40->Unk7F05C5B8();
    if (fScale < 0.0f) {
        fScale -= a_fDeltaTime * (1.0f / pInner->m_fUnk3C);
        m_oRef40->Unk7F05C5A0(fScale);
        m_oRef44->Unk7F05C5A0(fScale);
    }

    TINT iFlags = m_iUnkC8 == 100 ? 0x42 : 0xC1;
    oList.m_pUnk0 = TNULL;
    for (i = 0; i < 0x100; i++) {
        aHits[i].m_iUnk0 = 0;
        aHits[i].m_iUnk4 = -1;
        aHits[i].m_iUnk8 = -1;
        aHits[i].m_fUnkC = -1.0f;
        aHits[i].m_iUnk10 = 0;
    }

    if (TUnk801958E8::ms_pSingleton->Unk7F063540(
            vPrev, vDelta, fDistance, &oList, (void *)m_pUnk48->m_iUnk20,
            TNULL, 0x28, iFlags, lbl_80198068) != TNULL) {
        Unk7F0649E0(&itBegin, &oList);
        Unk7F0649F4(&itEnd, &oList);
        if (itBegin.m_iUnk0 != itEnd.m_iUnk0 || itBegin.m_pUnk4 != itEnd.m_pUnk4) {
            vHit = vPrev + (vDelta * fDistance);
            if (((TUINT32)m_pUnk48->m_iUnk3C - 1) <= 1U) {
                ANTWorldEntity *pTarget = (ANTWorldEntity *)Unk7F069704(m_pUnk48);
                ANTCharEntity *pChar = static_cast<ANTCharEntity *>(pTarget);
                if ((pChar->Unk7F0846BC() && !pChar->Unk7F0803B8()) ||
                    !pChar->Unk7F0846BC()) {
                    pChar->Unk7F084650(static_cast<TObject *>(this), m_iUnkC8, &vHit);
                    vNormal = TVector4::VEC_POSY;
                }
            } else {
                do {
                    Unk7F0649F4(&itHit, &oList);
                    if (itBegin.m_iUnk0 == itHit.m_iUnk0 &&
                        itBegin.m_pUnk4 == itHit.m_pUnk4)
                        break;
                    oNormalHit = itBegin.m_pUnk4[itBegin.m_iUnk0].m_oHit;
                    if (oNormalHit.m_iUnk4 == 0)
                        break;
                    itBegin.m_iUnk0++;
                } while (TTRUE);
                Unk7F0649F4(&itHit, &oList);
                if (itBegin.m_iUnk0 == itHit.m_iUnk0 &&
                    itBegin.m_pUnk4 == itHit.m_pUnk4)
                    vNormal = TVector4::VEC_NEGY;
                else
                    vNormal = Unk7F067D3C(&oNormalHit);
            }

            if (vNormal.Unk7F299154(TVector4::VEC_NEGY) >= 0.5f || m_iUnkC8 == 100) {
                oDirection.Unk7F2933F8(vNormal, TVector4::VEC_POSX);
                oDirection.Unk7F293358(m_fUnk50);
                m_oRef40->Unk7F05BBDC(oDirection);
                m_oRef44->Unk7F05BEC0(vHit);
                m_iUnk54 = 2;
                m_fUnk4C = pInner->m_fUnk4C;

                TVector4 vSpread = vHit;
                vSpread.y += pInner->m_fUnk08;
                m_oEffect.Unk7F1E6E70(oDirection);
                m_pUnkC0 = (AProjectileAirBlastVortex *)
                    TUnk80195C20::ms_pSingleton->Unk7F16D5C4(
                        10, vSpread, TVector4::VEC_ZERO);
                if (m_pUnkC0) {
                    oDirection.Unk7F293218(-lbl_801984CC);
                    m_pUnkC0->Unk11(oDirection);
                }
                if (m_pUnkC4) {
                    ((AParticleSystemGeneric *)m_pUnkC4)->Unk7F22CF48(0, 1);
                    m_pUnkC4 = TNULL;
                }
            } else {
                Unk07();
            }
        }
    }
}

void AProjectileAirBlastGrenade::Unk7F179210(TFLOAT a_fDeltaTime)
{
    TUnk8019599CInner *pInner = lbl_8019599C->m_pUnk34;
    TMatrix44 oMatrix;
    TMatrix44 oModelMatrix;
    TUINT32 uiCount;
    TUINT32 i;

    m_fUnk4C -= a_fDeltaTime;
    if (!(m_fUnk4C > 0.0f)) {
        Unk07();
        return;
    }

    TFLOAT fScale = m_oRef40->Unk7F05C5B8();
    if (fScale < 1.0f) {
        fScale -= a_fDeltaTime * (1.0f / pInner->m_fUnk3C);
        m_oRef40->Unk7F05C5A0(fScale);
        m_oRef44->Unk7F05C5A0(fScale);
    }

    TFLOAT fSize = ((m_fUnkCC - 1.0f) *
                    (1.0f - (m_fUnk4C / pInner->m_fUnk4C))) + 1.0f;
    m_oRef40->m_vUnk20 = TVector4(fSize, fSize, fSize, 1.0f);
    m_oRef44->m_vUnk20 = TVector4(fSize, fSize, fSize, 1.0f);
    m_oRef40->Unk7F05BDBC(oMatrix);
    oMatrix.Unk7F293358(-pInner->m_fUnk24 * a_fDeltaTime);
    if (m_pUnkC0) {
        oModelMatrix = Unk7F17A1E0(m_pUnkC0);
        m_oRef44->Unk7F05BEC0(*(const TVector4 *)&oModelMatrix);
    }
    m_oRef40->Unk7F05BBDC(oMatrix);
    m_oEffect.Unk7F1E7084(a_fDeltaTime);

    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vUnk10, &uiCount, TNULL, 0, 500, 0, m_fUnkCC);
    for (i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = apFound[i].m_pEntity;
        if (TMath::Abs(pEntity->m_vTranslation.y - m_pUnk48->m_fUnk64) >=
            m_fUnkCC * 0.5f)
            continue;

        if (m_iUnkC8 == 100 && pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            APlayerEntity *pPlayer = &static_cast<APlayerEntity &>(*pEntity);
            if (!pPlayer->Unk7F0803B8())
                pEntity->Unk7F084650(static_cast<TObject *>(this), m_iUnkC8, &m_vUnk10);
        } else if (pEntity->GetClass()->IsA(&AEnemy::ms_oClass)) {
            AEnemy *pEnemy = &static_cast<AEnemy &>(*pEntity);
            if (!pEnemy->Unk7F0803B8())
                pEntity->Unk7F084650(static_cast<TObject *>(this), m_iUnkC8, &m_vUnk10);
        } else if (pEntity->GetClass()->IsA(&AShield::ms_oClass) ||
                   pEntity->GetClass()->IsA(&APropInteractable::ms_oClass)) {
            pEntity->Unk7F084650(static_cast<TObject *>(this), m_iUnkC8, &m_vUnk10);
        } else if (pEntity->GetClass()->IsA(&AIceCube::ms_oClass)) {
            pEntity->Unk7F084650(static_cast<TObject *>(this), m_iUnkC8, &m_vUnk10);
        }
    }
}

void AProjectileAirBlastGrenade::Unk06()
{
    AProjectile::Unk06();
    m_oRef40->Unk7F05C010(0);
    m_oRef44->Unk7F05C010(0);
    m_pUnk48 = TNULL;
    m_fUnk4C = -1.0f;
    m_iUnk54 = 0;
    m_pUnkC0 = TNULL;
    if (m_pUnkC4) {
        ((AParticleSystemGeneric *)m_pUnkC4)->Unk7F22CF48(0, 1);
        m_pUnkC4 = TNULL;
    }
}

void AProjectileAirBlastGrenade::Unk07()
{
    m_oEffect.Unk7F1E70D4();
    Unk06();
}

void AProjectileAirBlastGrenade::Unk04()
{
    if (m_oRef44->m_uiUnk14 & 1)
        m_oRef44->Unk7F05D8B4();
}
