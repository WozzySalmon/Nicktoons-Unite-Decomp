// Unit 0x7F138780-0x7F139F50: APropStamper (constructor, setup, sound, collision, stamper logic).
#include <new>
#include "game/APropStamper.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195C20.h"
#include "game/APropTransporter.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F2A7624.h"
#include "game/ANamedAnimationSet.h"
#include "game/APlayerEntity.h"
#include "game/ATimmyWeapon.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F17BA28Vector.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TStringManager.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TMatrix44.h"
#include "toshi/TTransformObject.h"

TDEFINE_CLASS(APropStamper, AWorldPropAnimated, 0x10000, 16);

const char *g_aStamperTypeNames[2] = { "constant_stamping", "trigger_stamping" };

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196E58;
extern TPString8 lbl_80196E7C;

extern void Unk7F0A357C(void *a_pEntity, TINT a_iUnk) __asm__("fn_7F0A357C");
extern void Unk7F064734(TUnk801958E8 *a_pWorld, TUnk7F0628F4 *a_pObj, void *a_pQuery, TINT a_iFlags) __asm__("fn_7F064734");

APropStamper::APropStamper()
    : m_oUnk1A0(&lbl_80197624, 8, 8),
      m_oUnk1B8(&lbl_80197624, 8, 8)
{
    m_iUnk174 = 3;
    m_iUnk170 = 0;
    m_fUnk178 = 0.0f;
    m_fUnk17C = 0.0f;
    m_pUnk180 = TNULL;
    m_pUnk184 = TNULL;
    m_vUnk190 = TVector4::VEC_ZERO;

    m_oUnk1D0.Construct();

    m_iUnk200 = -1;
    m_vUnk210 = TVector4::VEC_ZERO;
    m_iUnk228 = -1;
    m_fUnk230 = 0.0f;
    m_fUnk220 = 0.0f;
    m_fUnk22C = 0.0f;
}

APropStamper::~APropStamper()
{
    if (m_pAnimD0) {
        if (m_pUnk180) {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            oRef->Unk7F023B6C(m_pUnk180);
        }
        if (m_pUnk180) {
            delete m_pUnk180;
        }
        if (m_pUnk184) {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            oRef->Unk7F023B6C(m_pUnk184);
        }
        if (m_pUnk184) {
            delete m_pUnk184;
        }
    }

    m_oUnk1A0.Clear();
    m_oUnk1B8.Clear();
    m_oUnk1D0.Unk7F062968(2);
}

void APropStamper::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        AModelInstance *pModel = ref.Get();
        TMatrix44 mat = Unk7F083F24();
        pModel->Unk7F05BBDC(mat);
    }

    if (m_iUnk174 == 0) {
        Unk7F1392E8(a_fDeltaTime);
        Unk7F139444();
    }
    else if (m_iUnk170 != 0) {
        if (m_iUnk170 == 1) {
            Unk7F1392E8(a_fDeltaTime);
            Unk7F139444();
        }
    }

    for (TINT i = 0; i < m_oUnk1B8.Size(); i++) {
        TUnk1B8 *pElement = &m_oUnk1B8[i];
        if (!(pElement->m_fUnk20 <= 0.0f)) {
            pElement->m_fUnk20 -= a_fDeltaTime;
        }
        else if (APropTransporter::Unk7F13A280(pElement->m_pUnk0, &pElement->m_vUnk10) == 1) {
            if (pElement->m_pUnk0->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                Unk7F0A357C(pElement->m_pUnk0, 0);
            }
            T2DynamicVector<TUnk1B8>::Iterator it = m_oUnk1B8.Find(*pElement);
            m_oUnk1B8.Erase(it);
        }
        else {
            pElement->m_fUnk20 = 0.5f;
        }
    }
}

void APropStamper::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TPString8 oStr;
    a_pProperties->Unk7F069F8C(oStr, "StamperType");
    const char *pStr;
    if (oStr.m_pPtr == TNULL) {
        pStr = TPString8::ms_sEmpty.m_pBuffer;
    }
    else {
        pStr = oStr.m_pPtr->m_oString.m_pBuffer;
    }
    m_iUnk174 = Unk7F139284(pStr);

    a_pProperties->Unk7F069C10(m_fUnk178, "StampDelay");

    TINT iSound = -1;
    a_pProperties->Unk7F069AA8(iSound, "StampSound");
    m_iUnk228 = iSound;

    a_pProperties->Unk7F069C10(m_fUnk22C, "StampSoundDelay");

    Unk7F138FF8();

    TVector4 vAABB;
    a_pProperties->Unk7F069EB8(vAABB, "AABBDimensions");
    Unk7F084118(vAABB);

    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        TString8 sBone("stamper_bone", TNULL);
        m_iUnk200 = oRef->Unk7F05C1C0(sBone);
    }

    a_pProperties->Unk7F069EB8(m_vUnk210, "RespawnPoint");
    a_pProperties->Unk7F069E78(m_fUnk220, "RespawnDelay");
    a_pProperties->Unk7F069C10(m_fUnk224, "StampAnimSpeed");
}

void APropStamper::Unk7F138FF8()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oRef(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pSet = oRef.Get();
    }

    m_pUnk180 = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk184 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oUnk;
    oUnk.Initialise();

    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        TUnk7F05BBAC *pUnk = oRef->Unk7F05BBAC();
        if (m_pUnk180->Unk7F02322C(&lbl_80196E58, pUnk, oUnk) == 1) {
            pSet->Unk7F023B34(m_pUnk180);
        }
    }

    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        TUnk7F05BBAC *pUnk = oRef->Unk7F05BBAC();
        if (m_pUnk184->Unk7F02322C(&lbl_80196E7C, pUnk, oUnk) == 1) {
            pSet->Unk7F023B34(m_pUnk184);
        }
    }
}

TINT APropStamper::Unk7F139284(const char *a_pName)
{
    for (TINT i = 0; i < 2; i++) {
        if (TStringManager::String8CompareNoCase(g_aStamperTypeNames[i], a_pName, -1) == 0) {
            return i;
        }
    }
    return 3;
}

void APropStamper::Unk7F1392E8(TFLOAT a_fDeltaTime)
{
    if (m_pUnkCC != TNULL) {
        if (!(m_fUnk230 >= 1.0f)) {
            m_fUnk230 += a_fDeltaTime;
            return;
        }
    }

    TFLOAT fVar = 0.0f;
    TFLOAT fTime = m_fUnk230 + a_fDeltaTime;
    m_fUnk230 = fVar;

    TUnk7F022F6C *pAnim = (TUnk7F022F6C *)m_pAnimD0->m_oUnk18.Unk7F024BC8();
    if (pAnim != TNULL) {
        fVar = pAnim->Unk7F024674() - pAnim->Unk7F02470C();
    }

    if (fVar != 0.0f) {
        return;
    }

    if (!(m_fUnk17C <= 0.0f)) {
        m_fUnk17C -= fTime;
        return;
    }

    m_pAnimD0->PlayAnimation(lbl_80196E7C);
    TUnk7F022F6C *pAnim2 = (TUnk7F022F6C *)m_pAnimD0->m_oUnk18.Unk7F024BC8();
    if (pAnim2 != TNULL) {
        pAnim2->Unk7F0246C8(m_fUnk224);
    }
    m_fUnk17C = m_fUnk178;
    m_oUnk1A0.Clear();
}

void APropStamper::Unk7F08467C(ANTWorldEntity *a_pEntity, void *a_pUnk)
{
    Unk7F139414();
}

void APropStamper::Unk7F139414()
{
    switch (m_iUnk170) {
    case 0:
        m_iUnk170 = 1;
        break;
    case 1:
        m_iUnk170 = 0;
        break;
    }
}

void APropStamper::Unk7F139444()
{
    TMatrix44 sp8;
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref.Get()->Unk7F05C214(m_iUnk200, sp8);
    }

    TMatrix44 sp48;
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref.Get()->m_pUnk04->GetLocalMatrixImp(sp48);
    }

    TMatrix44 sp120;
    sp120.Multiply(sp48, sp8);

    TMatrix44 spE0 = sp120;
    TMatrix44 sp88 = spE0;

    TVector4 spC8;
    spC8.x = sp88.m_f41;
    spC8.y = sp88.m_f42;
    spC8.z = sp88.m_f43;
    spC8.w = sp88.m_f44;
    m_pUnk20->m_vUnk10 = spC8;

    m_oUnk1D0.Unk7F062AB0();

    TVector4 spE8 = *Unk7F084640();
    TVector4 spD8 = m_pUnk20->m_vUnk10;
    spE8.Abs4();

    struct {
        TINT m_iUnk00;
        TUINT8 m_aUnk04[0xC];
        TVector4 m_vUnk10;
        TVector4 m_vUnk20;
        TINT m_iUnk30;
        void *m_pUnk34;
        TINT m_iUnk38;
        void *m_pUnk3C;
        TINT m_iUnk40;
        TINT m_iUnk44;
        TFLOAT m_fUnk48;
        TFLOAT m_fUnk4C;
        TVector4 m_vUnk50;
    } query;

    query.m_iUnk00 = 2;
    query.m_iUnk30 = 0;
    query.m_pUnk34 = (void *)-1;
    query.m_iUnk38 = 0x27;
    query.m_pUnk3C = 0;
    query.m_iUnk40 = 0;
    query.m_iUnk44 = 0;
    query.m_fUnk48 = 0.5f;
    query.m_fUnk4C = 0.5f;
    query.m_vUnk50 = TVector4::VEC_ZERO;
    query.m_vUnk10 = spD8;
    query.m_vUnk20 = spE8;
    query.m_pUnk34 = (void *)m_iUnk24;
    query.m_iUnk30 = 0;
    query.m_pUnk3C = m_pUnk20;

    Unk7F064734(TUnk801958E8::ms_pSingleton, &m_oUnk1D0, &query, 0x27);

    TINT i = 0;
    while (i < m_oUnk1D0.m_oStack18.Unk7F139BF8()) {
        void **pEntry = m_oUnk1D0.m_oStack18.Unk7F139C04(i);
        ANTWorldEntity *pEnt2 = *(ANTWorldEntity **)*(void **)pEntry;
        if (pEnt2) {
            if (((TUINT32)pEnt2->m_iUnk3C - 1) <= 1U) {
                ANTWorldEntity *pKey = (ANTWorldEntity *)((TUINT8 *)pEnt2->m_pUnk34 - 0x18);
                T2DynamicVector<ANTWorldEntity *>::Iterator itEnd = m_oUnk1A0.End();
                T2DynamicVector<ANTWorldEntity *>::Iterator itFind = m_oUnk1A0.Find(pKey);
                if (itEnd == itFind) {
                    m_oUnk1A0.PushBack(pKey);
                    TVector4 vNegY;
                    vNegY.Multiply(TVector4::VEC_NEGY, (*Unk7F084640()).y);
                    TVector4 sp170;
                    sp170.x = m_pUnk20->m_vUnk10.x - vNegY.x;
                    sp170.y = m_pUnk20->m_vUnk10.y - vNegY.y;
                    sp170.z = m_pUnk20->m_vUnk10.z - vNegY.z;
                    sp170.w = m_pUnk20->m_vUnk10.w;
                    pKey->Unk7F0836B8(*static_cast<TObject *>(this), &sp170, TNULL, TNULL);
                }
            }
        }
        i++;
    }
}

void APropStamper::Unk7F082B04(const TVector4 &a_rcColour)
{
    if (m_pUnk20) {
        m_pUnk20->m_vUnk20 = a_rcColour;
    }
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

TINT TUnk7F0628F4::Stack::Unk7F139BF8()
{
    return m_iCount + 1;
}

void **TUnk7F0628F4::Stack::Unk7F139C04(TINT a_iIndex)
{
    return &m_apItems[a_iIndex];
}

// T2DynamicVector specializations for the 0x30-byte TUnk1B8 vector live in this unit.

template <>
void T2DynamicVector<APropStamper::TUnk1B8>::Clear()
{
    if (m_iNumElements > 0) {
        TINT i = m_iNumElements;
        do {
        } while (--i);
    }
    m_iNumElements = 0;
}

template <>
TINT T2DynamicVector<APropStamper::TUnk1B8>::Size() const
{
    return m_iNumElements;
}

template <>
T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::Begin()
{
    return Iterator(0, this);
}

template <>
T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::Find(const APropStamper::TUnk1B8 &a_rValue)
{
    Iterator itEnd = Begin();
    Iterator it = itEnd;
    for (;;) {
        itEnd = End();
        if (it == itEnd)
            break;
        if ((*this)[it.m_iIndex].m_pUnk0 == a_rValue.m_pUnk0)
            return it;
        it.m_iIndex++;
    }
    return End();
}

template <>
T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::Erase(const Iterator &a_rIterator)
{
    TINT iIndex = a_rIterator.m_iIndex;
    APropStamper::TUnk1B8 *pElement = &(*this)[iIndex];
    TUtil::MemMove(pElement, pElement + 1, (m_iNumElements - iIndex - 1) * sizeof(APropStamper::TUnk1B8));
    m_iNumElements--;
    return Iterator(iIndex, this);
}

// T2DynamicVector<ANTWorldEntity*> specializations (declared in TUnk7F17BA28Vector.h).

template <>
void T2DynamicVector<ANTWorldEntity *>::Clear()
{
    if (m_iNumElements > 0) {
        TINT i = m_iNumElements;
        do {
        } while (--i);
    }
    m_iNumElements = 0;
}

template <>
void T2DynamicVector<ANTWorldEntity *>::PushBack(ANTWorldEntity *const &a_rItem)
{
    Grow(1, sizeof(ANTWorldEntity *));
    ANTWorldEntity **pElement = (ANTWorldEntity **)(m_iNumElements * sizeof(ANTWorldEntity *) + (TUINT)m_poElements);
    if (pElement != TNULL)
        *pElement = a_rItem;
    m_iNumElements++;
}

template <>
T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::Begin()
{
    return Iterator(0, this);
}

template <>
T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
T2DynamicVector<ANTWorldEntity *>::Iterator T2DynamicVector<ANTWorldEntity *>::Find(ANTWorldEntity *const &a_rValue)
{
    Iterator itEnd = Begin();
    Iterator it = itEnd;
    for (;;) {
        itEnd = End();
        if (it == itEnd)
            break;
        if ((*this)[it.m_iIndex] == a_rValue)
            return it;
        it.m_iIndex++;
    }
    return End();
}
