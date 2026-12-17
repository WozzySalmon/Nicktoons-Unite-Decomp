// Unit 0x7F14E698-0x7F1509F8 (was game/Unk7F14E698.cpp): APropPlatform.

#include <new>
#include "toshi/TRenderName.h"
#include "game/APropPlatform.h"
#include "game/APropInteractable.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk80195670.h"
#include "game/TUnk801958E8.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F28FEA4.h"
#include "game/ASoundManager.h"
#include "game/AAnimatableObject.h"
#include "game/APropDoor.h"
#include "game/ANTCharEntity.h"
#include "game/AShield.h"
#include "game/APropTramp.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"


TDEFINE_CLASS(APropPlatform, AWorldPropAnimated, 0x10000, 16);

APropPlatform::APropPlatform()
    : AWorldPropAnimated(),
      m_iUnk170(0), m_iUnk174(1), m_iUnk178(0), m_vUnk180(TVector4::VEC_ZERO),
      m_fUnk190(1.0f), m_iUnk194(0), m_iUnk198(0), m_vUnk1A0(TVector4::VEC_ZERO),
      m_oUnk1B0(TVector4::VEC_ZERO), m_oUnk1C0(TVector4::VEC_ZERO), m_iUnk1D0(0),
      m_vUnk1E0(TVector4::VEC_ZERO), m_iUnk1F0(0), m_iUnk1F8(0), m_iUnk1FC(0),
      m_fUnk200(0.0f), m_fUnk204(0.0f), m_iUnk208(1), m_iUnk20C(1),
      m_fUnk210(0.0f), m_fUnk214(0.0f), m_fUnk218(0.0f), m_fUnk21C(0.0f),
      m_iUnk220(0), m_iUnk224(1), m_iUnk228(0), m_iUnk22C(0),
      m_oEntries(&lbl_80197624, 0x20, 0x20), m_iSound(-1), m_iUnk24C(-1),
      m_fUnk250(30.0f), m_fUnk254(10.0f)
{
    m_ucUnkB8 |= 0x80;
}

APropPlatform::APropPlatform(const TPString8 &a_rName, TINT a_iUnk)
    : AWorldPropAnimated(a_rName),
      m_iUnk170(0), m_iUnk174(1), m_iUnk178(0), m_vUnk180(TVector4::VEC_ZERO),
      m_fUnk190(1.0f), m_iUnk194(0), m_iUnk198(0), m_vUnk1A0(TVector4::VEC_ZERO),
      m_oUnk1B0(TVector4::VEC_ZERO), m_oUnk1C0(TVector4::VEC_ZERO), m_iUnk1D0(0),
      m_vUnk1E0(TVector4::VEC_ZERO), m_iUnk1F0(0), m_iUnk1F8(0), m_iUnk1FC(0),
      m_fUnk200(0.0f), m_fUnk204(0.0f), m_iUnk208(1), m_iUnk20C(1),
      m_fUnk210(0.0f), m_fUnk214(0.0f), m_fUnk218(0.0f), m_fUnk21C(0.0f),
      m_iUnk220(0), m_iUnk224(1), m_iUnk228(0), m_iUnk22C(0),
      m_oEntries(&lbl_80197624, 0x20, 0x20), m_iSound(-1), m_iUnk24C(-1),
      m_fUnk250(30.0f), m_fUnk254(10.0f)
{
    m_ucUnkB8 |= 0x80;

    if (a_iUnk == 1) {
        m_pUnk20 = new TUnk7F068444(this, -1);
        TUnk7F067434 *pSet = m_pAnimD0->GetModelRef()->m_pUnk18->m_pCollision;
        if (pSet) {
            TUnk7F067DE0 *pList = new TUnk7F067DE0();
            pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_pAnimD0->GetModelRef()->m_pUnk04);
            m_pUnk20->m_pList = pList;
        }
        Unk7F08461C(1);
        Unk7F082720();
    }
}

APropPlatform::~APropPlatform()
{
    Unk7F1505C4();
}

extern const TFLOAT g_fEpsilon __asm__("lbl_801984F0");

void APropPlatform::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TVector4 vDimensions;
    a_pProperties->Unk7F069EB8(vDimensions, "AABBDimensions");
    Unk7F082B04(vDimensions);

    TUnk7F0699C0 *pPath = a_pProperties->Unk7F0699C0("Path");
    if (pPath != TNULL && pPath->m_iUnk08 == 7) {
        const TFLOAT *pData = (const TFLOAT *)pPath->m_pUnk10;
        for (TINT i = 0; i < pPath->m_iUnk0C; i += 7) {
            TUnk7F14E150 oEntry;
            oEntry.m_i00 = i;
            TVector4 vPosition;
            vPosition.x = pData[i];
            vPosition.y = pData[i + 1];
            vPosition.z = pData[i + 2];
            vPosition.w = 1.0f;
            oEntry.m_oUnk10.m_oPos = vPosition;
            oEntry.m_af20[0] = pData[i + 3];
            oEntry.m_af20[1] = pData[i + 4];
            oEntry.m_af20[2] = pData[i + 5];
            oEntry.m_af20[3] = pData[i + 6];
            if (!(__builtin_fabsf(oEntry.m_af20[2]) >= g_fEpsilon))
                oEntry.m_af20[2] = 0.3f;
            if (!(oEntry.m_af20[1] <= 0.0f) && !(oEntry.m_af20[1] > oEntry.m_af20[3]))
                oEntry.m_af20[3] = oEntry.m_af20[1] - 0.1f;
            m_oEntries.PushBack(oEntry);
        }
        m_vUnk1A0 = m_oEntries.GetEntries()[0].m_oUnk10.m_oPos;

        for (TINT j = 1; j < m_oEntries.Unk7F0D5074() - 1; j++) {
            TVector4 vBack;
            vBack.Substract(m_oEntries.GetEntries()[j - 1].m_oUnk10.m_oPos, m_oEntries.GetEntries()[j].m_oUnk10.m_oPos);
            vBack.Normalise();
            TVector4 vForward;
            vForward.Substract(m_oEntries.GetEntries()[j].m_oUnk10.m_oPos, m_oEntries.GetEntries()[j + 1].m_oUnk10.m_oPos);
            vForward.Normalise();
            m_oEntries.GetEntries()[j].m_af20[4] = Unk7F28FEA4(vBack, vForward);
        }
    }

    a_pProperties->Unk7F069CC4(m_iUnk174, "Loop");
    a_pProperties->Unk7F069CC4(m_iUnk178, "Snap");
    const char *pMode;
    a_pProperties->Unk7F069ED8(pMode, "TriggerBy");
    m_iUnk1D0 = Unk7F14F178(pMode);
    if (m_iUnk1D0 == 0)
        m_iUnk170 = 1;
    a_pProperties->Unk7F069CC4(m_iUnk208, "TriggerOnce");
    TINT iSound = -1;
    a_pProperties->Unk7F069AA8(iSound, "PlatformSound");
    m_iUnk24C = iSound;
    a_pProperties->Unk7F069C10(m_fUnk254, "MinSoundDistance");
    a_pProperties->Unk7F069C10(m_fUnk250, "MaxSoundDistance");

    if (TestUnkB8(2))
        m_pAnimD0->GetModelRef()->Unk7F05C808();
}

TINT APropPlatform::Unk7F14F178(const char *a_pName)
{
    static const char *s_apNames[] = { "alwaysMove", "trigger", "touch" };
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(s_apNames[i], a_pName, -1) == 0)
            return i;
    }
    return 0;
}

void APropPlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk170 == 1 && m_oEntries.Unk7F0D5074() > 1) {
        if (m_iUnk1F8 == 0) {
            if (m_iUnk198 == 0) {
                if (m_iUnk20C == 0 && m_iUnk194 == 0 && m_iUnk178 == 0)
                    Unk7F1505B0();

                if (m_iUnk194 < m_oEntries.Unk7F0D5074() - 1) {
                    m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                    m_oUnk1C0 = m_oEntries.GetEntries()[++m_iUnk194].m_oUnk10.m_oPos;
                    Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                                m_oEntries.GetEntries()[m_iUnk194 - 1].m_af20[0]);
                } else {
                    m_iUnk20C = 0;
                    if (m_iUnk174 == 1) {
                        if (m_iUnk178 == 1) {
                            Unk7F1505B0();
                            Unk7F084118(m_vUnk1A0);
                            m_iUnk194 = 0;
                            m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                            m_oUnk1C0 = m_oEntries.GetEntries()[++m_iUnk194].m_oUnk10.m_oPos;
                            Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                                        m_oEntries.GetEntries()[m_iUnk194 - 1].m_af20[0]);
                        } else {
                            m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                            m_oUnk1C0 = m_vUnk1A0;
                            Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                                        m_oEntries.GetEntries()[m_iUnk194].m_af20[0]);
                        }
                    }
                }
            }
        } else {
            if (m_iUnk198 == 2) {
                m_oUnk1B0 = m_vTranslation;
                m_oUnk1C0 = m_oEntries.GetEntries()[--m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.GetEntries()[m_iUnk194].m_af20[0]);
                Unk7F14FE8C();
            }
            if (m_iUnk198 == 0) {
                if (m_iUnk194 > 0) {
                    m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                    m_oUnk1C0 = m_oEntries.GetEntries()[--m_iUnk194].m_oUnk10.m_oPos;
                    Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                                m_oEntries.GetEntries()[m_iUnk194 + 1].m_af20[0]);
                } else {
                    m_iUnk170 = m_iUnk198;
                    m_iUnk1F8 = m_iUnk198;
                    Unk7F14FE8C();
                    Unk7F1505C4();
                }
            }
        }

        Unk7F14F90C(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);
        Unk7F14FDE4(m_oEntries.GetEntries()[m_iUnk194], a_fDeltaTime);
        if (m_iUnk224 == 0)
            Unk7F14FC98(m_oEntries.GetEntries()[m_iUnk194], a_fDeltaTime);
    }

    if (m_iSound != -1)
        ASoundManager::ms_pSingleton->Unk7F03D92C(m_iSound, m_vTranslation, 0.0f);
}

void APropPlatform::Unk7F14F90C(TVector4 a_vFrom, TVector4 a_vTo, TFLOAT a_fDeltaTime)
{
    if (a_vFrom.IsEqual(a_vTo) || m_vTranslation.IsEqual(a_vTo)) {
        Unk7F1505C4();
        return;
    }
    if (Unk7F150660() == 1)
        Unk7F150608();
    else
        Unk7F1505C4();

    m_iUnk198 = 1;
    TVector4 vPos = m_vTranslation;
    TBOOL bArrived = Unk7F15000C(a_vFrom, a_vTo, m_vUnk1E0 * a_fDeltaTime, vPos, m_vUnk180);

    TVector4 vDirection = m_vUnk1E0;
    TFLOAT fDistance = m_vUnk1E0.Magnitude();
    vDirection.Normalise();

    TVector4 vHit;
    TINT iHitCount;
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    TUnk7F068444 *pHit = (TUnk7F068444 *)pWorld->Unk7F063110(
        Unk7F0847A8(), *Unk7F084640(), vDirection, &fDistance, &vHit, 0.0f, &iHitCount,
        m_pUnk20, TNULL, 2, -1, 0x27);
    if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1) {
        TObject &rObject = *pHit->m_pUnk34;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (rObject.IsA(&APropDoor::ms_oClass)) {
            m_iUnk198 = 2;
            m_iUnk1F8 = 1;
            m_iUnk1F0 = 0;
            return;
        }
        if (!rObject.IsA(&APropTramp::ms_oClass)) {
            if (rObject.IsA(&ANTCharEntity::ms_oClass)) {
                Unk7F15092C(&rEntity);
            } else if (!rObject.IsA(&AShield::ms_oClass)) {
                m_iUnk22C = 1;
                return;
            }
        }
    }

    m_iUnk22C = 0;
    Unk7F084118(vPos);
    if (bArrived == 1) {
        m_iUnk198 = 3;
        if (m_vTranslation.IsEqual(m_vUnk1A0))
            m_iUnk194 = 0;
    }
}

void APropPlatform::Unk7F14FC98(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime)
{
    TFLOAT fUnk = fabs(m_fUnk218);
    m_iUnk224 = 0;
    if (!(fUnk >= 0.0001f) && m_iUnk220 == 1) {
        m_iUnk224 = 1;
        m_iUnk220 = 0;
        m_fUnk210 = 0.0f;
        m_fUnk21C = 0.0f;
        return;
    }
    if (m_iUnk220 == 0) {
        m_fUnk214 = a_oEntry.m_af20[2];
        m_fUnk218 = a_oEntry.m_af20[4];
        m_iUnk220 = 1;
    }
    TMatrix44 oMatrix = Unk7F083F24();
    TFLOAT fStep = (a_fDeltaTime / m_fUnk214) * m_fUnk218;
    if (!(m_fUnk21C + a_fDeltaTime < m_fUnk214)) {
        oMatrix.Unk7F2932B8(m_fUnk218 - m_fUnk210);
        m_iUnk224 = 1;
        m_iUnk220 = 0;
        m_fUnk210 = 0.0f;
        m_fUnk21C = 0.0f;
    } else {
        oMatrix.Unk7F2932B8(fStep);
        m_fUnk210 += fStep;
        m_fUnk21C += a_fDeltaTime;
    }
    Unk7F083FF4(oMatrix);
}

void APropPlatform::Unk7F14FDE4(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime)
{
    if (m_iUnk198 == 3) {
        TFLOAT fDelay = a_oEntry.m_af20[1];
        if (fDelay == 0.0f) {
            m_iUnk198 = 0;
            m_iUnk224 = 0;
            return;
        }
        if (m_iUnk1FC == 0) {
            m_fUnk200 = fDelay;
            m_fUnk204 = a_oEntry.m_af20[3];
            m_iUnk1FC = 1;
        }
        m_fUnk200 -= a_fDeltaTime;
        if (!(m_fUnk200 > 0.0f)) {
            m_iUnk198 = 0;
            m_iUnk1FC = 0;
            m_iUnk228 = 0;
            return;
        }
        m_fUnk204 -= a_fDeltaTime;
        if (!(m_fUnk204 > 0.0f) && m_iUnk228 == 0) {
            m_iUnk224 = 0;
            m_iUnk228 = 1;
        }
    }
}

void APropPlatform::Unk7F14FE8C()
{
    TUnk7F0D5074 *pVector = &m_oEntries;
    for (TINT i = 0; i < pVector->Unk7F0D5074(); i++) {
        TUnk7F14E150 *pEntry = (TUnk7F14E150 *)(i * 0x40 + (TUINT)pVector->m_pEntries);
        pEntry->m_af20[4] = -pEntry->m_af20[4];
    }
}

void APropPlatform::Unk7F14FEEC(TUnk7F15000C a_oFrom, TUnk7F15000C a_oTo,
                                TVector4 *a_pOut, TFLOAT a_fStep)
{
    if (m_iUnk1F0 != 1) {
        const TVector4 &a_rcFrom = a_oFrom.m_oPos;
        const TVector4 &a_rcTo = a_oTo.m_oPos;
        TFLOAT fX = a_rcTo.x - a_rcFrom.x;
        TFLOAT fY = a_rcTo.y - a_rcFrom.y;
        TFLOAT fMax = fX;
        if (!(TMath::Abs(fY) <= TMath::Abs(fMax)))
            fMax = fY;
        TFLOAT fZ = a_rcTo.z - a_rcFrom.z;
        if (!(TMath::Abs(fZ) <= TMath::Abs(fMax)))
            fMax = fZ;
        m_iUnk1F4 = (TINT)(TMath::Abs(fMax) / a_fStep);
        if (m_iUnk1F4 == 0)
            m_iUnk1F4 = 1;
        a_pOut->x = fX / (TFLOAT)m_iUnk1F4;
        a_pOut->y = fY / (TFLOAT)m_iUnk1F4;
        a_pOut->z = fZ / (TFLOAT)m_iUnk1F4;
        m_iUnk1F0 = 1;
    }
}


// Each step component between -0.001 and 0.001 (but not 0) is pushed out to
// -0.001 or 0.001 first.
TBOOL APropPlatform::Unk7F15000C(TVector4 a_vFrom, TVector4 a_vTo, TVector4 a_vStep,
                                 TVector4 &a_rPos, TVector4 &a_rOffset)
{
    if (!(a_vStep.x <= -0.001f) && a_vStep.x < 0.0f)
        a_vStep.x = -0.001f;
    else if (!(a_vStep.x >= 0.001f) && !(a_vStep.x <= 0.0f))
        a_vStep.x = 0.001f;
    if (!(a_vStep.y <= -0.001f) && a_vStep.y < 0.0f)
        a_vStep.y = -0.001f;
    else if (!(a_vStep.y >= 0.001f) && !(a_vStep.y <= 0.0f))
        a_vStep.y = 0.001f;
    if (!(a_vStep.z <= -0.001f) && a_vStep.z < 0.0f)
        a_vStep.z = -0.001f;
    else if (!(a_vStep.z >= 0.001f) && !(a_vStep.z <= 0.0f))
        a_vStep.z = 0.001f;

    // One difference variable for the three axes (the original keeps the
    // loaded a_vTo component apart from the difference's register).
    TFLOAT fDelta = a_vTo.x - a_vFrom.x;
    if (!(TMath::Abs(fDelta) <= 0.0001f)) {
        a_rPos.x += a_vStep.x;
        a_rOffset.x += a_vStep.x;
        if ((!(a_vTo.x <= a_vFrom.x) && a_rPos.x >= a_vTo.x) ||
            (!(a_vTo.x >= a_vFrom.x) && !(a_rPos.x > a_vTo.x))) {
            a_rPos.x = a_vTo.x;
            a_rOffset.x = 0.0f;
            m_iUnk1D4 = 1;
        }
    } else {
        m_iUnk1D4 = 1;
    }

    fDelta = a_vTo.y - a_vFrom.y;
    if (!(TMath::Abs(fDelta) <= 0.0001f)) {
        a_rPos.y += a_vStep.y;
        a_rOffset.y += a_vStep.y;
        if ((!(a_vTo.y <= a_vFrom.y) && a_rPos.y >= a_vTo.y) ||
            (!(a_vTo.y >= a_vFrom.y) && !(a_rPos.y > a_vTo.y))) {
            a_rPos.y = a_vTo.y;
            a_rOffset.y = 0.0f;
            m_iUnk1D8 = 1;
        }
    } else {
        m_iUnk1D8 = 1;
    }

    fDelta = a_vTo.z - a_vFrom.z;
    if (!(TMath::Abs(fDelta) <= 0.0001f)) {
        a_rPos.z += a_vStep.z;
        a_rOffset.z += a_vStep.z;
        if ((!(a_vTo.z <= a_vFrom.z) && a_rPos.z >= a_vTo.z) ||
            (!(a_vTo.z >= a_vFrom.z) && !(a_rPos.z > a_vTo.z))) {
            a_rPos.z = a_vTo.z;
            a_rOffset.z = 0.0f;
            m_iUnk1DC = 1;
        }
    } else {
        m_iUnk1DC = 1;
    }

    if (m_iUnk1D4 == 1 && m_iUnk1D8 == 1 && m_iUnk1DC == 1) {
        Unk7F150388();
        m_iUnk1F0 = 0;
        m_vUnk1E0 = TVector4::VEC_ZERO;
        return TTRUE;
    }
    return TFALSE;
}

#undef m_iUnk1D4
#undef m_iUnk1D8
#undef m_iUnk1DC
TUnk7F15039CGroup::TUnk7F15039CGroup() : m_iUnk1D4(0), m_iUnk1D8(0), m_iUnk1DC(0) {}
#define m_iUnk1D4 m_oUnk1D4.m_iUnk1D4
#define m_iUnk1D8 m_oUnk1D4.m_iUnk1D8
#define m_iUnk1DC m_oUnk1D4.m_iUnk1DC

void APropPlatform::Unk7F150388()
{
    m_iUnk1D4 = 0;
    m_iUnk1D8 = 0;
    m_iUnk1DC = 0;
}

void APropPlatform::Unk7F082B04(const TVector4 &a_rcColour)
{
    if (m_pUnk20)
        m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

void APropPlatform::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iUnk1D0 == 2)
        m_iUnk170 = 1;
    if (a_rObject.IsA(&APropInteractable::ms_oClass)) {
        APropInteractable *pObject = static_cast<APropInteractable *>(&a_rObject);
        pObject->Unk7F084650(static_cast<TObject *>(this), 0x6E, &m_vTranslation);
    }
}

void APropPlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk1D0 == 1)
        m_iUnk170 = 1;
}

TVector4 APropPlatform::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pUnk)
{
    TFLOAT x = 0.0f;
    TFLOAT y = 0.0f;
    TFLOAT z = 0.0f;
    const TFLOAT fOne = 1.0f;
    if (m_iUnk198 == 1 && m_iUnk22C == 0) {
        TFLOAT f = a_rcVec.x * m_vUnk1E0.x + a_rcVec.z * m_vUnk1E0.z;
        if (!(f <= 0.0f)) {
            z = m_vUnk1E0.z * 3.0f;
            x = m_vUnk1E0.x * 3.0f;
        }
        if (!(a_rcVec.y <= 0.0f)) {
            y = m_vUnk1E0.y;
            x = m_vUnk1E0.x;
            z = m_vUnk1E0.z;
        }
    }
    return TVector4(x, y, z, fOne);
}

void APropPlatform::Unk7F084654()
{
    Unk7F084118(m_oEntries.m_pEntries[0].m_oUnk10.m_oPos);
}

void APropPlatform::Unk7F1505B0()
{
    if (m_iUnk208 == 0)
        m_iUnk170 = 0;
}

void APropPlatform::Unk7F1505C4()
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound);
        m_iSound = -1;
    }
}

void APropPlatform::Unk7F150608()
{
    if (m_iUnk24C != -1 && m_iSound == -1)
        m_iSound = ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk24C, m_vTranslation.AsVector3(), -1.0f);
}

TBOOL APropPlatform::Unk7F150660()
{
    TBOOL bHasSingleton = (TUnk80195670::ms_pSingleton != TNULL);
    if (bHasSingleton == 1) {
        AFreeCamera *pObject = TUnk80195670::ms_pSingleton->GetUnk4();
        TVector4 vDistance = pObject->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION) - GetTranslation();
        TFLOAT fDistance = fabs(vDistance.Magnitude());
        if (!(fDistance <= m_fUnk254)) {
            Unk7F150758(fDistance);
            return TTRUE;
        }
        return (bool)(fDistance <= m_fUnk250);
    }
    return TFALSE;
}

void APropPlatform::Unk7F150758(TFLOAT a_fDistance)
{
    if (!(a_fDistance <= m_fUnk254)) {
        TFLOAT fOne = 1.0f;
        ASoundManager::ms_pSingleton->Unk7F03D2F4(m_iSound,
            fOne - (a_fDistance - m_fUnk254) / (m_fUnk250 - m_fUnk254));
    }
}

void TUnk7F0D5074::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F14E150 *)m_poElements + i)->~TUnk7F14E150();
    m_iNumElements = 0;
}

void TUnk7F0D5074::PushBack(const TUnk7F14E150 &a_rEntry)
{
    Grow(1, sizeof(TUnk7F14E150));
    new (&((TUnk7F14E150 *)m_poElements)[m_iNumElements]) TUnk7F14E150(a_rEntry);
    m_iNumElements++;
}


// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropPlatform_StrippedMinusOne() { return -1.0f; }
