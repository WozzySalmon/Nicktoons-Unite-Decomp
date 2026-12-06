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
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"


TDEFINE_CLASS(APropPlatform, AWorldPropAnimated, 0x10000, 16);

APropPlatform::APropPlatform()
    : AWorldPropAnimated(), m_oEntries(&lbl_80197624, 0x20, 0x20)
{
    m_iUnk170 = 0;
    m_iUnk174 = 1;
    m_iUnk178 = 0;
    m_vUnk180 = TVector4::VEC_ZERO;
    m_fUnk190 = 1.0f;
    m_iUnk194 = 0;
    m_iUnk198 = 0;
    m_vUnk1A0 = TVector4::VEC_ZERO;
    m_oUnk1B0 = TVector4::VEC_ZERO;
    m_oUnk1C0 = TVector4::VEC_ZERO;
    m_iUnk1D0 = 0;
    m_iUnk1D8 = 0;
    m_iUnk1D4 = 0;
    m_iUnk1DC = 0;
    m_vUnk1E0 = TVector4::VEC_ZERO;
    m_iUnk224 = 1;
    m_iUnk22C = 0;
    m_iUnk1F0 = 0;
    m_iUnk1F8 = 0;
    m_iUnk1FC = 0;
    m_iUnk208 = 1;
    m_iUnk20C = 1;
    m_iUnk220 = 0;
    m_iUnk228 = 0;
    m_fUnk21C = 0.0f;
    m_fUnk200 = 0.0f;
    m_fUnk204 = 0.0f;
    m_fUnk210 = 0.0f;
    m_fUnk214 = 0.0f;
    m_fUnk218 = 0.0f;
    m_iSound = -1;
    m_iUnk24C = -1;
    m_fUnk250 = 30.0f;
    m_fUnk254 = 10.0f;
    m_ucUnkB8 |= 0x80;
}

APropPlatform::APropPlatform(const TPString8 &a_rName, TINT a_iUnk)
    : AWorldPropAnimated(a_rName), m_oEntries(&lbl_80197624, 0x20, 0x20)
{
    m_iUnk170 = 0;
    m_iUnk174 = 1;
    m_iUnk178 = 0;
    m_vUnk180 = TVector4::VEC_ZERO;
    m_fUnk190 = 1.0f;
    m_iUnk194 = 0;
    m_iUnk198 = 0;
    m_vUnk1A0 = TVector4::VEC_ZERO;
    m_oUnk1B0 = TVector4::VEC_ZERO;
    m_oUnk1C0 = TVector4::VEC_ZERO;
    m_iUnk1D0 = 0;
    m_iUnk1D8 = 0;
    m_iUnk1D4 = 0;
    m_iUnk1DC = 0;
    m_vUnk1E0 = TVector4::VEC_ZERO;
    m_iUnk224 = 1;
    m_iUnk22C = 0;
    m_iUnk1F0 = 0;
    m_iUnk1F8 = 0;
    m_iUnk1FC = 0;
    m_iUnk208 = 1;
    m_iUnk20C = 1;
    m_iUnk220 = 0;
    m_iUnk228 = 0;
    m_fUnk21C = 0.0f;
    m_fUnk200 = 0.0f;
    m_fUnk204 = 0.0f;
    m_fUnk210 = 0.0f;
    m_fUnk214 = 0.0f;
    m_fUnk218 = 0.0f;
    m_iSound = -1;
    m_iUnk24C = -1;
    m_fUnk250 = 30.0f;
    m_fUnk254 = 10.0f;
    m_ucUnkB8 |= 0x80;

    if (a_iUnk == 1) {
        m_pUnk20 = new TUnk7F068444(this, -1);

        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        TUnk7F067434 *pSet = (TUnk7F067434 *)oModel->m_pUnk18->m_iUnk44;
        if (oModel) {
            oModel->Unk7F05C808();
            if (pSet)
                m_pUnk20->m_pList->Unk7F067E24(pSet, TNULL);
        }

        m_pUnk20->m_pList = new TUnk7F067DE0();
        Unk7F08461C(1);
        Unk7F082720();
    }
}

APropPlatform::~APropPlatform()
{
    Unk7F1505C4();
    m_oEntries.Clear();
}

void APropPlatform::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TVector4 vDimensions;
    a_pProperties->Unk7F069EB8(vDimensions, "AABBDimensions");
    Unk7F084794();

    TUnk7F0699C0 *pPath = a_pProperties->Unk7F0699C0("Path");
    if (pPath != TNULL && pPath->m_iUnk08 == 7) {
        for (TINT i = 0; i < pPath->m_iUnk0C; i++) {
            const TFLOAT *p = (const TFLOAT *)pPath->m_pUnk10[i];
            TUnk7F14E150 oEntry;
            oEntry.m_i00 = i;
            oEntry.m_oUnk10 = TVector4(p[0], p[1], p[2], 1.0f);
            oEntry.m_af20[0] = p[3];
            oEntry.m_af20[1] = p[4];
            oEntry.m_af20[2] = fabs(p[5]) > 1.1920928955078125e-07f ? 0.3f : p[5];
            oEntry.m_af20[3] = (p[4] < 0.0f || p[4] > p[6]) ? p[4] - 0.1f : p[4];
            oEntry.m_af20[4] = p[6];
            m_oEntries.PushBack(oEntry);
        }
    }

    for (TINT i = 1; i < m_oEntries.Unk7F0D5074() - 1; i++) {
        TVector4 vBack, vForward;
        TUnk7F14E150 *pEntries = m_oEntries.m_pEntries;
        vBack = pEntries[i - 1].m_oUnk10.m_oPos - pEntries[i].m_oUnk10.m_oPos;
        vBack.Normalise();
        vForward = pEntries[i + 1].m_oUnk10.m_oPos - pEntries[i].m_oUnk10.m_oPos;
        vForward.Normalise();
        pEntries[i].m_af20[4] = Unk7F28FEA4(vBack, vForward);
    }

    TBOOL bValue;
    a_pProperties->Unk7F069CC4(bValue, "Loop");
    m_iUnk174 = bValue;
    a_pProperties->Unk7F069CC4(bValue, "Snap");
    m_iUnk178 = bValue;
    const char *pMode;
    a_pProperties->Unk7F069ED8(pMode, "TriggerBy");
    m_iUnk1D0 = Unk7F14F178(pMode);
    if (m_iUnk1D0 == 0)
        m_iUnk170 = 1;
    a_pProperties->Unk7F069CC4(bValue, "TriggerOnce");
    m_iUnk208 = bValue;
    TINT iSound = -1;
    a_pProperties->Unk7F069AA8(iSound, "PlatformSound");
    m_iUnk24C = iSound;
    a_pProperties->Unk7F069C10(m_fUnk254, "MinSoundDistance");
    a_pProperties->Unk7F069C10(m_fUnk250, "MaxSoundDistance");

    if (m_ucUnkB8 & 2) {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        if (oModel)
            oModel->Unk7F05C808();
    }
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

    if (m_iUnk170 != 1)
        return;

    if (m_oEntries.Unk7F0D5074() <= 1)
        return;

    TVector4 *pUnk1B0 = &m_oUnk1B0;
    TVector4 *pUnk1C0 = &m_oUnk1C0;

    if (m_iUnk1F8 == 0) {
        pUnk1B0 = &m_oUnk1B0;
        pUnk1C0 = &m_oUnk1C0;
        if (m_iUnk198 == 0) {
            if (m_iUnk20C == 0 && m_iUnk194 == 0 && m_iUnk178 == 0) {
                Unk7F150928();
            }
            if (m_iUnk194 < m_oEntries.Unk7F0D5074() - 1) {
                TUnk7F14E150 *pEntry = &m_oEntries.m_pEntries[m_iUnk194];
                m_oUnk1B0 = pEntry->m_oUnk10.m_oPos;
                m_iUnk194++;
                TUnk7F14E150 *pNext = &m_oEntries.m_pEntries[m_iUnk194];
                m_oUnk1C0 = pNext->m_oUnk10.m_oPos;
                m_vUnk180 = m_oUnk1B0;
                m_vUnk1E0 = m_oUnk1C0;
                Unk7F15000C(m_oUnk1C0, m_oUnk1B0, &m_vUnk1E0, a_fDeltaTime);
            } else {
                m_iUnk20C = 0;
                if (m_iUnk174 == 1 && m_iUnk178 == 1) {
                    Unk7F150928();
                    Unk7F084608();
                    m_iUnk194 = 0;
                    TUnk7F14E150 *pEntry = &m_oEntries.m_pEntries[0];
                    m_oUnk1B0 = pEntry->m_oUnk10.m_oPos;
                    m_iUnk194++;
                    TUnk7F14E150 *pNext = &m_oEntries.m_pEntries[m_iUnk194];
                    m_oUnk1C0 = pNext->m_oUnk10.m_oPos;
                    m_vUnk180 = m_oUnk1B0;
                    m_vUnk1E0 = m_oUnk1C0;
                    Unk7F15000C(m_oUnk1C0, m_oUnk1B0, &m_vUnk1E0, a_fDeltaTime);
                } else {
                    TUnk7F14E150 *pEntry = &m_oEntries.m_pEntries[m_iUnk194];
                    m_oUnk1B0 = pEntry->m_oUnk10.m_oPos;
                    m_oUnk1C0 = m_vUnk1A0;
                    m_vUnk180 = m_oUnk1B0;
                    m_vUnk1E0 = m_oUnk1C0;
                    Unk7F15000C(m_oUnk1C0, m_oUnk1B0, &m_vUnk1E0, a_fDeltaTime);
                }
            }
        } else {
            pUnk1B0 = &m_oUnk1B0;
            pUnk1C0 = &m_oUnk1C0;
            if (m_iUnk198 == 2) {
                m_oUnk1B0 = m_vTranslation;
                m_iUnk194--;
                TUnk7F14E150 *pEntry = &m_oEntries.m_pEntries[m_iUnk194];
                m_oUnk1C0 = pEntry->m_oUnk10.m_oPos;
                m_vUnk180 = m_oUnk1B0;
                m_vUnk1E0 = m_oUnk1C0;
                Unk7F15092C(TNULL);
                Unk7F14FE8C();
            }
            if (m_iUnk198 == 0) {
                if (m_iUnk194 > 0) {
                    TUnk7F14E150 *pEntry = &m_oEntries.m_pEntries[m_iUnk194];
                    m_oUnk1B0 = pEntry->m_oUnk10.m_oPos;
                    m_iUnk194--;
                    TUnk7F14E150 *pNext = &m_oEntries.m_pEntries[m_iUnk194];
                    m_oUnk1C0 = pNext->m_oUnk10.m_oPos;
                    m_vUnk180 = m_oUnk1B0;
                    m_vUnk1E0 = m_oUnk1C0;
                    Unk7F15000C(m_oUnk1C0, m_oUnk1B0, &m_vUnk1E0, a_fDeltaTime);
                } else {
                    m_iUnk1F8 = 0;
                    m_iUnk170 = 0;
                    Unk7F14FE8C();
                    Unk7F1505C4();
                }
            }
        }
    }

    Unk7F14F90C(m_oUnk1C0, m_oUnk1B0, a_fDeltaTime);

    TUnk7F14E150 oEntry = m_oEntries.m_pEntries[m_iUnk194];
    Unk7F14FDE4(oEntry, a_fDeltaTime);
    if (m_iUnk224 == 0) {
        TUnk7F14E150 oEntry2 = m_oEntries.m_pEntries[m_iUnk194];
        Unk7F14FC98(oEntry2, a_fDeltaTime);
    }

    if (m_iUnk24C != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D92C(m_iUnk24C, m_vTranslation, 0.0f);
    }
}

void APropPlatform::Unk7F14F90C(TUnk7F15000C a_oPos1, TUnk7F15000C a_oPos2,
                                TFLOAT a_fDeltaTime)
{
    const TVector4 &a_rcFrom = a_oPos1;
    const TVector4 &a_rcTo = a_oPos2;
    TFLOAT a_fUnk = a_fDeltaTime;
    if (a_rcFrom.IsEqual(a_rcTo) || m_vTranslation.IsEqual(a_rcTo)) {
        Unk7F1505C4();
        return;
    }
    if (Unk7F150660())
        Unk7F150608();
    else
        Unk7F1505C4();

    m_iUnk198 = 1;
    m_vUnk1E0 = a_rcTo - a_rcFrom;

    TVector4 vDirection = m_vUnk1E0 * a_fUnk;
    Unk7F14FEEC(m_vUnk180, m_oUnk1C0, &vDirection, a_fDeltaTime);
    TINT iResult = 0;
    TVector4 vNormal = m_vUnk1E0;
    TFLOAT fMagnitude = vNormal.Magnitude();
    vNormal.Normalise();
    Unk7F084608();

    Unk7F084608();
    TINT iHitCount = 0;
    TUnk7F068444 *pHit = (TUnk7F068444 *)TUnk801958E8::ms_pSingleton->Unk7F063110(
        vDirection, m_oUnk1C0, vNormal, &fMagnitude, &vDirection, 0.0f, &iHitCount,
        m_pUnk20, 0, 0, 0x27, 0);
    if (pHit != TNULL) {
        TObject &rObject = *pHit->m_pUnk34;
        TClass *pClass = rObject.GetClass();
        if (pClass->IsA(&APropDoor::ms_oClass)) {
            m_iUnk1F0 = 0;
            m_iUnk198 = 2;
            m_iUnk1F8 = 1;
            return;
        }
        if (!pClass->IsA(&ANTCharEntity::ms_oClass) &&
            !pClass->IsA(&AShield::ms_oClass)) {
            m_iUnk22C = 1;
            return;
        }
        if (pClass->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(&rObject);
            pEntity->Unk7F082CE0();
        }
    }
    m_iUnk22C = 0;
    Unk7F084608();
    if (iResult == 1) {
        m_iUnk198 = 3;
        if (m_vTranslation.IsEqual(m_vUnk1A0))
            m_iUnk194 = 0;
    }
}

void APropPlatform::Unk7F14FC98(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime)
{
    TFLOAT fUnk = fabs(m_fUnk218);
    m_iUnk224 = 0;
    if (!(fUnk > 0.0001f) && m_iUnk220 == 1) {
        m_iUnk224 = 1;
        m_iUnk220 = 0;
        m_fUnk21C = 0.0f;
        m_fUnk210 = 0.0f;
        return;
    }
    if (m_iUnk220 == 0) {
        m_fUnk214 = a_oEntry.m_af20[2];
        m_iUnk220 = 1;
        m_fUnk218 = a_oEntry.m_af20[4];
    }
    TMatrix44 oMatrix = Unk7F083F24();
    TFLOAT fStep = (a_fDeltaTime / m_fUnk214) * m_fUnk218;
    if (!(m_fUnk21C + a_fDeltaTime < m_fUnk214)) {
        oMatrix.Unk7F2932B8(m_fUnk218 - m_fUnk210);
        m_iUnk224 = 1;
        m_iUnk220 = 0;
        m_fUnk21C = 0.0f;
        m_fUnk210 = 0.0f;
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

void APropPlatform::Unk7F14FEEC(const TVector4 &a_rVec1, const TVector4 &a_rVec2,
                                TVector4 *a_pOut, TFLOAT a_fStep)
{
    const TVector4 &a_rcFrom = a_rVec1;
    const TVector4 &a_rcTo = a_rVec2;
    TFLOAT a_fUnk = a_fStep;
    if (m_iUnk1F0 != 1) {
        TFLOAT fX = a_rcTo.x - a_rcFrom.x;
        TFLOAT fY = a_rcTo.y - a_rcFrom.y;
        TFLOAT fZ = a_rcTo.z - a_rcFrom.z;
        TFLOAT fMax = fX;
        if (fabs(fY) > fabs(fMax)) fMax = fY;
        if (fabs(fZ) > fabs(fMax)) fMax = fZ;
        m_iUnk1F4 = (TINT)(fabs(fMax) / a_fUnk);
        if (m_iUnk1F4 == 0)
            m_iUnk1F4 = 1;
        m_vUnk180.x = fX / (TFLOAT)m_iUnk1F4;
        m_vUnk180.y = fY / (TFLOAT)m_iUnk1F4;
        m_vUnk180.z = fZ / (TFLOAT)m_iUnk1F4;
        m_iUnk1F0 = 1;
    }
}


TBOOL APropPlatform::Unk7F15000C(TUnk7F15000C a_oMax, TUnk7F15000C a_oMin,
                                 TVector4 *a_pVector, TFLOAT a_fUnk)
{
    TVector4 oAccum;

    if (!(a_pVector->x > -0.001f)) { }
    else if (a_pVector->x < 0.0f) a_pVector->x = -0.001f;
    else if (!(a_pVector->x > 0.001f)) a_pVector->x = 0.001f;
    if (!(a_pVector->y > -0.001f)) { }
    else if (a_pVector->y < 0.0f) a_pVector->y = -0.001f;
    else if (!(a_pVector->y > 0.001f)) a_pVector->y = 0.001f;
    TFLOAT fPlusZ = 0.001f;
    if (!(a_pVector->z > -0.001f)) { }
    else if (a_pVector->z < 0.0f) a_pVector->z = -0.001f;
    else if (!(a_pVector->z > fPlusZ)) a_pVector->z = fPlusZ;

    TFLOAT fMinX = a_oMin.m_oPos.x;
    TFLOAT fMaxX = a_oMax.m_oPos.x;
    TINT iFlagX = 0;
    if (fabs(fMaxX - fMinX) > 0.0001f) {
        m_vUnk180.x += a_pVector->x;
        oAccum.x += a_pVector->x;
        if (!(m_vUnk180.x > fMinX) && fMinX <= fMaxX) {
            m_vUnk180.x = fMinX;
            oAccum.x = 0.0f;
            iFlagX = 1;
        }
    } else {
        iFlagX = 1;
    }
    m_iUnk1D4 = iFlagX;

    TFLOAT fMinY = a_oMin.m_oPos.y;
    TFLOAT fMaxY = a_oMax.m_oPos.y;
    TINT iFlagY = 0;
    if (fabs(fMaxY - fMinY) > 0.0001f) {
        m_vUnk180.y += a_pVector->y;
        oAccum.y += a_pVector->y;
        if (!(m_vUnk180.y > fMinY) && fMinY <= fMaxY) {
            m_vUnk180.y = fMinY;
            oAccum.y = 0.0f;
            iFlagY = 1;
        }
    } else {
        iFlagY = 1;
    }
    m_iUnk1D8 = iFlagY;

    TFLOAT fMinZ = a_oMin.m_oPos.z;
    TFLOAT fMaxZ = a_oMax.m_oPos.z;
    TINT iFlagZ = 0;
    if (fabs(fMaxZ - fMinZ) > 0.0001f) {
        m_vUnk180.z += a_pVector->z;
        oAccum.z += a_pVector->z;
        if (!(m_vUnk180.z > fMinZ) && fMinZ <= fMaxZ) {
            m_vUnk180.z = fMinZ;
            oAccum.z = 0.0f;
            iFlagZ = 1;
        }
    } else {
        iFlagZ = 1;
    }
    m_iUnk1DC = iFlagZ;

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
void TUnk7F15039CGroup::Unk7F15039C()
{
    TINT *p = (TINT *)this;
    p[2] = 0;
    p[0] = 0;
    p[1] = 0;
}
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
    TClass *pClass = a_rObject.GetClass();
    if (pClass->IsA(&APropInteractable::ms_oClass)) {
        APropInteractable *pObject = static_cast<APropInteractable *>(&a_rObject);
        pObject->Unk7F084650(static_cast<void *>(this), 0x6E, &m_vTranslation);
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
    if (m_iUnk198 == 1 && m_iUnk22C == 0) {
        TFLOAT f = a_rcVec.x * m_vUnk1E0.x + a_rcVec.z * m_vUnk1E0.z;
        if (!(f >= 0.0f)) {
            z = m_vUnk1E0.z * 3.0f;
            x = m_vUnk1E0.x * 3.0f;
        }
        if (!(a_rcVec.y < 0.0f)) {
            y = m_vUnk1E0.y;
            x = m_vUnk1E0.x;
            z = m_vUnk1E0.z;
        }
    }
    return TVector4(x, y, z, 1.0f);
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
        TVector4 vDistance = pObject->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION) - m_vTranslation;
        TFLOAT fDistance = fabs(vDistance.Magnitude());
        if (!(fDistance >= m_fUnk254)) {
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
    Grow(1, 0x40);
    TINT iIndex = m_iNumElements;
    TUnk7F14E150 *pElements = (TUnk7F14E150 *)m_poElements;
    TUnk7F14E150 *pElement = &pElements[iIndex];
    if (pElement != TNULL) {
        pElement->m_i00 = a_rEntry.m_i00;
        pElement->m_oUnk10.m_oPos.x = a_rEntry.m_oUnk10.m_oPos.x;
        pElement->m_oUnk10.m_oPos.w = a_rEntry.m_oUnk10.m_oPos.w;
        pElement->m_oUnk10.m_oPos.y = a_rEntry.m_oUnk10.m_oPos.y;
        pElement->m_oUnk10.m_oPos.z = a_rEntry.m_oUnk10.m_oPos.z;
        pElement->m_af20[0] = a_rEntry.m_af20[0];
        pElement->m_af20[1] = a_rEntry.m_af20[1];
        pElement->m_af20[2] = a_rEntry.m_af20[2];
        pElement->m_af20[3] = a_rEntry.m_af20[3];
        pElement->m_af20[4] = a_rEntry.m_af20[4];
    }
    m_iNumElements++;
}

TUnk7F0D5074::~TUnk7F0D5074()
{
    Clear();
    if (m_pAllocator != TNULL)
        Reallocate(0, sizeof(TUnk7F14E150));
    else
        m_poElements = TNULL;
}

