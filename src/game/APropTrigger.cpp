// Unit 0x7F153978-0x7F1541D4: APropTrigger, a trigger volume for a set of
// classes read from its "CanTrigger" property (include/game/APropTrigger.h).

#include <new>
// TRenderName.h and TTextureFactory.h's strings follow "bad_alloc" here.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/APropTrigger.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195F00.h"
#include "game/ANTCharEntity.h"

extern T2GlobalAllocator lbl_80197624;

TDEFINE_CLASS(APropTrigger, ANTWorldEntity, 0x10000, 16);

APropTrigger::APropTrigger()
    : m_iUnkE0(0)
    , m_bTriggerOnce(TFALSE)
    , m_oClasses(&lbl_80197624, 8, 8)
{
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), 0);
    Unk7F083FF4(TMatrix44::IDENTITY);
}

APropTrigger::~APropTrigger()
{
    delete m_pUnk20;
}

void APropTrigger::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TVector4 *pTranslation = &m_vTranslation;

    ANTWorldEntity::Unk7F083FF4(a_rcTransform);

    TVector4 oPos = *pTranslation + (TVector4::VEC_NEGY * Unk7F084640()->y);
    m_pUnk20->m_vUnk10 = oPos;
}

void APropTrigger::Unk7F084118(const TVector4 &a_rcPosition)
{
    TVector4 *pTranslation = &m_vTranslation;

    ANTWorldEntity::Unk7F084118(a_rcPosition);

    TVector4 oPos = *pTranslation + (TVector4::VEC_NEGY * Unk7F084640()->y);
    m_pUnk20->m_vUnk10 = oPos;
}

void APropTrigger::Unk7F082B04(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

void APropTrigger::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TVector4 oDimensions;
    const char **pName;

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);

    a_pProperties->Unk7F069EB8(oDimensions, "AABBDimensions");
    Unk7F082B04(oDimensions);

    TUnk7F0699C0 *pProperty = a_pProperties->Unk7F0699C0("CanTrigger");
    if (pProperty != TNULL) {
        if (pProperty->m_iUnk08 == 7) {
            pName = pProperty->m_pUnk10;
            for (TINT i = 0; i < pProperty->m_iUnk0C; ++i) {
                const TClass *pClass = TClass::Find(pName[i], TNULL);
                if (pClass != TNULL)
                    m_oClasses.PushBack(pClass);
            }
        } else {
            const TClass *pClass = TClass::Find((const char *)pProperty->m_pUnk10, TNULL);
            if (pClass != TNULL)
                m_oClasses.PushBack(pClass);
        }
    }

    a_pProperties->Unk7F069CC4(m_bTriggerOnce, "TriggerOnce");
}

void APropTrigger::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

void APropTrigger::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() == TTRUE)
        return;
    if (m_bTriggerOnce == TFALSE || (m_bTriggerOnce == TTRUE && m_iUnkE0 == 0)) {
        if (Unk7F153FCC(a_rObject)) {
            TUnk7F13ED24::Unk7F13F230(this);
            m_iUnkE0 = 1;
        }
    }
}

TBOOL APropTrigger::Unk7F153FCC(TObject &a_rObject)
{
    TBOOL bFound = TFALSE;

    if (m_oClasses.IsEmpty()) {
        bFound = TTRUE;
    } else {
        for (TINT i = 0; i < m_oClasses.Size(); i++) {
            // A character also counts when the object at its 0x2B8 is of
            // the class.
            if (!a_rObject.IsExactly(m_oClasses.Data()[i])) {
                if (!a_rObject.IsA(&ANTCharEntity::ms_oClass))
                    continue;
                ANTCharEntity &rChar = static_cast<ANTCharEntity &>(a_rObject);
                if (rChar.m_iUnk2B4 == 0 ||
                    !reinterpret_cast<ANTCharEntity *>(rChar.m_pUnk2B8)->IsExactly(m_oClasses.Data()[i]))
                    continue;
            }
            bFound = TTRUE;
            break;
        }
    }
    return bFound;
}

TBOOL TUnk7F153840Vector::IsEmpty() const
{
    return m_iNumElements == 0;
}

// The original's linker removed an inline member of this class, leaving its
// -1.0f in .rodata; this stand-in gives that constant.
TSTRIPPED TFLOAT APropTrigger::UnkStrippedMinusOne() { return -1.0f; }
