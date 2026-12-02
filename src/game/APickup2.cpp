// Unit 0x7F142168-0x7F142FB4 (was game/Unk7F142168.cpp): APickup2, the
// base of the game's pickups. The functions are in the original's order.

#include <new>
// The original's .rodata has these strings after "bad_alloc", though this
// file's code does not use them.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/APickup2.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195870.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195D14.h"
#include "game/ANickToonsWorldState.h"
#include "game/ACameraCollisionEdge.h"

TDEFINE_CLASS_NORUNTIME(APickup2, AWorldPropStatic, 0x10000, 1);

APickup2::APickup2(TINT a_iUnk160, const TString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk110)
{
    TUnk7F059C10 *pUnk = &m_oUnkD0;
    m_fUnk110 = a_fUnk110;
    m_vUnk120 = TVector4::VEC_ZERO;
    m_vUnk140 = TVector4::VEC_ZERO;
    m_iUnk130 = 0;
    m_iUnk134 = 0;
    m_fUnk168 = 0.0f;
    m_uiUnk15C = -1;
    m_fUnk154 = -1.0f;
    m_iUnk16C = 4;
    m_fUnk150 = 0.0f;
    m_iUnk158 = 0;
    m_pUnk164 = TNULL;
    m_pUnk170 = TNULL;

    TUnk8019599CEntry *pInner = TUnk8019599C::ms_pSingleton->m_pUnk2C;
    TFLOAT fRadius = pInner->m_fUnk04;
    lbl_80195BC0 = fRadius * fRadius;

    m_iUnk160 = a_iUnk160;
    m_pUnk20->m_iUnk38 = 0;
    TUnk80195870::ms_pSingleton->Unk7F059F60(&a_rName, pUnk);

    if (a_iUnk != 0)
        pUnk->m_pUnk2C->Unk7F05C808();
    if (pUnk->m_pUnk2C->Unk7F05C5C4() != TFALSE)
        pUnk->m_pUnk2C->Unk7F05CD80(1);

    AWorldPropStatic::Unk7F083FF4(TMatrix44::IDENTITY);

    TVector4 vColour(0.25f, 0.25f, 0.25f);
    Unk7F082B04(vColour);
    ANTWorldEntityStaticMesh::Unk7F08461C(1);
}

APickup2::~APickup2()
{
}

void APickup2::Unk7F142384()
{
    m_vUnk120 = TVector4::VEC_ZERO;
    m_fUnk168 = 0.0f;
    m_iUnk16C = 4;
    m_iUnk134 = 0;
    m_iUnk130 = 0;
    m_iUnk158 = 0;
    m_pUnk164 = TNULL;
    m_pUnk170 = TNULL;
    m_fUnk150 = 0.0f;
}

void APickup2::Unk7F1423E4()
{
    m_iUnk130 = 1;
}

void APickup2::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069C10(m_fUnk154, "Respawn");
}

void APickup2::Unk7F084654()
{
    Unk7F0840F0(m_vUnk140);
}

void APickup2::Unk7F082B04(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    m_fUnk80 = 2.0f;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
}

void APickup2::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 != 0)
        return;

    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);

    switch (m_iUnk130) {
    case 2:
        Unk7F142A1C(a_fDeltaTime);
        return;
    case 4:
        m_fUnk150 -= a_fDeltaTime;
        if (m_fUnk150 >= 0.0f)
            return;
        Unk7F08461C(1);
        m_iUnk130 = 0;
        Unk7F142F50();
        return;
    default:
        if (m_pUnk164 == TNULL) {
            if ((m_ucUnkB8 & 0x10) != 0) {
                m_pUnk164 = TUnk80195D14::ms_pSingleton->Unk7F1C67D4(
                    m_vTranslation, TTRUE, TTRUE, lbl_80195BC0);
                if (m_pUnk164 != TNULL)
                    m_iUnk16C = m_pUnk164->m_iUnk314;
            }
            return;
        }
        {
            TVector4 *pTranslation = &m_vTranslation;
            TVector4 vDir = m_pUnk164->Unk7F0847A8() - *pTranslation;
            vDir.Normalise();
            TVector4 vScaled = vDir * m_fUnk168;
            TVector4 vStep = vScaled * a_fDeltaTime;
            TFLOAT fDistance = vStep.Magnitude();
            TVector4 vOwn = Unk7F0847A8();
            TVector4 *pBox = Unk7F084640();
            TVector4 vHit;
            if (m_pUnk164->m_pUnk20->Unk7F068608(
                    vOwn, pBox, vDir, &fDistance, vScaled, 0.0f, &vHit, 0x27,
                    0) != 0) {
                Unk7F1427D0();
                return;
            }
            TVector4 vNew;
            vNew.x = pTranslation->x + vStep.x;
            vNew.y = pTranslation->y + vStep.y;
            vNew.z = pTranslation->z + vStep.z;
            Unk7F084118(vNew);
            m_fUnk168 += TUnk8019599C::ms_pSingleton->m_pUnk2C->m_fUnk00 * a_fDeltaTime;
        }
        return;
    }
}

void APickup2::Unk7F1427D0()
{
    APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->Unk7F1C6AEC(m_iUnk16C);
    if (pPlayer != TNULL) {
        Unk7F0836B8(static_cast<TObject &>(*pPlayer), TNULL, TNULL, TNULL);
        if (pPlayer->Unk7F080388() != 0) {
            if (pPlayer->Unk7F084688() == 0)
                return;
        }
    }
    Unk7F1428AC();
}

void APickup2::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::Unk7F084118(a_rcPosition);
}

void APickup2::Unk7F1428AC()
{
    TUnk7F13ED24 *pBase;
    if (m_uiUnk15C == 0xFFFFFFFF)
        Unk7F142E34(1);
    else
        TUnk80195730::ms_pSingleton->Unk7F03CBE8(m_uiUnk15C);

    pBase = static_cast<TUnk7F13ED24 *>(this);
    if (pBase->Unk7F13F218() != TNULL) {
        ANTWorldEntity *pOther = pBase->Unk7F13F218();
        pOther->Unk7F08467C(this, TNULL);
    }

    Unk7F08461C(0);
    if (!(m_fUnk154 <= 0.0f)) {
        Unk7F1423E4();
        m_iUnk130 = 4;
        m_fUnk150 = m_fUnk154;
        m_pUnk164 = TNULL;
        Unk7F084118(m_vUnk140);
    } else {
        Unk7F0823C4(TFALSE);
        Unk7F1423E4();
    }
}

void APickup2::Unk7F1429D8(TUnk801958E8 *a_pUnk, const TVector4 &a_rOffset)
{
    m_pUnk170 = a_pUnk;
    m_iUnk130 = 2;
    TVector4 *pVelocity = &m_vUnk120;
    m_vUnk120.x += a_rOffset.x;
    pVelocity->y += a_rOffset.y;
    pVelocity->z += a_rOffset.z;
}

void APickup2::Unk7F142A1C(TFLOAT a_fDeltaTime)
{
    m_vUnk120.y += a_fDeltaTime * 10.0f;

    TVector4 vScaled;
    vScaled.Multiply(m_vUnk120, a_fDeltaTime);
    TFLOAT fMag = vScaled.Magnitude();
    vScaled.Normalise();

    TVector4 vTarget = m_pUnk164->Unk7F0847A8();
    TVector4 vStart = vTarget + TVector4(0.0f, m_fUnk110, 0.0f);
    TVector4 *pBox = m_pUnk164->Unk7F084640();
    TVector4 vResult;
    TINT iOut;
    if (TUnk801958E8::ms_pSingleton->Unk7F063110(
            vStart, *pBox, vScaled, &fMag, &vResult, 0.0f, &iOut, // The object at 0x170 is not the collision world: its 0x20 is the entity to ignore.
            reinterpret_cast<TUnk7F063540Source *>(m_pUnk170)->m_pUnk20,
            TNULL, 8, -0xB1, 0x27) != TNULL) {
        if (!(m_vUnk120.Magnitude() > 1.5f)) {
            m_vUnk120 = TVector4::VEC_ZERO;
            Unk7F142F50();
            m_iUnk130 = 0;
        } else {
            TVector4 vPush = vScaled;
            vPush.Multiply(2.0f * m_vUnk120.Unk7F299154(vScaled));
            m_vUnk120.x -= vPush.x;
            m_vUnk120.y -= vPush.y;
            m_vUnk120.z -= vPush.z;
            m_vUnk120.Multiply(0.4f);
        }
    }

    TVector4 vNew;
    vNew.Multiply(m_vUnk120, a_fDeltaTime);
    TVector4 vPos = m_vTranslation + vNew;
    Unk7F084118(vPos);
}

TSTRIPPED TFLOAT APickup2::UnkStripped() { return -1.0f; }

void APickup2::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TObject *pObject = &a_rObject;
    if (m_iUnk158 != 0 || m_iUnk130 == 4 || pObject == TNULL)
        return;

    TClass *pCharClass = &ANTCharEntity::ms_oClass;
    if (pObject->GetClass()->IsA(pCharClass) == TFALSE)
        return;

    ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(*pObject);
    ANTWorldEntity *pEntity = &rEntity;
    if (pEntity->Unk7F084688() != 0)
        return;
    if (((ANTCharEntity *)pEntity)->Unk7F080388() == 1) {
        TObject *pThisObject = this;
        pEntity->Unk7F084650(pThisObject, m_iUnk160, TNULL);
        Unk7F1428AC();
    }
}

void APickup2::Unk7F142E34(TINT a_iUnk)
{
    if (a_iUnk == 1)
        m_uiUnk15C = 2;
}

void APickup2::Unk7F142E48(TINT a_iUnk)
{
    if (m_pUnk164 != TNULL)
        Unk7F1427D0();

    TINT iState = m_iUnk130;
    m_iUnk158 = a_iUnk;
    TBOOL bSet = TFALSE;
    if (iState != 4 && iState != 1)
        bSet = TTRUE;
    if (bSet != TFALSE)
        ANTWorldEntityStaticMesh::Unk7F08461C(a_iUnk ^ 1);
}
