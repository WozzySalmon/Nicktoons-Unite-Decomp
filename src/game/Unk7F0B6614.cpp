// Unit 0x7F0B6614-0x7F0BB024: AGndMotorComponent
// (include/game/AGndMotorComponent.h), the ground motor of the characters.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AGndMotorComponent.h"
#include "game/ANTCharEntity.h"
#include "game/AAIBehaviour.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AActorTokenMiniGame.h"
#include "game/AGiantClam.h"
#include "game/APropSeesaw.h"
#include "game/APropBomb.h"
#include "game/APropAnemone.h"
#include "game/APropBubblePlatform.h"
#include "game/APropTrampPlatform.h"
#include "game/APropTramp.h"
#include "game/TUnk7F068444.h"
#include "toshi/TMath.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnkRecordArray.h"
#include "game/TUnk801958E8.h"

// A small float (.sdata2); AAIMoveProbe.cpp names it the same way.
extern const TFLOAT g_fEpsilon __asm__("lbl_801984F0");

// Tuning values in .sdata: how far below the owner slot 14 looks (0.2), and
// the height of its box (0.05).
extern TFLOAT g_fUnk80195AA0 __asm__("lbl_80195AA0");

extern TFLOAT g_fUnk80195AC0 __asm__("lbl_80195AC0");

// The share of the jump's time after which landing ends it (.sdata).
extern TFLOAT g_fUnk80195ABC __asm__("lbl_80195ABC");

// Tuning values of fn_7F0B7290 (.sdata): the speeds below which it stops
// on the ground and on a platform, the time before a player's turn starts
// a skid, and the margin of the slide test.
extern TFLOAT g_fUnk80195AA4 __asm__("lbl_80195AA4");

extern TFLOAT g_fUnk80195AA8 __asm__("lbl_80195AA8");

extern TFLOAT g_fUnk80195AAC __asm__("lbl_80195AAC");

extern TFLOAT g_fUnk80195AB0 __asm__("lbl_80195AB0");

// The speed below which fn_7F0B856C stops on a moving platform (.sdata).
extern TFLOAT g_fUnk80195AB4 __asm__("lbl_80195AB4");

// The shortest step the walk tries (.sdata).
extern TFLOAT g_fUnk80195AB8 __asm__("lbl_80195AB8");

// The steepest ground the filter below accepts (.sdata, set from
// g_fUnk801981D0 by the static initialiser; defined at the end).
extern TFLOAT g_fUnk801973AC __asm__("lbl_801973AC");

// Slot 14's collision callback (vtable lbl_8005BE58): its four polygon
// filters reject the polygons that are too steep to stand on, and it keeps
// the group hit.
class AGndMotorGroundFilter : public TUnk7F1808E0Base {
public:
    AGndMotorGroundFilter(TPString8 *a_pGroup) : m_pGroup(a_pGroup) {}
    virtual TBOOL Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL Unk2(const TVector4 &a_rcNormal);
    virtual TBOOL Unk3(const TVector4 &a_rcNormal);
    virtual TBOOL Unk4(const TVector4 &a_rcNormal);
    virtual void Unk6(const TPString8 &a_rName);

    TPString8 *m_pGroup; // 0x4
};

// fn_7F0B7290's collision callback (vtable lbl_8005BEA0, a function-local
// static): slot 7 ignores everything but the entities whose slot 54
// returns 0.
class AGndMotorEntityFilter : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity);
};

// Whether a character state is one of a set (game/AEntityAnimUnitTest.cpp).
TBOOL Unk7F074A60(TINT a_iState);

// The largest float (.sdata2).
extern const TFLOAT g_fUnk801984EC __asm__("lbl_801984EC");


TDEFINE_CLASS(AGndMotorComponent, AMotorComponent, 0x10000, 16);

// cos 50 degrees: the steepest ground the probes accept (the collision
// callbacks read this copy).
TFLOAT g_fUnk801973AC = g_fUnk801981D0;

AGndMotorComponent::AGndMotorComponent()
    : m_vUnk20(TVector4::VEC_POSX), m_vVelocity(TVector4::VEC_POSX), m_vUnk40(TVector4::VEC_POSX),
      m_vUnk50(TVector4::VEC_POSX), m_fUnk60(0.75f), m_fUnk64(0.0f), m_fUnk70(20.0f), m_fUnk78(1.0f),
      m_pMoveProbe(TNULL), m_iUnk80(0), m_fUnk84(-1.0f), m_pUnk8C(TNULL), m_vUnkA0(TVector4::VEC_ZERO),
      m_fUnkB0(0.0f), m_iUnk100(0), m_fUnk104(1.0f), m_iUnk108(-1), m_iUnk10C(-1), m_fUnk110(0.0f),
      m_vUnk120(TVector4::VEC_ZERO), m_bUnk130(TTRUE), m_bUnk134(TTRUE), m_bUnk138(TTRUE), m_bUnk13C(TTRUE),
      m_bUnk140(TTRUE), m_iUnk144(0), m_fUnk148(0.0f), m_vUnk150(TVector4::VEC_ZERO), m_fUnk160(0.0f),
      m_iUnk164(0), m_iUnk168(0), m_iUnk180(0)
{
    TUnk8019599CInner *pData = TUnk8019599C::ms_pSingleton->m_pUnk30;
    m_fUnk68 = pData->m_fUnk00;
    m_fUnk74 = pData->m_fUnk04;
    m_fUnk6C = pData->m_fUnk08;
}

AGndMotorComponent::~AGndMotorComponent()
{
}

void AGndMotorComponent::Unk6()
{
}

void AGndMotorComponent::Unk7(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_fUnk08 = 0.0f;
    else
        m_fUnk08 = 1.0f / 30.0f;
}

// The three axes fn_7F0B6918 pushes the owner along (extern: the original
// writes the table here, before the function).
extern const TFLOAT s_aafAGndMotorComponentAxes[3][4];
const TFLOAT s_aafAGndMotorComponentAxes[3][4] = {
    { 1.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },
};

void AGndMotorComponent::Unk7F0B6918()
{
    TVector4 vCentre = GetOwner()->Unk7F0847A8();
    // FRAMEGAP: the original's frame has a 16-byte slot here (0x18),
    // between the centre (0x8) and the box (0x28), that no instruction
    // touches. An unused local here matches but is not written (no padding
    // locals); see docs/prodg_notes.md "Frame gaps".
    TVector4 vBox = *GetOwner()->Unk7F084640();
    ANTCharEntity *pOwner = GetOwner();
    TUnk7F068444 *pHit =
        TUnk801958E8::ms_pSingleton->Unk7F062DA0(vCentre, &vBox, pOwner->m_pUnk20, TNULL, 2, pOwner->m_iUnk24, 0x27);
    if (pHit != TNULL && pHit->m_pList == TNULL) {
        TObject &rObject = *pHit->m_pUnk34;
        ANTWorldEntity *pOther = &static_cast<ANTWorldEntity &>(rObject);
        TVector4 vMine = GetOwner()->Unk7F0847A8();
        TVector4 vTheirs = pOther->Unk7F0847A8();
        const TVector4 *pTheirBox = pOther->Unk7F084640();
        TINT iAxis = -1;
        TINT iSign = 0;
        TFLOAT fBest = g_fUnk801984EC;
        for (TINT i = 0; i < 3; i++) {
            TFLOAT fGap = TMath::Abs(vMine.AsArray()[i] + vBox.AsArray()[i] -
                                     (vTheirs.AsArray()[i] - pTheirBox->AsArray()[i]));
            if (!(fGap <= 0.0f) && !(fGap >= fBest)) {
                fBest = fGap;
                iAxis = i;
                iSign = -1;
            }
            fGap = TMath::Abs(vMine.AsArray()[i] - vBox.AsArray()[i] -
                              (vTheirs.AsArray()[i] + pTheirBox->AsArray()[i]));
            if (!(fGap <= 0.0f) && !(fGap >= fBest)) {
                fBest = fGap;
                iAxis = i;
                iSign = 1;
            }
        }
        if (iAxis >= 0) {
            fBest = TMath::Max(fBest, 0.001f);
            TVector4 vPos = GetOwner()->Unk7F0847A8() + *(const TVector4 *)s_aafAGndMotorComponentAxes[iAxis] * fBest * 1.1f * (TFLOAT)iSign;
            const TVector4 *pBox = GetOwner()->Unk7F084640();
            TVector4 vAt = vPos;
            vAt.y += pBox->y;
            if (TUnk801958E8::ms_pSingleton->Unk7F062DA0(vPos, (void *)pBox, GetOwner()->m_pUnk20, TNULL, 0,
                                                          GetOwner()->m_iUnk24, 0x27) == TNULL) {
                GetOwner()->Unk7F084118(vAt);
                m_iUnk108 = -1;
            } else {
                m_iUnk108++;
            }
            if (m_iUnk108 >= 0)
                Unk7F0B6D54(m_iUnk108);
        }
    } else {
        m_iUnk108 = -1;
    }
}

// The 16 directions and the 6 distances fn_7F0B6D54 tries, as plain floats
// (the original's tables are initialised data, with no constructor calls).
extern const TFLOAT s_aafAGndMotorComponentTryDirections[16][4];
const TFLOAT s_aafAGndMotorComponentTryDirections[16][4] __attribute__((aligned(16))) = {
    { -1.0f, 0.0f, 0.0f, 1.0f },   { 0.0f, 0.0f, -1.0f, 1.0f },   { 1.0f, 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 1.0f, 1.0f },    { -1.0f, 0.0f, -1.0f, 1.0f },  { -1.0f, 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, -1.0f, 1.0f },   { 1.0f, 0.0f, 1.0f, 1.0f },    { -1.0f, -1.0f, 0.0f, 1.0f },
    { 0.0f, -1.0f, -1.0f, 1.0f },  { 1.0f, -1.0f, 0.0f, 1.0f },   { 0.0f, -1.0f, 1.0f, 1.0f },
    { -1.0f, -1.0f, -1.0f, 1.0f }, { -1.0f, -1.0f, 1.0f, 1.0f },  { 1.0f, -1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f, 1.0f },
};

extern const TFLOAT s_afAGndMotorComponentTryDistances[6];
const TFLOAT s_afAGndMotorComponentTryDistances[6] = { 0.1f, 0.2f, 0.5f, 1.0f, 2.0f, 4.0f };

void AGndMotorComponent::Unk7F0B6D54(TINT &a_riTry)
{
    TVector4 vTest;
    TVector4 vPos;
    TINT iTry = a_riTry;
    TINT iDistance = TMath::FloorToInt(iTry * (1.0f / 16.0f));
    TINT iDirection = iTry & 15;
    if (iDistance > 5) {
        a_riTry = 0;
        iDistance = 0;
        iDirection = 0;
    }
    const TVector4 *pBox = GetOwner()->Unk7F084640();
    TVector4 vTry = GetOwner()->Unk7F0847A8() + *(const TVector4 *)s_aafAGndMotorComponentTryDirections[iDirection] * s_afAGndMotorComponentTryDistances[iDistance];
    vTest = vTry;
    vPos = vTest;
    vPos.y += pBox->y;
    ANTCharEntity *pOwner = GetOwner();
    if (TUnk801958E8::ms_pSingleton->Unk7F062DA0(vTest, (void *)pBox, pOwner->m_pUnk20, TNULL, 0, pOwner->m_iUnk24, 0x27) == TNULL) {
        GetOwner()->Unk7F084118(vPos);
        a_riTry = -1;
    }
}

void AGndMotorComponent::Unk7F0B6F5C()
{
    if (GetOwner()->Unk7F084624() != 20) {
        TUnkGroundHit oHit;
        if (Unk14(g_fUnk80195AA0, &oHit)) {
            m_fUnk84 = oHit.m_fDistance;
            if ((TUINT)(oHit.m_pHit->m_iUnk3C - 1) <= 1) {
                TVector4 vCentre = GetOwner()->Unk7F0847A8();
                vCentre.y += GetOwner()->Unk7F084640()->y;
                TObject &rObject = *oHit.m_pHit->m_pUnk34;
                ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(rObject);
                pEntity->Unk7F0836B8(*(TObject *)GetOwner(), &vCentre, &oHit.m_vNormal, &oHit.m_strGroup);
                m_pUnk8C = pEntity;
                m_iUnk80 = 2;
            } else {
                m_pUnk8C = TNULL;
                m_iUnk80 = 1;
            }
            m_vUnk90 = oHit.m_vNormal;
            TFLOAT fUp = -oHit.m_vNormal.y;
            if (!(fUp >= 1.0f))
                m_fUnk88 = (1.0f - fUp) / (1.0f - g_fUnk801981D0);
            else
                m_fUnk88 = 0.0f;
        } else {
            m_iUnk80 = 0;
            m_pUnk8C = TNULL;
            m_fUnk84 = -1.0f;
        }
    } else {
        m_iUnk80 = 0;
        m_fUnk84 = -1.0f;
        m_pUnk8C = TNULL;
    }
}

void AGndMotorComponent::Unk7F0B717C(const TVector4 &a_rcPosition)
{
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vOld = pOwner->m_vTranslation;
    pOwner->Unk7F084118(a_rcPosition);
    TVector4 vMove = a_rcPosition - vOld;
    if (!(vMove.MagnitudeSqXZ() <= 0.0f)) {
        m_vUnk50 = vMove;
        m_vUnk50.NormaliseXZ();
    }
}

void AGndMotorComponent::Unk7F0B7290(TFLOAT a_fDeltaTime)
{
    TVector4 vDir = m_vUnk40;
    if (m_bUnk140 == TTRUE) {
        if (!(vDir.NormaliseXZ() <= 0.0f)) {
            m_vUnk150 *= 5.0f;
            m_vUnk150.Add(vDir);
            m_vUnk150 /= 6.0f;
        } else {
            m_vUnk150 *= 0.83f;
            vDir.z = 0.0f;
        }
    }
    m_vUnk40.y = m_fUnk70 * m_fUnk104;
    if (m_bUnk138)
        m_vVelocity.y += m_vUnk40.y * a_fDeltaTime;
    TBOOL bStop = TFALSE;
    TFLOAT fPushSq = m_vUnk40.MagnitudeSqXZ();
    TVector4 vCarry(0.0f, 0.0f, 0.0f, 1.0f);
    if (!(m_vVelocity.y < 0.0f) && !(m_fUnk84 < 0.0f)) {
        if (m_iUnk80 == 1) {
            if (!(m_fUnk84 > m_fUnk88 * g_fUnk801981D0 + g_fUnk80195A9C))
                m_vVelocity.y = 0.0f;
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iUnk10) {
                if ((TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                    bStop = TTRUE;
            } else if (!(fPushSq > g_fUnk80195AA4 * g_fUnk80195AA4)) {
                bStop = TTRUE;
            }
        } else if (m_iUnk80 == 2 && !(m_fUnk84 > m_fUnk88 * g_fUnk801981D0 + g_fUnk80195A9C)) {
            TVector4 vPlatform = m_pUnk8C->Unk7F084834(TVector4::VEC_POSY, this);
            if (!(vPlatform.w >= -0.95f)) {
                m_vVelocity.y += vPlatform.y;
                vPlatform.y = 0.0f;
                if (!(m_vVelocity.y >= 0.001f) && !(m_vVelocity.y <= -0.001f))
                    m_vVelocity.y = 0.0f;
            } else {
                m_vVelocity.y = 0.0f;
            }
            vCarry.Add(vPlatform);
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iUnk10) {
                if ((TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                    bStop = TTRUE;
            } else if (!(fPushSq > g_fUnk80195AA8 * g_fUnk80195AA8)) {
                bStop = TTRUE;
            }
            vCarry.w = 1.0f;
        }
    }
    if (m_bUnk140 == TTRUE) {
        if (GetOwner()->Unk7F080388() && !(m_fUnk148 <= g_fUnk80195AAC) && Unk15() && bStop &&
            GetOwner()->IsA(&APlayerEntity::ms_oClass)) {
            if (Unk7F074A60(GetOwner()->Unk7F084624()) || GetOwner()->Unk7F084624() == 2)
                GetOwner()->Unk7F084810(15, -1.0f);
            m_fUnk148 = 0.0f;
        }
        TVector4 vFacing = m_vUnk150;
        if (vFacing.NormaliseXZ() == 0.0f)
            vFacing.z = 0.0f;
        TFLOAT fTurn = vFacing.x * vDir.x + vFacing.z * vDir.z;
        TFLOAT fAlong = Unk24().x * vFacing.x + Unk24().z * vFacing.z;
        if ((GetOwner()->Unk7F084624() == 1 || GetOwner()->Unk7F084624() == 15) && !(fTurn >= -0.8f) && Unk15() &&
            !(fAlong <= 0.5f) && GetOwner()->Unk7F080388() && GetOwner()->IsA(&APlayerEntity::ms_oClass)) {
            GetOwner()->Unk7F084810(16, -1.0f);
            if (m_vVelocity.MagnitudeSqXZ() == 0.0f)
                m_vVelocity = vFacing * Unk12() * 5.0f;
            m_fUnk148 = 0.0f;
        }
    }
    if (m_bUnk134 && !(fPushSq <= g_fEpsilon)) {
        m_vVelocity.x += m_vUnk40.x * a_fDeltaTime * Unk22();
        m_vVelocity.z += m_vUnk40.z * a_fDeltaTime * Unk22();
        m_vVelocity.ClampLengthXZ(m_fUnk60);
        if (m_bUnk130 && !(m_vVelocity.MagnitudeXZ() <= 0.0f)) {
            m_vUnk20 = m_vVelocity;
            m_vUnk20.NormaliseXZ();
        }
    }
    if (GetOwner()->Unk7F084624() == 15 || GetOwner()->Unk7F084624() == 16) {
        TVector4 vFacing = m_vUnk150;
        if (vFacing.NormaliseXZ() == 0.0f)
            vFacing.z = 0.0f;
        Unk7F0B90F8(a_fDeltaTime, vFacing * -1.0f);
    }
    if (!Unk15() && !(fPushSq >= g_fEpsilon)) {
        TVector4 vBrake = m_vVelocity;
        if (vBrake.NormaliseXZ() == 0.0f)
            vBrake.z = 0.0f;
        vBrake *= -1.0f;
        Unk7F0B90F8(a_fDeltaTime, vBrake);
    } else if ((bStop && m_iUnk180 == 0) || !m_bUnk13C) {
        m_vVelocity.z = 0.0f;
        m_vVelocity.x = 0.0f;
    }
    m_vUnk40 = TVector4::VEC_ZERO;
    TVector4 vPosition;
    TUnkRecordArray oHits;
    TVector4 vMove = vCarry + m_vUnk120;
    if (m_iUnk100 == 0)
        vMove.Add(m_vVelocity);
    else
        vMove.y += m_vVelocity.y;
    if (GetOwner()->Unk7F084624() == 0x88)
        vMove.ClampLengthXZ(m_fUnk60);
    TFLOAT fDistance = -1.0f;
    static AGndMotorEntityFilter s_oFilter;
    TUnk7F068444 *pHit = TUnk801958E8::GetSingleton()->Unk7F062DA0(
        GetOwner()->Unk7F0847A8(), (void *)GetOwner()->Unk7F084640(), GetOwner()->m_pUnk20, &s_oFilter, 2, -0xB1, 0x27);
    if (pHit == TNULL && !(vMove.MagnitudeSqXZ() <= 0.0f)) {
        TVector4 vDirection = vMove;
        TVector4 vNormal;
        fDistance = (vDirection.NormaliseMag() + g_fUnk80195AB0) * a_fDeltaTime;
        TINT iUnk;
        pHit = (TUnk7F068444 *)TUnk801958E8::GetSingleton()->Unk7F063110(
            GetOwner()->Unk7F0847A8(), *GetOwner()->Unk7F084640(), vDirection, &fDistance, &vNormal, 0.0f, &iUnk,
            GetOwner()->m_pUnk20, pHit, 2, -0xB1, 0x27);
    }
    if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1 && pHit->m_pUnk34 != (TObject *)m_pUnk8C) {
        TVector4 vAway = GetOwner()->Unk7F0847A8() - pHit->m_vUnk10;
        vAway.NormaliseXZ();
        TVector4 vPush = Unk7F069704(pHit)->Unk7F084834(vAway, this);
        if (!(vPush.MagnitudeSq() <= 0.0f) &&
            (fDistance < 0.0f || !(fDistance - vPush.Magnitude() * a_fDeltaTime >= vMove.Magnitude() * a_fDeltaTime)) &&
            !(TVector4::DotProduct3(vMove, vPush) > 0.0f)) {
            if (!(vMove.MagnitudeSq() <= 0.0f)) {
                TVector4 vOld = vMove;
                TVector4 vSlide = vPush;
                vSlide.Normalise();
                vPush.Add(vSlide + vOld);
                vPush.y += vMove.y;
            }
            ANTCharEntity *pOwner = GetOwner();
            pOwner->Unk7F0777E4(vPush * a_fDeltaTime, vPosition, TNULL);
            Unk7F0B717C(vPosition);
            m_vVelocity.z = 0.0f;
            m_vVelocity.x = 0.0f;
            return;
        }
    }
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vDone = pOwner->Unk7F0777E4(vMove * a_fDeltaTime, vPosition, &oHits);
    m_iUnk16C = 0;
    if (!(vDone.MagnitudeSq() <= 0.0f)) {
        // The hits are read through a pointer to the first one: the
        // original adds the index offset to it (offset first), where
        // oHits[i] adds it to a copy of the array's address.
        TUnkRecord *pHits = &oHits[0];
        for (TINT i = 0; i < oHits.GetCount(); i++) {
            if ((TUINT)(pHits[i].m_pHit->m_iUnk3C - 1) <= 1) {
                TObject &rObject = *pHits[i].m_pHit->m_pUnk34;
                ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(rObject);
                pEntity->Unk7F0836B8(*(TObject *)GetOwner(), &vPosition, &pHits[i].m_vNormal, &pHits[i].m_strGroup);
                TINT iUnk = GetOwner()->Unk7F07EB70(GetOwner()->Unk7F084624());
                if (iUnk != -1 &&
                    (!pEntity->Unk7F0846BC() ||
                     (pEntity->Unk7F0846BC() && rObject.IsA(&AEnemy::ms_oClass) &&
                      static_cast<ANTCharEntity *>(pEntity)->Unk7F0803B8() == GetOwner()->Unk7F0803B8())))
                    pEntity->Unk7F084650((TObject *)GetOwner(), iUnk, &vPosition);
            }
            TFLOAT fUp = -pHits[i].m_vNormal.y;
            if (!(m_vVelocity.y >= 0.0f) && !(fUp >= 0.0f))
                m_vVelocity.y = 0.0f;
            TUnk7F068444 *pRecordHit = pHits[i].m_pHit;
            if ((pRecordHit->m_iUnk3C == 0 ||
                 ((TUINT)(pRecordHit->m_iUnk3C - 1) <= 1 && pRecordHit->TestUnk38(-1) &&
                  !Unk7F069704(pRecordHit)->IsA(&ANTCharEntity::ms_oClass))) &&
                !(fUp >= g_fUnk801981D0)) {
                m_iUnk16C = 1;
                m_vUnk170 = pHits[i].m_vNormal;
            }
        }
        Unk7F0B717C(vPosition);
        m_vVelocity = vDone / a_fDeltaTime - (vCarry + m_vUnk120);
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::Unk7F0B856C(TFLOAT a_fDeltaTime)
{
    TVector4 vDir = m_vUnk40;
    if (m_bUnk140 == TTRUE) {
        if (!(vDir.NormaliseXZ() <= 0.0f)) {
            m_vUnk150 *= 5.0f;
            m_vUnk150.Add(vDir);
            m_vUnk150 /= 6.0f;
        } else {
            m_vUnk150 *= 0.83f;
            vDir.z = 0.0f;
        }
    }
    m_vUnk40.y = m_fUnk70 * m_fUnk104;
    if (m_bUnk138)
        m_vVelocity.y += m_vUnk40.y * a_fDeltaTime;
    TBOOL bStop = TFALSE;
    TFLOAT fPushSq = m_vUnk40.MagnitudeSqXZ();
    TVector4 vCarry(0.0f, 0.0f, 0.0f, 1.0f);
    if (!(m_vVelocity.y < 0.0f) && !(m_fUnk84 < 0.0f)) {
        if (m_iUnk80 == 1) {
            if (!(m_fUnk84 > m_fUnk88 * g_fUnk801981D0 + g_fUnk80195A9C))
                m_vVelocity.y = 0.0f;
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iUnk10 && (TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                bStop = TTRUE;
        } else if (m_iUnk80 == 2 && !(m_fUnk84 > m_fUnk88 * g_fUnk801981D0 + g_fUnk80195A9C)) {
            {
                TVector4 vPlatform = m_pUnk8C->Unk7F084834(m_vVelocity, this);
                vCarry = vPlatform;
            }
            if (!(vCarry.w >= -0.95f)) {
                m_vVelocity.y += vCarry.y;
                vCarry.y = 0.0f;
                vCarry.w = 1.0f;
            } else {
                m_vVelocity.y = 0.0f;
            }
            AAINavigator *pNavigator = GetOwner()->m_oComponents.GetNavigator();
            if (pNavigator->m_iUnk10) {
                if ((TUINT)(pNavigator->GetStateUnk18() - 1) > 1)
                    bStop = TTRUE;
            } else if (!(fPushSq > g_fUnk80195AB4 * g_fUnk80195AB4)) {
                bStop = TTRUE;
            }
            vCarry.w = 1.0f;
        }
    }
    if (m_bUnk134 && !(fPushSq <= g_fEpsilon)) {
        m_vVelocity.x += m_vUnk40.x * a_fDeltaTime * Unk22();
        m_vVelocity.z += m_vUnk40.z * a_fDeltaTime * Unk22();
        m_vVelocity.ClampLengthXZ(m_fUnk60);
        if (m_bUnk130 && !(m_vVelocity.MagnitudeXZ() <= 0.0f)) {
            m_vUnk20 = m_vVelocity;
            m_vUnk20.NormaliseXZ();
        }
    }
    if (bStop) {
        m_vVelocity.z = 0.0f;
        m_vVelocity.x = 0.0f;
    }
    m_vUnk40 = TVector4::VEC_ZERO;
    TVector4 vPosition;
    TUnkRecordArray oHits;
    TVector4 vMove = vCarry + m_vUnk120;
    if (m_iUnk100 == 0)
        vMove.Add(m_vVelocity);
    else
        vMove.y += m_vVelocity.y;
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vDone = pOwner->Unk7F0777E4(vMove * a_fDeltaTime, vPosition, &oHits);
    if (!(vDone.MagnitudeSq() <= 0.0f)) {
        Unk7F0B717C(vPosition);
        m_vVelocity = vDone / a_fDeltaTime - (vCarry + m_vUnk120);
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::Unk7F0B8BC0(TFLOAT a_fDeltaTime)
{
    TUnkRecordArray oHits;
    TVector4 vPosition;
    ANTCharEntity *pOwner = GetOwner();
    TVector4 vMove = pOwner->Unk7F0777E4(m_vVelocity * a_fDeltaTime, vPosition, &oHits);
    if (!(vMove.MagnitudeSq() <= 0.0f)) {
        for (TINT i = 0; i < oHits.GetCount(); i++) {
            if ((TUINT)(oHits[i].m_pHit->m_iUnk3C - 1) <= 1) {
                TObject &rObject = *oHits[i].m_pHit->m_pUnk34;
                ANTWorldEntity *pEntity = &static_cast<ANTWorldEntity &>(rObject);
                pEntity->Unk7F0836B8(*(TObject *)GetOwner(), &vPosition, &oHits[i].m_vNormal, &oHits[i].m_strGroup);
                TINT iUnk = GetOwner()->Unk7F07EB70(GetOwner()->Unk7F084624());
                if (iUnk != -1)
                    pEntity->Unk7F084650((TObject *)GetOwner(), iUnk, &vPosition);
            }
            TFLOAT fUp = -oHits[i].m_vNormal.y;
            if (!(m_vVelocity.y >= 0.0f) && !(fUp >= 0.0f))
                m_vVelocity.y = 0.0f;
        }
        if (m_iUnk100 == 0) {
            Unk7F0B717C(vPosition);
            m_vVelocity = vMove / a_fDeltaTime;
        } else {
            m_vVelocity = TVector4::VEC_ZERO;
        }
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::Unk7F0B8EA0(TFLOAT a_fDeltaTime)
{
    if (GetOwner()->m_oComponents.GetUnk14()->m_iUnk10)
        Unk7F0B856C(a_fDeltaTime);
    else
        Unk7F0B7290(a_fDeltaTime);
}

void AGndMotorComponent::Unk7F0B8EDC(TFLOAT a_fDeltaTime)
{
    TUnk7F1ACC00 *pJump = &m_oJump;
    if (pJump->m_iUnk3C != 0 && pJump->Unk7F1ACF14(a_fDeltaTime)) {
        TVector4 vPos;
        pJump->Unk7F1ACF3C(vPos, 0.0f);
        m_vVelocity = vPos - GetOwner()->m_vTranslation;
        m_vVelocity /= a_fDeltaTime;
        GetOwner()->Unk7F084118(vPos);
    }
}

void AGndMotorComponent::Unk7F0B8FF8(TFLOAT a_fDeltaTime)
{
    if (!GetOwner()->Unk7F080388() || m_iUnk168 != 0) {
        switch (m_iUnk164) {
        case 0:
            Unk7F0B8EA0(a_fDeltaTime);
            break;
        case 1:
            Unk7F0B8EDC(a_fDeltaTime);
            break;
        case 2:
            Unk7F0B8BC0(a_fDeltaTime);
            break;
        }
        m_fUnk160 = 0.0f;
    } else {
        AAIBehaviour *pBehaviour = GetOwner()->m_oComponents.GetUnk14();
        if (pBehaviour != TNULL && pBehaviour->m_iUnk10)
            Unk7F0B856C(a_fDeltaTime);
        else
            Unk7F0B7290(a_fDeltaTime);
    }
}

void AGndMotorComponent::Unk7F0B90F8(TFLOAT a_fDeltaTime, const TVector4 &a_rcDirection)
{
    if (!(m_vVelocity.MagnitudeSqXZ() < g_fEpsilon)) {
        TFLOAT fUnk = Unk21();
        m_vVelocity.Add(a_rcDirection * (fUnk * a_fDeltaTime / (m_vVelocity.MagnitudeXZ() / m_fUnk60)));
        if (!(m_vVelocity.x * a_rcDirection.x <= 0.0f))
            m_vVelocity.x = 0.0f;
        if (!(m_vVelocity.z * a_rcDirection.z <= 0.0f))
            m_vVelocity.z = 0.0f;
    }
}

void AGndMotorComponent::Unk9(TFLOAT a_fDeltaTime)
{
    m_fUnk64 = TMath::Min(m_fUnk64, m_fUnk60);
    if (GetOwner()->m_pUnk20->m_pList == TNULL)
        Unk7F0B6918();
    Unk7F0BAA7C();
    Unk7F0B6F5C();
    Unk7F0B8FF8(a_fDeltaTime);
    m_fUnk64 = TMath::Min(m_fUnk64, m_fUnk60);

    if (!(m_fUnkB0 < 0.0f)) {
        m_fUnkB0 -= a_fDeltaTime;
        if (!(m_fUnkB0 >= 0.0f)) {
            m_fUnkB0 = 0.0f;
            m_vUnkA0 = TVector4::VEC_ZERO;
        }
    }

    ANTCharEntity *pOwner = GetOwner();
    if (!(pOwner->m_vTranslation.y <= 200.0f) && !pOwner->Unk7F084608()) {
        TVector4 vPos = GetOwner()->m_vTranslation;
        vPos.y = -25.0f;
        m_vVelocity.y = 0.0f;
        GetOwner()->Unk7F084118(vPos);
    }

    if (!(m_fUnk110 <= 0.0f)) {
        m_fUnk110 -= a_fDeltaTime;
        if (!(m_fUnk110 > 0.0f))
            m_vUnk120 = TVector4::VEC_ZERO;
    }

    if (!(m_vVelocity.MagnitudeSqXZ() <= 0.0f) && Unk15())
        m_fUnk148 += a_fDeltaTime;
    else
        m_fUnk148 = 0.0f;

    m_fUnk64 = TMath::Min(m_fUnk64, m_fUnk60);
}

void AGndMotorComponent::Unk7F0BB14C(const TVector2 &a_rVec, TFLOAT a_fDeltaTime)
{
    m_vUnk40.x = a_rVec.x;
    m_vUnk40.z = a_rVec.y;
}

void AGndMotorComponent::Unk26()
{
    if (GetOwner()->Unk7F080388() || m_iUnk164 == 0 || (m_iUnk164 == 1 && (m_iUnk164 = 0, TTRUE))) {
        m_vVelocity.x = 0.0f;
        m_vVelocity.z = 0.0f;
        m_fUnk64 = 0.0f;
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
        m_fUnk64 = 0.0f;
    }
}

TINT AGndMotorComponent::Unk7F0B957C(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = a_rcGoal.GetGoal() - GetOwner()->m_vTranslation;
    vToGoal.w = 1.0f;
    TFLOAT fDistance = vToGoal.MagnitudeXZ();
    if (!(fDistance <= g_fEpsilon)) {
        m_vVelocity.x = vToGoal.x / fDistance;
        m_vVelocity.z = vToGoal.z / fDistance;
        vToGoal.Normalise();
        if (!(a_rcGoal.m_vFacing.MagnitudeSqXZ() <= g_fEpsilon)) {
            m_vUnk20 = a_rcGoal.m_vFacing;
        } else {
            m_vUnk20 = m_vVelocity;
            m_vUnk20.NormaliseXZ();
        }
        TBOOL bSpeedUp = TTRUE;
        if (GetOwner()->Unk7F07FABC() && !(GetOwner()->Unk7F07FAB0() <= 0.0f) && !(m_fUnk64 <= 0.0f)) {
            if (!(m_fUnk64 / GetOwner()->Unk7F07FAB0() < fDistance / m_fUnk64)) {
                m_fUnk64 -= GetOwner()->Unk7F07FAB0() * a_fDeltaTime;
                m_fUnk64 = TMath::Max(m_fUnk64, 0.25f);
                bSpeedUp = TFALSE;
            }
        }
        if (bSpeedUp && !(m_fUnk64 >= m_fUnk60)) {
            TFLOAT fStep = GetOwner()->Unk7F07FAA4() * a_fDeltaTime;
            TFLOAT fRoom = m_fUnk60 - m_fUnk64;
            m_fUnk64 += TMath::Min(fStep, fRoom);
        }
        m_vUnk50.x = m_vVelocity.x;
        m_vUnk50.z = m_vVelocity.z;
        m_vUnk50.y = 0.0f;
        m_vVelocity.x *= m_fUnk64;
        m_vVelocity.z *= m_fUnk64;
        if (!(m_fUnk64 * a_fDeltaTime <= fDistance)) {
            TFLOAT fScale = fDistance / (m_fUnk64 * a_fDeltaTime);
            m_vVelocity.x *= fScale;
            m_vVelocity.z *= fScale;
        }
        TFLOAT fStep = m_fUnk64 * a_fDeltaTime;
        TVector4 &rStep = vToGoal;
        rStep.Multiply(TMath::Max(fStep, g_fUnk80195AB8));
        rStep.ClampLength(fDistance);
        TVector4 vStart;
        TVector4 vGoal = TVector4::VEC_ZERO;
        GetOwner()->Unk7F0840F0(vStart);
        vGoal = vStart + rStep;
        // The original then copies vGoal into a stack slot nothing reads
        // (8 instructions; `TVector4 vEnd = vGoal;` would give them, plus the
        // final `li r3,0` kept apart from case 3/4's).
        switch (m_pMoveProbe->CheckGroundMove(vStart, vGoal, GetOwner()->Unk7F0803CC())) {
        case 1:
        case 2:
            if (m_pMoveProbe->m_oObstruction.m_pObject != TNULL) {
                TObject &rObject = *m_pMoveProbe->m_oObstruction.m_pObject->m_pUnk34;
                if (!static_cast<ANTWorldEntity &>(rObject).Unk7F083E80())
                    return 3;
                if (rObject.IsA(&ANTCharEntity::ms_oClass)) {
                    ANTCharEntity *pOwner = GetOwner();
                    TObject &rOther = *m_pMoveProbe->m_oObstruction.m_pObject->m_pUnk34;
                    ANTCharEntity &rChar = static_cast<ANTCharEntity &>(rOther);
                    if (rChar.Unk7F0803B8() != pOwner->Unk7F0803B8())
                        return 3;
                }
            }
            return 2;
        case 0:
            return 1;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            return 3;
        }
        return 0;
    }
    return 3;
}

TINT AGndMotorComponent::Unk7F0B9AEC(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TUnk7F1ACC00 *pJump = &m_oJump;
    if (m_oJump.m_iUnk3C == 0) {
        TVector4 vUnk(0.0f, m_fUnk70 * m_fUnk104, 0.0f, 1.0f);
        const TVector4 &rcPos = GetOwner()->m_vTranslation;
        TVector4 vGoal = a_rcGoal.GetGoal();
        pJump->Unk7F1ACD90(vUnk, rcPos, vGoal, TMath::Min(rcPos.y, vGoal.y) - 1.6f);
        pJump->m_fUnk38 = 0.8f;
        m_vUnk20 = vGoal - GetOwner()->m_vTranslation;
        m_vUnk20.NormaliseXZ();
    } else if (!(pJump->m_fUnk30 <= pJump->m_fUnk34)) {
        pJump->m_iUnk3C = 0;
        m_iUnk80 = 0;
        return 3;
    } else {
        TVector4 vPos;
        pJump->Unk7F1ACF3C(vPos, a_fDeltaTime);
        m_iUnk80 = 0;
        vPos.y -= GetOwner()->Unk7F084640()->y;
        if (TUnk801958E8::ms_pSingleton->Unk7F062DA0(vPos, (void *)GetOwner()->Unk7F084640(), GetOwner()->m_pUnk20,
                                                      TNULL, 2, GetOwner()->m_iUnk24, 0x27) != TNULL) {
            pJump->m_iUnk3C = 0;
            if (pJump->m_fUnk30 <= pJump->m_fUnk34 * g_fUnk80195ABC)
                return 2;
        }
    }
    return 3;
}

TINT AGndMotorComponent::Unk27(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType)
{
    m_iUnk164 = a_eMoveType;
    m_fUnk160 = a_fDeltaTime;
    switch (a_eMoveType) {
    case 0:
        m_oJump.Stop();
        return Unk7F0B957C(a_rcGoal, a_fDeltaTime);
    case 1:
        return Unk7F0B9AEC(a_rcGoal, a_fDeltaTime);
    case 2:
        return Unk7F0BA764(a_rcGoal, a_fDeltaTime);
    }
    return 0;
}

void AGndMotorComponent::Unk8()
{
    m_bUnk134 = TTRUE;
    m_pMoveProbe = GetOwner()->FindComponent<AAIMoveProbe>();
    m_oJump.m_iUnk3C = 0;
    m_vVelocity = TVector4::VEC_ZERO;
    m_vUnk40 = TVector4::VEC_ZERO;
    m_fUnkB0 = 0.0f;
    m_fUnk110 = 0.0f;
    m_vUnk120 = TVector4::VEC_ZERO;
    m_bUnk138 = TTRUE;
    m_bUnk13C = TTRUE;
    m_fUnk148 = 0.0f;
    m_iUnk108 = 0;
    m_iUnk10C = 0;
    m_fUnk64 = 0.0f;
    m_bUnk130 = TTRUE;
    m_iUnk100 = 0;
    m_iUnk164 = 0;
    m_iUnk180 = 0;
    m_fUnk104 = 1.0f;
    Unk7F0B6F5C();
}

void AGndMotorComponent::Unk7F0BB150(TINT a_iUnk)
{
    if (!a_iUnk && !Unk7F0BB158())
        return;
    if (m_iUnk144 != 0 || Unk36())
        return;
    if (m_iUnk80 > 0)
        m_iUnk80 = 0;
    m_vVelocity.y = TMath::Min(m_vVelocity.y, 0.0f);
    Unk13(GetOwner()->m_fUnk15C + GetOwner()->m_fUnk15C * GetOwner()->m_fUnk160);
    if (GetOwner()->Unk7F084624() == 2)
        Unk26();
    TVector4 vJump(0.0f, -8.0f, 0.0f, 1.0f);
    if (!(Unk7F0BB168().MagnitudeSq() <= 0.0f))
        vJump = Unk7F0BB168();
    Unk7F0BB154(vJump, 0.0f, -15.0f);
    GetOwner()->Unk7F084810(0x14, -1.0f);
}

TBOOL AGndMotorComponent::Unk7F0BA184(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity->IsA(&APropTramp::ms_oClass) || a_pEntity->IsA(&APropTrampPlatform::ms_oClass) ||
        a_pEntity->IsA(&APropBubblePlatform::ms_oClass)) {
        if (a_pEntity->IsA(&APropAnemone::ms_oClass))
            return ((APropAnemone *)a_pEntity)->Unk85();
        return TTRUE;
    }
    return TFALSE;
}

TINT AGndMotorComponent::Unk7F0BB158()
{
    if (!Unk15() && m_fUnkB0 <= 0.0f)
        return 0;
    if (m_iUnk80 == 2) {
        if ((m_pUnk8C->IsA(&ANTCharEntity::ms_oClass) && !m_pUnk8C->IsA(&AGiantClam::ms_oClass)) ||
            m_pUnk8C->IsA(&AActorTokenMiniGame::ms_oClass) || Unk7F0BA184(m_pUnk8C) ||
            m_pUnk8C->IsA(&APropBomb::ms_oClass))
            return 0;
        if (m_pUnk8C->IsA(&APropSeesaw::ms_oClass))
            return m_vVelocity.y >= 0.0f;
    }
        switch (GetOwner()->Unk7F084624()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
        case 20:
        case 22:
        case 23:
            return 1;
        }
    return 0;
}

void AGndMotorComponent::Unk7F0BB154(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    if (!(a_fUnk1 <= 0.0f)) {
        m_vUnk120 = a_rVec;
        if (!(m_vVelocity.y + m_vUnk120.y >= a_fUnk2))
            m_vUnk120.y = a_fUnk2 - m_vVelocity.y;
        m_fUnk110 = a_fUnk1;
    } else {
        m_vVelocity.Add(a_rVec);
        if (!(m_vVelocity.y >= a_fUnk2))
            m_vVelocity.y = a_fUnk2;
    }
}

void AGndMotorComponent::Unk7F0BB164(const TVector4 &a_rVec, TFLOAT a_fUnk)
{
    m_vUnkA0 = a_rVec;
    m_fUnkB0 = a_fUnk;
}

TINT AGndMotorComponent::Unk14(TFLOAT a_fDistance, void *a_pResult)
{
    TUnkGroundHit *pResult = (TUnkGroundHit *)a_pResult;
    TFLOAT fDistance = a_fDistance;
    TVector4 vNormal;
    AGndMotorGroundFilter oFilter(pResult != TNULL ? &pResult->m_strGroup : TNULL);
    TVector4 vBox = *GetOwner()->Unk7F084640();
    TVector4 vStart = GetOwner()->Unk7F0847A8();
    vStart.y = vStart.y + vBox.y - g_fUnk80195AC0;
    vBox.y = g_fUnk80195AC0;
    fDistance = a_fDistance;
    TINT iUnk;
    ANTCharEntity *pOwner = GetOwner();
    TUnk7F068444 *pUnk20 = pOwner->m_pUnk20;
    TUnk7F068444 *pHit = (TUnk7F068444 *)TUnk801958E8::ms_pSingleton->Unk7F063110(
        vStart, vBox, TVector4::VEC_POSY, &fDistance, &vNormal, 0.0f, &iUnk, pUnk20, &oFilter, 0,
        pOwner->GetUnk24(), 0x27);
    if (pHit != TNULL) {
        if (pResult != TNULL) {
            pResult->m_pHit = pHit;
            pResult->m_vNormal = vNormal;
            pResult->m_fDistance = TMath::Max(fDistance, 0.0f);
        }
        return vNormal.y <= -g_fUnk801981D0;
    }
    return 0;
}

TINT AGndMotorComponent::Unk7F0BA764(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = a_rcGoal.GetGoal() - GetOwner()->m_vTranslation;
    vToGoal.w = 1.0f;
    TFLOAT fDistance = vToGoal.Magnitude();
    if (!(fDistance <= g_fEpsilon)) {
        TVector4 *pDir = &vToGoal;
        pDir->Divide(fDistance);
        m_vVelocity = *pDir;
        const TVector4 &rcFacing = a_rcGoal.m_vFacing;
        if (!(rcFacing.MagnitudeSqXZ() <= g_fEpsilon)) {
            m_vUnk20 = rcFacing;
            m_vUnk20.NormaliseXZ();
        } else {
            m_vUnk20 = m_vVelocity;
            m_vUnk20.NormaliseXZ();
        }
        TBOOL bSpeedUp = TTRUE;
        if (GetOwner()->Unk7F07FABC() && !(GetOwner()->Unk7F07FAB0() <= 0.0f) && !(m_fUnk64 <= 0.0f)) {
            if (!(m_fUnk64 / GetOwner()->Unk7F07FAB0() < fDistance / m_fUnk64)) {
                bSpeedUp = TFALSE;
                m_fUnk64 -= GetOwner()->Unk7F07FAB0() * a_fDeltaTime;
            }
        }
        if (bSpeedUp && !(m_fUnk64 >= m_fUnk60)) {
            TFLOAT fStep = GetOwner()->Unk7F07FAA4() * a_fDeltaTime;
            TFLOAT fRoom = m_fUnk60 - m_fUnk64;
            m_fUnk64 += TMath::Min(fStep, fRoom);
        }
        m_vUnk50 = m_vVelocity;
        m_vVelocity *= m_fUnk64;
        if (!(m_fUnk64 * a_fDeltaTime <= fDistance))
            m_vVelocity.Multiply(fDistance / (m_fUnk64 * a_fDeltaTime));
    }
    return 3;
}

void AGndMotorComponent::Unk7F0BAA7C()
{
}

inline TBOOL AGndMotorEntityFilter::Unk7(ANTWorldEntity *a_pEntity)
{
    TUnk7F068444 *pHit = (TUnk7F068444 *)a_pEntity;
    TBOOL bIgnore = TFALSE;
    if ((TUINT)(pHit->m_iUnk3C - 1) > 1 || !Unk7F069704(pHit)->Unk7F0846CC())
        bIgnore = TTRUE;
    return bIgnore;
}

inline TUnkRecordArray::~TUnkRecordArray() {}

inline TBOOL AGndMotorGroundFilter::Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y < g_fUnk801973AC;
}

inline TBOOL AGndMotorGroundFilter::Unk2(const TVector4 &a_rcNormal)
{
    return -a_rcNormal.y < g_fUnk801973AC;
}

inline TBOOL AGndMotorGroundFilter::Unk3(const TVector4 &a_rcNormal)
{
    return -a_rcNormal.y < g_fUnk801973AC;
}

inline TBOOL AGndMotorGroundFilter::Unk4(const TVector4 &a_rcNormal)
{
    return -a_rcNormal.y < g_fUnk801973AC;
}

inline void AGndMotorGroundFilter::Unk6(const TPString8 &a_rName)
{
    if (m_pGroup != TNULL)
        *m_pGroup = a_rName;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT Unk7F0B6614_StrippedMinusOne() { return -1.0f; }
