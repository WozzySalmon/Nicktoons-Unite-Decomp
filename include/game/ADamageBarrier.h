#ifndef GAME_ADAMAGEBARRIER_H
#define GAME_ADAMAGEBARRIER_H

#include "game/ANTWorldEntity.h"
#include "game/AModelInstance.h"
#include "game/ANTCharEntity.h"
#include "game/AEntityHash.h"
#include "toshi/TRef.h"

class TPString8;
class AEntityParams;

// A world entity (0xE0 bytes) that reads the "Model" and "AABBDimensions"
// properties, looks up its model in the model manager and keeps a collision
// filter ACollisionObject at 0x20. Slot 43 and ADamageBarrier::SetEnabled switch its enabled
// state at 0xD0; the counted model pointer is at 0xD4. vtdiff.py
// _vt.14ADamageBarrier _vt.14ANTWorldEntity lists the overrides: slots 1, 11, 12, 14, 32,
// 34, 35 and 43, all keeping the names of ANTWorldEntity's slots.
class ADamageBarrier : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ADamageBarrier();
    virtual ~ADamageBarrier();

    virtual void Tick(TFLOAT a_fDeltaTime);             // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition);   // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties);   // slot 34
    virtual void PostCreate();                               // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    void SetEnabled(TINT a_iEnabled);
    void TouchEntitiesInside();

    // Stand-in for the empty string the original's .rodata keeps just after
    // "bad_alloc": the function that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    TINT m_iEnabled;                  // 0xD0: enabled state
    TRef<AModelInstance> m_pModel;  // 0xD4: reference-counted model
    TUINT8 m_aUnkD8[0x8];           // 0xD8..0xDF
};

inline const TCHAR *ADamageBarrier::UnkStripped() { return ""; }

// The entity-search callback used by TouchEntitiesInside. Its vtable is the table at
// 0x80086D10; it skips the barrier itself and accepts character entities.
class ABarrierTouchCallback : public AEntityHashCallback {
public:
    ABarrierTouchCallback(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity; // 0x4
};

inline TBOOL ABarrierTouchCallback::Accept(ANTWorldEntity *a_pEntity)
{
    if (m_pEntity == a_pEntity)
        return TFALSE;
    TClass *pClass = &ANTCharEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass))
        return TTRUE;
    return TFALSE;
}

#endif
