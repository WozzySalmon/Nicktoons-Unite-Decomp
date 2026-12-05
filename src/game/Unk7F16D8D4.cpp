#include <new>
#include "game/TUnk7F16DD94.h"
#include "toshi/TMath.h"


extern const TFLOAT lbl_801984C8; // PI
extern const TFLOAT lbl_801984D0; // 2 PI

TFLOAT Unk7F3115AC(TFLOAT a_fY, TFLOAT a_fX) __asm__("fn_7F3115AC");

// The frames round x (pitch) and y (yaw).
static TUnk7F16DD94 s_aFrames[2] = {
    TUnk7F16DD94(TVector4(1.0f, 0.0f, 0.0f, 1.0f)),
    TUnk7F16DD94(TVector4(0.0f, 1.0f, 0.0f, 1.0f)),
};

void Unk7F16D8D4(TFLOAT *a_pfPitch, TFLOAT *a_pfYaw, const TVector4 &a_rDirection,
                 const TVector4 &a_rUnused1, const TVector4 &a_rUnused2)
{
    TVector4 vDirection = a_rDirection;
    *a_pfYaw = s_aFrames[1].GetAngle(vDirection);
    s_aFrames[1].Rotate(-*a_pfYaw, vDirection);
    *a_pfPitch = s_aFrames[0].GetAngle(vDirection);
    while (*a_pfPitch > lbl_801984C8)
        *a_pfPitch -= lbl_801984D0;
    while (*a_pfPitch < -lbl_801984C8)
        *a_pfPitch += lbl_801984D0;
    while (*a_pfYaw > lbl_801984C8)
        *a_pfYaw -= lbl_801984D0;
    while (*a_pfYaw < -lbl_801984C8)
        *a_pfYaw += lbl_801984D0;
}

void Unk7F16DA10(TFLOAT *a_pfPitch, TFLOAT *a_pfYaw, TVector4 &a_rVelocity,
                 TFLOAT a_fDeltaTime, TFLOAT a_fTurnRate, const TVector4 &a_rTarget,
                 const TVector4 &a_rPos, TFLOAT a_fAcceleration, TFLOAT a_fMaxSpeed)
{
    TVector4 vDirection = a_rTarget - a_rPos - a_rVelocity * 0.2f;
    TFLOAT fMaxTurn = a_fTurnRate * a_fDeltaTime;
    TFLOAT fYaw = s_aFrames[1].GetAngle(vDirection);
    s_aFrames[1].Rotate(-fYaw, vDirection);
    TFLOAT fPitch = s_aFrames[0].GetAngle(vDirection);

    TFLOAT fTurn = fPitch - *a_pfPitch;
    while (fTurn > lbl_801984C8)
        fTurn -= lbl_801984D0;
    while (fTurn < -lbl_801984C8)
        fTurn += lbl_801984D0;
    if (!(TMath::Abs(fTurn) >= fMaxTurn))
        *a_pfPitch = fPitch;
    else
        *a_pfPitch += fMaxTurn * TMath::Sign(fTurn);

    fTurn = fYaw - *a_pfYaw;
    while (fTurn > lbl_801984C8)
        fTurn -= lbl_801984D0;
    while (fTurn < -lbl_801984C8)
        fTurn += lbl_801984D0;
    if (!(TMath::Abs(fTurn) >= fMaxTurn))
        *a_pfYaw = fYaw;
    else
        *a_pfYaw += fMaxTurn * TMath::Sign(fTurn);

    TVector4 vForward(0.0f, 0.0f, 1.0f, 1.0f);
    s_aFrames[0].Rotate(*a_pfPitch, vForward);
    s_aFrames[1].Rotate(*a_pfYaw, vForward);
    a_rVelocity.Add(vForward * a_fAcceleration * a_fDeltaTime);
    a_rVelocity.ClampLength(a_fMaxSpeed);
    if (!(a_rTarget.y >= a_rPos.y) && !(a_rVelocity.y <= 0.0f))
        a_rVelocity.y = 0.0f;
}

TUnk7F16DD94::TUnk7F16DD94(const TVector4 &a_rAxis)
{
    TVector4 vAxis = a_rAxis;
    vAxis.Normalise();
    // The world axis least like a_rAxis.
    TINT iSmallest = TMath::Abs(a_rAxis.y) < TMath::Abs(a_rAxis.x);
    if (!(TMath::Abs(a_rAxis.z) >= TMath::Abs((&a_rAxis.x)[iSmallest])))
        iSmallest = 2;
    static TVector4 s_aAxes[3] = {
        TVector4(1.0f, 0.0f, 0.0f, 1.0f),
        TVector4(0.0f, 1.0f, 0.0f, 1.0f),
        TVector4(0.0f, 0.0f, 1.0f, 1.0f),
    };
    TVector4 vSide;
    vSide.CrossProduct(vAxis, s_aAxes[iSmallest]);
    vSide.Normalise();
    TVector4 vUp;
    vUp.CrossProduct(vAxis, vSide);
    vSide.w = 0.0f;
    vUp.w = 0.0f;
    vAxis.w = 0.0f;
    m_vSide = vSide;
    m_vUp = vUp;
    m_vAxis = vAxis;
    m_vOrigin = TVector4(0.0f, 0.0f, 0.0f, 1.0f);
}

TFLOAT TUnk7F16DD94::GetAngle(const TVector4 &a_rVec) const
{
    TFLOAT fX = m_vSide.Unk7F299154(a_rVec);
    return Unk7F3115AC(m_vUp.Unk7F299154(a_rVec), fX);
}

void TUnk7F16DD94::Rotate(TFLOAT a_fAngle, TVector4 &a_rVec) const
{
    TVector4 vAxis = m_vAxis;
    vAxis.w = 1.0f;
    a_rVec = TVector4::Unk7F299680(a_rVec, vAxis, a_fAngle);
}
