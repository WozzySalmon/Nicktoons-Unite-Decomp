#ifndef GAME_ADAMAGEBARRIER_H
#define GAME_ADAMAGEBARRIER_H

#include "game/ANTWorldEntity.h"
#include "game/AModelInstance.h"
#include "game/ANTCharEntity.h"
#include "game/AEntityHash.h"
#include "toshi/TRef.h"

class AEntityParams;

// A world entity (0xE0 bytes) that reads the "Model" and "AABBDimensions"
// properties, looks up its model in the model manager and keeps a collision
// filter ACollisionObject at 0x20. Slot 43 and fn_7F15E184 switch its enabled
// state at 0xD0; the counted model pointer is at 0xD4. vtdiff.py
// lbl_80086D28 lbl_80054DD8 lists the overrides: slots 1, 11, 12, 14, 32,
// 34, 35 and 43, all keeping the names of ANTWorldEntity's slots.
class ADamageBarrier : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ADamageBarrier();
    virtual ~ADamageBarrier();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime);             // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition);   // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(AEntityParams *a_pProperties);   // slot 34
    virtual void Unk7F084654();                               // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void Unk7F15E184(TINT a_iUnk);
    void Unk7F15E1E4();

    // Stand-in for the empty string the original's .rodata keeps just after
    // "bad_alloc": the function that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    TINT m_iUnkD0;                  // 0xD0: enabled state
    TRef<AModelInstance> m_pModel;  // 0xD4: reference-counted model
    TUINT8 m_aUnkD8[0x8];           // 0xD8..0xDF
};

inline const TCHAR *ADamageBarrier::UnkStripped() { return ""; }

// The entity-search callback used by Unk7F15E1E4. Its vtable is the table at
// 0x80086D10; it skips the barrier itself and accepts character entities.
class TUnk7F15E538 : public AEntityHashCallback {
public:
    TUnk7F15E538(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity; // 0x4
};

inline TBOOL TUnk7F15E538::Unk1(ANTWorldEntity *a_pEntity)
{
    if (m_pEntity == a_pEntity)
        return TFALSE;
    TClass *pClass = &ANTCharEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass))
        return TTRUE;
    return TFALSE;
}

#endif
