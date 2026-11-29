// Unit 0x7F19C7C0-0x7F19D478 (was game/Unk7F19C7C0.cpp): AWeaponWaterSpray
// (include/game/AWeaponWaterSpray.h), Jimmy's water spray.

#include <new>
// The original's .rodata has these strings after "bad_alloc", and no code
// here uses them.
#include "toshi/TTextureFactory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ARandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponWaterSpray.h"

// The linker removed a function that used this string, but left the string.
// What the function did is unknown.
static TSTRIPPED const TCHAR *AWeaponWaterSpray_StrippedString()
{
    return "ParticleSystemType";
}

extern TPString8 lbl_8019713C __asm__("lbl_8019713C");
extern TPString8 lbl_801972EC __asm__("lbl_801972EC");
extern const TFLOAT lbl_80198124 __asm__("lbl_80198124");

TINT Unk7F19C7C0(TINT a_iValue)
{
    switch (a_iValue) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 0;
    case 5: return 1;
    case 6: return 2;
    case 7: return 3;
    case 8: return 0;
    case 9: return 1;
    case 10: return 2;
    case 11: return 3;
    case 12: return 0;
    case 13: return 1;
    case 14: return 2;
    case 15: return 3;
    default:
        return 0;
    }
}

TINT Unk7F19C85C(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 0x10; i++) {
        if (TStringManager::String8CompareNoCase(lbl_800B8230[i], a_szName, -1) == 0)
            return i;
    }
    return 0x11;
}

TDEFINE_CLASS(AWeaponWaterSpray, TObject, 0x10000, 16);

AWeaponWaterSpray::AWeaponWaterSpray() : m_pUnk10(TNULL), m_pModel(TNULL)
{
    m_iState = 0;
    m_iNozzle = -1;
}

void AWeaponWaterSpray::Unk7F19C988(TRef<AModelInstance> &a_rModel, TINT a_iJoint)
{
    AModelInstance **ppModel = &m_pModel;
    if (*ppModel != a_rModel.Get()) {
        if (*ppModel) {
            if ((*ppModel)->DecRefCount() == 0)
                delete (TUnk7F05D870Delete *)*ppModel;
        }
        *ppModel = a_rModel.Get();
        if (*ppModel)
            (*ppModel)->IncRefCount();
    }
    if (a_iJoint > -1)
        m_iNozzle = a_iJoint;
    else {
        TString8 oName("nozzle", 0);
        m_iNozzle = a_rModel.Get()->Unk7F05C1C0(oName);
    }
    a_rModel = TNULL;
}

void AWeaponWaterSpray::Unk7F19CAD4()
{
    m_iState = 1;
    m_iUnk50 = -1;
    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801972EC, TVector4::VEC_ZERO,
                                                         TVector4::VEC_NEGY, 1);
    if (pEffect) {
        TUnk7F22CE88Obj *pObject = (TUnk7F22CE88Obj *)pEffect;
        m_pUnk10 = pObject->Unk7F22CE88Ex(lbl_801972EC);
    }
}

void AWeaponWaterSpray::Unk7F19CB40()
{
    if (m_iState) {
        TUnk7F22CE88Obj *pEffect = m_pUnk10;
        m_iState = 0;
        if (pEffect) {
            pEffect->m_pUnkC->m_pUnk0->Unk7F22CF48Ex(0, 1);
            m_pUnk10 = TNULL;
        }
    }
}

void AWeaponWaterSpray::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    TQuaternion qEnd;
    TINT iCount;
    TINT i;

    if (m_iState == 0)
        return;
    if (m_iState == 1) {
        m_iState = 2;
        m_fTime = 0.0f;
        m_pModel->Unk7F05C25C(m_iNozzle, oMatrix);
        TVector4 vScaled;
        vScaled.Multiply(*(const TVector4 *)&oMatrix.m_f31, 4.0f);
        TVector4 vDirection;
        vDirection = vScaled;
        Unk7F19D1F0(oMatrix, vDirection, 1, TVector4::VEC_ZERO);
        if (m_iUnk50 == 0) {
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019713C,
                *(const TVector4 *)&oMatrix.m_f41, *(const TVector4 *)&oMatrix.m_f31, 1);
        }
        m_qRotation.Unk7F293890(oMatrix);
        m_vPosition = *(const TVector4 *)&oMatrix.m_f41;
        return;
    }

    m_fTime += a_fDeltaTime;
    m_pModel->Unk7F05C25C(m_iNozzle, oMatrix);
    qEnd.Unk7F293890(oMatrix);
    iCount = Unk7F28FD88(m_fTime * 59.999996f);
    if (iCount < 1)
        goto done;

    for (i = 1; i <= iCount; i++) {
        TFLOAT fT = (TFLOAT)i * 0.01666666753590107f / m_fTime;
        TQuaternion qInterp;
        qInterp = m_qRotation;
        TQuaternion::Slerp(qInterp, m_qRotation, qEnd, fT);
        TMatrix44 oRotMatrix;
        oRotMatrix.SetFromQuaternion(qInterp);
        TVector4 vPosition;
        vPosition.Lerp4(m_vPosition, *(const TVector4 *)&oMatrix.m_f41, fT);
        if (i == iCount) {
            m_qRotation = qInterp;
            m_vPosition = vPosition;
        }

        TFLOAT fRemaining = m_fTime - fT;
        TVector4 vVelocity;
        vVelocity.Multiply(*(const TVector4 *)&oRotMatrix.m_f31, 4.0f);
        TVector4 vOffset;
        vOffset = vVelocity;
        vOffset.y += lbl_80198124 * fRemaining;
        TFLOAT fMin = -0.2f;
        TFLOAT fMax = 0.2f;
        TFLOAT fRandom = ARandom::GetSingleton()->m_oRandom.GetFloat();
        TVector4 vRandom;
        vRandom.Set(0.0f, 0.0f, fMin + (fMax - fMin) * fRandom, 0.0f);
        TMatrix44::Unk7F293550(vRandom, oRotMatrix, vRandom);
        vOffset.Add(vRandom);

        TFLOAT fMinSpread = -0.0375f;
        TFLOAT fMaxSpread = 0.0375f;
        TVector4 vScaledOffset;
        vScaledOffset.Multiply(vOffset, fT);
        vPosition.Add(vScaledOffset);
        TFLOAT fSpreadX = fMinSpread + (fMaxSpread - fMinSpread) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        TFLOAT fSpreadY = fMinSpread + (fMaxSpread - fMinSpread) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        TFLOAT fSpreadZ = fMinSpread + (fMaxSpread - fMinSpread) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        vPosition.x += fSpreadX;
        vPosition.y += fSpreadY;
        vPosition.z += fSpreadZ;
        TVector4 vSpread;
        vSpread.Set(fSpreadX, fSpreadY, fSpreadZ, 0.0f);
        vSpread.Multiply(-6.67f);
        Unk7F19D1F0(oRotMatrix, vOffset, i, vSpread);
        if (m_iUnk50 == 0) {
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019713C,
                *(const TVector4 *)&oMatrix.m_f41, *(const TVector4 *)&oMatrix.m_f31, 1);
        }
    }
    m_fTime -= (TFLOAT)iCount * 0.01666666753590107f;
done:;
}

void AWeaponWaterSpray::Unk7F19D1F0(TMatrix44 &a_rMatrix, TVector4 &a_rVector, TINT a_iValue,
                                    const TVector4 &a_rDirection)
{
    if (m_pUnk10 == TNULL)
        return;
    TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(2,
        *(const TVector4 *)&a_rMatrix.m_f41, a_rVector);
    if (pProjectile == TNULL)
        return;
    void *pMatrix = m_pUnk10->Unk7F233D80();
    if (pMatrix != TNULL) {
        TINT iNext = m_iUnk50 + 1;
        m_iUnk50 = iNext % 20;
        void *pEntity = TNULL;
        if (m_pEntity)
            pEntity = m_pEntity;
        Unk7F18AB18(pProjectile, pMatrix, pEntity, a_iValue, m_iUnk50 == 0, &a_rDirection, 0.2f);
    }
    else {
        TUnk80195C20::ms_pSingleton->Unk7F16D650((AProjectile *)pProjectile);
    }
}

inline AWeaponWaterSpray::~AWeaponWaterSpray()
{
    if (m_pModel) {
        if (m_pModel->DecRefCount() == 0)
            delete (TUnk7F05D870Delete *)m_pModel;
    }
    m_pModel = TNULL;
}

inline TINT AWeaponWaterSpray::Unk7F18BA04()
{
    return 5;
}

inline TBOOL AWeaponWaterSpray::Unk7F18B4BC()
{
    return 0;
}
