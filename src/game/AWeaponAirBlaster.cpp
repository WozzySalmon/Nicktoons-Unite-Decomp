// Unit 0x7F18BB00-0x7F18CDDC (was game/Unk7F18BB00.cpp): AWeaponAirBlaster.

#include <new>
// Nothing here uses these strings, but the original's .rodata has them just
// after "bad_alloc", so the file includes the header that brings them in.
#include "toshi/TTextureFactory.h"

#include "game/AWeaponAirBlaster.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AApplication.h"
#include "game/ANTWorldEntity.h"
#include "game/AProjectileAirBlast.h"
#include "game/AProjectileAirBlastGrenade.h"
#include "game/ANickToonsWorldState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

extern TPString8 lbl_80196E20 __asm__("lbl_80196E20");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
extern TPString8 lbl_80196E24 __asm__("lbl_80196E24");

TDEFINE_CLASS(AWeaponAirBlaster, TObject, 0x10000, 16);

// Defined after the first global function (GetClass) so the unit's
// _GLOBAL_.I/.D names stay the same; extern so they are written to .rodata
// here, before the constructor's strings, as in the original.
// The three numbers used to aim the sphere effects, in the order of the
// "jimmy_wpnsphere" models' keyframe arrays in the original's .rodata.
extern const TFLOAT s_aAirBlasterSphereAngles[3] = { -9.425f, -18.85f, -9.425f };
// The size written into each sphere particle.
extern const TFLOAT s_aAirBlasterSphereSizes[3] = { 1.0f, 0.85f, 0.85f };
// Three (x, z) directions through which the charged spheres move.
extern const TFLOAT s_aAirBlasterSphereDirections[6] = {
    0.0f, 0.0f, 0.1f, 0.1f, -0.17f, 0.03f
};

AWeaponAirBlaster::AWeaponAirBlaster() : AWeapon()
{
    m_pEffect = TNULL;
    m_iState = 0;
    m_iSound = -1;
    m_bSound = TFALSE;
    m_fSoundValue = 0.0f;
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("jimmy_airgun", 0);
        m_pUnk04 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
    {
        TString8 oNozzle("nozzle", 0);
        m_iNozzle = m_pUnk04->Unk7F05C1C0(oNozzle);
    }
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("jimmy_wpnsphere", 0);
        m_pUnk10 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk10->Unk7F05C010(0);
    m_pUnk10->Unk7F05C808();
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("jimmy_weaponglow", 0);
        m_pUnk14 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk14->Unk7F05C010(0);
    m_pUnk14->Unk7F05C808();
    m_pUnk14->m_uiUnk14 |= 0x10;
    for (TINT i = 0; i < 3; i++) {
        TVector4 v(0.69f, 0.82f, 1.0f, 0.0f);
        m_aEffects[i].Unk7F1E8F20(v, 1.0f, s_aAirBlasterSphereAngles[i]);
    }
}

AWeaponAirBlaster::~AWeaponAirBlaster()
{
    if (m_pUnk14) {
        AModelInstance *pModel = m_pUnk14.Get();
        m_pUnk14 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk10) {
        AModelInstance *pModel = m_pUnk10.Get();
        m_pUnk10 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_pUnk04) {
        AModelInstance *pModel = m_pUnk04.Get();
        m_pUnk04 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void AWeaponAirBlaster::Unk7F18C154()
{
    if (m_iState != 0)
        return;
    m_iState = 1;
    m_fCharge = 0.0f;
    {
        TFLOAT fTwoPi = lbl_801984D0;
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        m_fAngle = fTwoPi * pRandom->GetFloat();
    }
    m_pUnk10->Unk7F05C010(1);
    m_pUnk14->Unk7F05C010(1);
    m_pEffect = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196E20, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (m_pEffect) {
        AParticleEmitter *pObjects = m_pEffect->GetEmitter(lbl_80196E20);
        for (TINT i = 0; i < 3; i++) {
            AParticle *pParticle = pObjects->Unk7F233D80();
            if (pParticle) {
                pParticle->m_fUnk5C = s_aAirBlasterSphereSizes[i];
                m_afCharge[i] = 0.0f;
                m_aEffects[i].Unk7F1E8F50(pParticle);
            }
        }
    }
    if (m_iSound == -1) {
        TMatrix44 oMatrix;
        m_pUnk04->Unk7F05C25C(m_iNozzle, oMatrix);
        ASoundManager *pSoundManager = ASoundManager::ms_pSingleton;
        TVector4 vPos = oMatrix.GetTranslation();
        m_iSound = pSoundManager->Unk7F03CE84(0x55, vPos.AsVector3(), -1.0f);
        m_bSound = TTRUE;
        pSoundManager->Unk7F03D768(m_iSound, 1.0f);
        m_fSoundValue = pSoundManager->Unk7F03D8EC(m_iSound);
    }
}

void AWeaponAirBlaster::Unk7F18BA1C()
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound);
        m_iSound = -1;
        m_bSound = TFALSE;
    }
    if (m_iState == 0)
        return;
    if (m_iState == 2) {
        TMatrix44 oMatrix;
        m_pUnk04->Unk7F05C25C(m_iNozzle, oMatrix);
        TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        TVector4 vPos = oMatrix.GetTranslation();
        vPos.Add(vForward * 0.2f);
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196E24, vPos, vForward, 1);
    }
    m_iState = 0;
    m_pUnk10->Unk7F05C010(0);
    m_pUnk14->Unk7F05C010(0);
    TUnk7F1E8F14 *pEffect = m_aEffects;
    TINT iCount = 3;
    do {
        TBOOL bActive = TTRUE;
        if (pEffect->m_pParticle == 0)
            bActive = TFALSE;
        if (bActive)
            pEffect->Unk7F1E8FDC();
        ++pEffect;
    } while (--iCount != 0);
    if (m_pEffect) {
        m_pEffect->Unk7F22CF78();
        m_pEffect = TNULL;
    }
}

void AWeaponAirBlaster::Unk7F18C500(const TVector4 *a_pVec)
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound);
        m_iSound = -1;
    }
    if (m_iState != 0) {
        TUnk7F1E8F14 *pEffect = m_aEffects;
        TINT iCount = 3;
        do {
            TBOOL bActive = TTRUE;
            if (pEffect->m_pParticle == 0)
                bActive = TFALSE;
            if (bActive)
                pEffect->Unk7F1E8FDC();
            ++pEffect;
        } while (--iCount != 0);
        if (m_pEffect) {
            m_pEffect->Unk7F22CF78();
            m_pEffect = TNULL;
        }
    }
    m_pUnk10->Unk7F05C010(0);
    m_pUnk14->Unk7F05C010(0);
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iNozzle, oMatrix);
    if (a_pVec) {
        TVector4 vNeg;
        vNeg = *a_pVec;
        vNeg.x = -vNeg.x;
        vNeg.y = -vNeg.y;
        vNeg.z = -vNeg.z;
        oMatrix.Unk7F2933F8(vNeg, TVector4::VEC_NEGY);
    }
    TVector4 vForward;
    vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    oMatrix.Unk7F293358(lbl_801984D0 * ARandom::ms_pSingleton->m_oRandom.GetFloat());
    if (m_iState == 2)
        Unk7F18B8E0(1, 2, 4);
    TINT iValue = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(8), 8) ^ 2;
    if (m_iState == 2) {
      if (iValue == 1) {
        TVector4 vDir = vForward;
        vDir.NormaliseXZ();
        vDir.Set(-vDir.x, -vDir.y, -vDir.z, 1.0f);
        TMatrix44 oDirection;
        oDirection.Unk7F2933F8(vDir, TVector4::VEC_NEGY);
        oDirection.Unk7F293218(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk44 * 0.017453294f);
        TVector4 vAim;
        vAim = oDirection.AsBasisVector4(BASISVECTOR_FORWARD);
        // The motor at ANTWorldEntity+0x9C answers the damage query in slot 11.
        TFLOAT fDamage = static_cast<ANTWorldEntity *>(m_pEntity)->m_oComponents.m_pMotor->Unk11();
        TVector4 vScaled;
        vScaled.Multiply(vAim, fDamage * 0.5f);
        TVector4 vExtra;
        vExtra = vAim * TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk48;
        vScaled.Add(vExtra);
        vScaled.w = 1.0f;
        AProjectileAirBlastGrenade *pProjectile = (AProjectileAirBlastGrenade *)
            TUnk80195C20::ms_pSingleton->Unk7F16D5C4(9, vForward, vScaled);
        if (pProjectile)
            pProjectile->Unk7F1789E8(static_cast<ANTWorldEntity *>(m_pEntity), 3, m_fAngle);
      }
      else {
        TBOOL bUnk = (iValue == 1);
        AProjectileAirBlast *pProjectile = (AProjectileAirBlast *)
            TUnk80195C20::ms_pSingleton->Unk7F16D5C4(8, vForward, TVector4::VEC_ZERO);
        if (pProjectile) {
            static_cast<ANTWorldEntity *>(m_pEntity)->m_oComponents.m_pMotor->Unk11();
            pProjectile->Unk7F1776BC(static_cast<ANTWorldEntity *>(m_pEntity), bUnk, oMatrix);
        }
        static TFLOAT s_fUnk = Unk7F312390(
            TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk50 * 0.017453294f);
        TINT iMode = 1;
        if (m_iState == 2)
            iMode = 2;
        Unk7F18B644(*a_pVec, TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk4C, iMode, s_fUnk);
      }
    }
    if (m_iState == 2)
        Unk7F18B524(1, 1);
    else
        Unk7F18B524(0, 1);
    m_iState = 0;
}

void AWeaponAirBlaster::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_iState == 0)
        return;
    TMatrix44 oMatrix;
    m_pUnk04->Unk7F05C25C(m_iNozzle, oMatrix);
    if (m_iState == 1) {
        TFLOAT fValue = m_fCharge + a_fDeltaTime;
        m_fCharge = fValue;
        TFLOAT fCharge = 1.0f;
        if (!(fValue < 1.0f)) {
            m_iState = 2;
        }
        else {
            fCharge = fValue;
        }
        TVector4 v(fCharge, fCharge, fCharge, 1.0f);
        m_pUnk10->SetUnk20(v);
        m_pUnk14->SetUnk20(v);
        if (m_bSound == 1) {
            TFLOAT fValue2 = m_fSoundValue;
            if (!(fValue2 >= 3.0f)) {
                TFLOAT fNew = (1.0f / (3.0f - fValue2)) * a_fDeltaTime * 2.5f + fValue2;
                m_fSoundValue = fNew;
                ASoundManager::ms_pSingleton->Unk7F03D768(m_iSound, fNew);
            }
            else {
                m_bSound = TFALSE;
            }
        }
    }
    {
        TVector4 v;
        TUnk7F1E8F14 *pEffect = m_aEffects;
        const TFLOAT *pfDirection = s_aAirBlasterSphereDirections;
        const TFLOAT *pfEnd = pfDirection + 4;
        for (TINT i = 0; pfDirection <= pfEnd; i++) {
            TBOOL bActive = TTRUE;
            if (pEffect->m_pParticle == 0)
                bActive = TFALSE;
            if (bActive) {
                TFLOAT fValue = m_afCharge[i];
                if (fValue < 0.75f) {
                    fValue += a_fDeltaTime;
                    m_afCharge[i] = fValue;
                    if (m_afCharge[i] > 0.75f)
                        m_afCharge[i] = 0.75f;
                }
                pEffect->Unk7F1E9388(m_afCharge[i] * 1.33333337f);
                v.Set(pfDirection[0], 0.0f, pfDirection[1], 1.0f);
                TMatrix44::TransformVector(v, oMatrix, v);
                pEffect->Unk7F1E907C(v, a_fDeltaTime);
            }
            ++pEffect;
            pfDirection += 2;
        }
    }
    m_fAngle += TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk24 * a_fDeltaTime;
    if (!(lbl_801984D0 > m_fAngle))
        m_fAngle -= lbl_801984D0;
    oMatrix.Unk7F293358(m_fAngle);
    m_pUnk10->Unk7F05BBDC(oMatrix);
    m_pUnk14->Unk7F05BEC0(oMatrix.GetTranslation());
}

void AWeaponAirBlaster::Unk7F18CCB4()
{
    if ((m_pUnk14->m_uiUnk14 & 1) != 0)
        m_pUnk14->Unk7F05D8B4();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AWeaponAirBlaster_StrippedConstant()
{
    return -1.0f;
}
