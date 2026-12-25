// Unit 0x7F153978-0x7F1541D4: APropTrigger, a trigger volume for a set of
// classes read from its "CanTrigger" property (include/game/APropTrigger.h).

#include <new>
// TRenderName.h and TTextureFactory.h's strings follow "bad_alloc" here.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APropTrigger.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"
#include "game/ASSeqController.h"
#include "game/ANTCharEntity.h"

extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(APropTrigger, ANTWorldEntity, 0x10000, 16);

APropTrigger::APropTrigger()
    : m_iHasFired(0)
    , m_bTriggerOnce(TFALSE)
    , m_oClasses(&g_oGlobalAllocator, 8, 8)
{
    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), 0);
    SetMatrix(TMatrix44::IDENTITY);
}

APropTrigger::~APropTrigger()
{
    delete m_pCollision;
}

void APropTrigger::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 *pTranslation = &m_vTranslation;

    ANTWorldEntity::SetMatrix(a_rcTransform);

    TVector4 oPos = *pTranslation + (TVector4::VEC_NEGY * GetHalfSize()->y);
    m_pCollision->m_vCentre = oPos;
}

void APropTrigger::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 *pTranslation = &m_vTranslation;

    ANTWorldEntity::SetPosition(a_rcPosition);

    TVector4 oPos = *pTranslation + (TVector4::VEC_NEGY * GetHalfSize()->y);
    m_pCollision->m_vCentre = oPos;
}

void APropTrigger::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pCollision->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

void APropTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    TVector4 oDimensions;
    const char **pName;

    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    a_pProperties->GetValue(oDimensions, "AABBDimensions");
    SetHalfSize(oDimensions);

    AEntityParam *pProperty = a_pProperties->FindParam("CanTrigger");
    if (pProperty != TNULL) {
        if (pProperty->m_iType == 7) {
            pName = pProperty->m_pNames;
            for (TINT i = 0; i < pProperty->m_iCount; ++i) {
                const TClass *pClass = TClass::Find(pName[i], TNULL);
                if (pClass != TNULL)
                    m_oClasses.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pNames, TNULL);
            if (pClass != TNULL)
                m_oClasses.PushBack(pClass);
        }
    }

    a_pProperties->GetIntAsBool(m_bTriggerOnce, "TriggerOnce");
}

void APropTrigger::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);
}

void APropTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() == TTRUE)
        return;
    if (m_bTriggerOnce == TFALSE || (m_bTriggerOnce == TTRUE && m_iHasFired == 0)) {
        if (AcceptsObject(a_rObject)) {
            ATriggerUtil::TriggerAllTargets(this);
            m_iHasFired = 1;
        }
    }
}

TBOOL APropTrigger::AcceptsObject(TObject &a_rObject)
{
    TBOOL bFound = TFALSE;

    if (m_oClasses.IsEmpty()) {
        bFound = TTRUE;
    } else {
        for (TINT i = 0; i < m_oClasses.Size(); i++) {
            // A character also counts when the object at its 0x2B8 is of
            // the class.
            if (!a_rObject.IsExactly(m_oClasses.At(i))) {
                if (!a_rObject.IsA(&ANTCharEntity::ms_oClass))
                    continue;
                ANTCharEntity &rChar = static_cast<ANTCharEntity &>(a_rObject);
                if (rChar.m_iPossessed == 0 ||
                    !reinterpret_cast<ANTCharEntity *>(rChar.m_pPossessor)->IsExactly(m_oClasses.At(i)))
                    continue;
            }
            bFound = TTRUE;
            break;
        }
    }
    return bFound;
}

// The original's linker removed an inline member of this class, leaving its
// -1.0f in .rodata; this stand-in gives that constant.
TSTRIPPED TFLOAT APropTrigger::UnkStrippedMinusOne() { return -1.0f; }
