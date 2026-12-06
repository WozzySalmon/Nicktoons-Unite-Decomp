// Unit 0x7F1240DC-0x7F124A04 (will be game/APropBall.cpp): APropBall
// (include/game/APropBall.h), a pickupable ball.

#include <new>
// The original has TRenderName.h's message after its "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropBall.h"
#include "game/ANTCharEntity.h"
#include "game/AMotorComponent.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F021524.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F05EF50.h"

extern TPString8 g_strUnk80196BE4 __asm__("lbl_80196BE4");
extern TUnk80195678 *lbl_80195678 __asm__("_t10TSingleton1Z12TUnk7F02132C.ms_pSingleton");
extern TINT lbl_80197CFC __asm__("lbl_80197CFC");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(APropBall, APropPickupable, 0x10000, 16);

APropBall::APropBall()
    : APropPickupable(1.0f, 0, 1, 0.65f, 0.05f)
{
    TVector4 v(0.2f, 0.2f, 0.2f, 1.0f);
    Unk7F082B04(v);
    Unk7F1246DC(g_strUnk80196BE4);
    Unk7F1244CC();
}

APropBall::~APropBall()
{
    TUnk7F021524 *pD0 = (TUnk7F021524 *)m_pAnimD0;
    if (pD0) {
        lbl_80195678->Unk7F0218E8(pD0);
        m_pAnimD0 = TNULL;
    }
    AModelInstance *pModel258 = m_oRef258;
    TRef<AModelInstance> oEmpty;
    m_oRef258 = oEmpty;
    if (pModel258)
        lbl_801958A0->Unk7F05F410(pModel258);
}

void APropBall::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropPickupable::Unk7F082B5C(a_fDeltaTime);
}

void APropBall::Unk7F1244CC()
{
    if (!m_pUnk20) {
        m_pUnk20 = new TUnk7F068444((ACameraCollisionEdge *)(TObject *)this, lbl_80197CFC);
        TRef<AModelInstance> ref;
        ref = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
        TINT iUnk44 = ref->m_pUnk18->m_iUnk44;
        ref = TNULL;
        if (iUnk44 != 0) {
            TUnk7F067DE0 *pUnk = new TUnk7F067DE0();
            ref = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
            pUnk->Unk7F067E24((TUnk7F067434 *)(TUINT)iUnk44, (TUnk7F0674F8 *)ref->m_pUnk04);
            ref = TNULL;
            m_pUnk20->m_pList = pUnk;
        } else {
            TVector4 *pVec = Unk7F084640();
            TUnk7F068444 *pProbe = m_pUnk20;
            pProbe->m_vUnk20.x = pVec->x;
            pProbe->m_vUnk20.w = pVec->w;
            pProbe->m_vUnk20.y = pVec->y;
            pProbe->m_vUnk20.z = pVec->z;
        }
    }
}

void APropBall::Unk7F1246DC(TPString8 &a_rName)
{
    TUnk80195678 *pTable = lbl_80195678;
    void *pFound = pTable->Unk7F021938(&a_rName);
    if (!pFound) {
        const TString8 *pString = &TPString8::ms_sEmpty;
        if (a_rName.m_pPtr)
            pString = &a_rName.m_pPtr->m_oString;
        m_pAnimD0 = (AAnimatableObject *)pTable->Unk7F021524(pString->m_pBuffer, m_iUnk254, 0);
    } else {
        m_pAnimD0 = (AAnimatableObject *)pTable->Unk7F02149C(pFound, m_iUnk254, 0);
    }
    Unk7F086BE0();
    TRef<AModelInstance> ref;
    ref = ((TUnk7F021524 *)m_pAnimD0)->m_oRef3C;
    ref->Unk7F05C808();
}

void APropBall::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    if (m_pAnimD0)
        m_pAnimD0->Unk7F021188(a_iUnk);
}

void APropBall::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TClass *pOtherClass = &ANTCharEntity::ms_oClass;
    TClass *pClass = a_rObject.GetClass();
    if (pClass->IsA(pOtherClass)) {
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        rEntity.m_oComponents.m_pMotor->Unk17(m_vUnk170);
        m_vUnk170.y = -4.0f;
    }
}

// The original's -4.0f and -1.0f constants before its vtables belong to
// slot 32, which is not implemented here.
void APropBall::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    APropPickupable::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

inline TBOOL APropBall::Unk7F0846A4(ANTWorldEntity *)
{
    return TFALSE;
}
