// Unit 0x7F15D79C-0x7F15DC10: ABarrier (include/game/ABarrier.h).

#include <new>
#include "game/ABarrier.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(ABarrier, ANTWorldEntity, 0x10000, 16);

ABarrier::ABarrier()
{
    m_pUnk20 = new ACollisionObject(this, 0);
}

ABarrier::~ABarrier()
{
    delete m_pUnk20;
}

void ABarrier::Unk7F0828CC(AEntityParams *a_pProperties)
{
    TVector4 oVec;
    a_pProperties->Unk7F069EB8(oVec, "AABBDimensions");
    TVector4 *pVec = &oVec;
    pVec->Multiply(0.5f);
    Unk7F082B04(*pVec);

    m_pUnk20->m_vUnk20 = *pVec;

    TUnk7F0699C0 *pMask = a_pProperties->Unk7F0699C0("CollisionMask");
    if (pMask) {
        TINT iMask = 0;
        if (pMask->m_iUnk08 == 7) {
            const char **pArr = pMask->m_pUnk10;
            for (TINT i = 0; i < pMask->m_iUnk0C; i++)
                iMask |= Unk7F0626F4(pArr[i]);
        } else {
            iMask = Unk7F0626F4((const char *)pMask->m_pUnk10);
        }
        m_pUnk20->m_iUnk38 = iMask;
    } else {
        m_pUnk20->m_iUnk38 = lbl_80197CF8;
    }
}

// Stand-in: the -1.0f in the original's .rodata, after slot 34's 0.5f and
// before the vtables, belongs to a member the original linker removed.
TSTRIPPED TFLOAT ABarrier::UnkStripped2()
{
    return -1.0f;
}

void ABarrier::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::Unk7F083FF4(a_rcTransform);
    TVector4 oVec = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVec;
}

void ABarrier::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::Unk7F084118(a_rcPosition);
    TVector4 oVec = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = oVec;
}
