// game/Unk7F1D8960.cpp (0x7F1D8960-0x7F1D8D04): the effects manager
// (include/game/TUnk80195D30.h). Its .rodata is only "bad_alloc"; the floor
// marker after it is game/Unk7F1D8D04.cpp.

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80195D30.h"
#include "game/TUnk7F1FFB9C.h"

// The ten effect managers' classes, each with the virtual destructor
// that `delete` calls (its vtable pointer is the last word of the object) and
// the constructor and update function the manager calls. Other units still
// have these as the original's code.
class TUnkFxMgr14 { // lbl_80195DA0
public:
    TUINT8 m_aUnk00[0x14];
    virtual ~TUnkFxMgr14();
};
class TUnkFxMgr204 { // lbl_80195D60
public:
    TUINT8 m_aUnk00[0x204];
    virtual ~TUnkFxMgr204();
};
class TUnkFxMgr48 { // lbl_80195D88
public:
    TUINT8 m_aUnk00[0x48];
    virtual ~TUnkFxMgr48();
};
class TUnkFxMgr1170 { // TUnk7F1D9754 (singleton at 0x80195D48)
public:
    TUINT8 m_aUnk00[0x1170];
    virtual ~TUnkFxMgr1170();
};
class TUnkFxMgr1C { // lbl_80195D40
public:
    TUINT8 m_aUnk00[0x1C];
    virtual ~TUnkFxMgr1C();
};
class TUnkFxMgr288 { // the crystals
public:
    TUINT8 m_aUnk00[0x288];
    virtual ~TUnkFxMgr288();
};
class TUnkFxMgr1210 { // the pickups
public:
    TUINT8 m_aUnk00[0x1210];
    virtual ~TUnkFxMgr1210();
};
class TUnkFxMgr5F4 { // lbl_80195DA8
public:
    TUINT8 m_aUnk00[0x5F4];
    virtual ~TUnkFxMgr5F4();
};
class TUnkFxMgr610 { // lbl_80195DB8
public:
    TUINT8 m_aUnk00[0x610];
    virtual ~TUnkFxMgr610();
};

extern TUnkFxMgr14 *lbl_80195DA0 __asm__("lbl_80195DA0");
extern TUnkFxMgr288 *lbl_7F1FBFBC __asm__("_t10TSingleton1Z12TUnk7F1FBFBC.ms_pSingleton");
extern TUnkFxMgr204 *lbl_80195D60 __asm__("_t10TSingleton1Z12TUnk80195D60.ms_pSingleton");
extern TUnkFxMgr48 *lbl_80195D88 __asm__("lbl_80195D88");
extern TUnkFxMgr1170 *lbl_80195D48 __asm__("_t10TSingleton1Z12TUnk7F1D9754.ms_pSingleton");
extern TUnkFxMgr1C *lbl_80195D40 __asm__("_t10TSingleton1Z12TUnk7F1D9410.ms_pSingleton");
extern TUnkFxMgr1210 *lbl_7F1F9CB0 __asm__("_t10TSingleton1Z12TUnk7F1F9CB0.ms_pSingleton");
extern TUnkFxMgr5F4 *lbl_80195DA8 __asm__("_t10TSingleton1Z12TUnk7F1FE320.ms_pSingleton");
extern TUnkFxMgr610 *lbl_80195DB8 __asm__("_t10TSingleton1Z12TUnk80195DB8.ms_pSingleton");
extern TUnk7F1FFB9C *lbl_80195DC0 __asm__("_t10TSingleton1Z12TUnk7F1FFB9C.ms_pSingleton");

void *Unk7F1D9410Ctor(void *) __asm__("__12TUnk7F1D9410");
void *Unk7F1D9754Ctor(void *) __asm__("__12TUnk7F1D9754");
void *Unk7F1F8550Ctor(void *) __asm__("__12TUnk80195D88");
void *Unk7F1E14E0Ctor(void *) __asm__("__12TUnk80195D60");
void *Unk7F1FBFBCCtor(void *) __asm__("__12TUnk7F1FBFBC");
void *Unk7F1FD52CCtor(void *) __asm__("__12TUnk80195DA0");
void *Unk7F1F9CB0Ctor(void *) __asm__("__12TUnk7F1F9CB0");
void *Unk7F1FE320Ctor(void *) __asm__("__12TUnk7F1FE320");
void *Unk80195DB8Ctor(void *) __asm__("__12TUnk80195DB8");
void *Unk7F1FFB9CCtor(void *) __asm__("__12TUnk7F1FFB9C");

void Update(void *) __asm__("Update__12TUnk7F1D9410");
void UpdateGlows(void *, TFLOAT) __asm__("Update__12TUnk7F1D9754f");
void Unk7F1E15E8(void *, TFLOAT) __asm__("Update__12TUnk80195D60f");
void UpdateCrystals(void *, TFLOAT) __asm__("Update__12TUnk7F1FBFBCf");
void Unk7F1FD618(void *, TFLOAT) __asm__("Update__12TUnk80195DA0f");
void Update(void *, TFLOAT) __asm__("Update__12TUnk7F1F9CB0f");
void UpdateRats(void *, TFLOAT) __asm__("Update__12TUnk7F1FE320f");
void UpdateExplosions(void *, TFLOAT) __asm__("Update__12TUnk80195DB8f");
void UpdateWeather(void *, TFLOAT) __asm__("Update__12TUnk7F1FFB9Cf");
void UpdateFollowers(void *) __asm__("UpdateFollowers__12TUnk80195D88");
void UpdateGlowBillboards(void *) __asm__("UpdateBillboards__12TUnk7F1D9754");
void UpdateExplosionBillboards(void *) __asm__("UpdateBillboards__12TUnk80195DB8");

TUnk80195D30::TUnk80195D30()
{
    TUnk80195D30::ms_pSingleton = this;
    Unk7F1D9410Ctor(TMalloc(0x20, TNULL, TNULL, -1));
    Unk7F1D9754Ctor(TMalloc(0x1174, TNULL, TNULL, -1));
    Unk7F1F8550Ctor(TMalloc(0x4C, TNULL, TNULL, -1));
    Unk7F1E14E0Ctor(TMalloc(0x208, TNULL, TNULL, -1));
    Unk7F1FBFBCCtor(TMalloc(0x28C, TNULL, TNULL, -1));
    Unk7F1FD52CCtor(TMalloc(0x18, TNULL, TNULL, -1));
    Unk7F1F9CB0Ctor(TMalloc(0x1220, TNULL, TNULL, -1));
    Unk7F1FE320Ctor(TMalloc(0x5F8, TNULL, TNULL, -1));
    Unk80195DB8Ctor(TMalloc(0x620, TNULL, TNULL, -1));
    Unk7F1FFB9CCtor(TMalloc(0x8C, TNULL, TNULL, -1));
}

TUnk80195D30::~TUnk80195D30()
{
    delete lbl_80195DA0;
    delete lbl_7F1FBFBC;
    delete lbl_80195D60;
    delete lbl_80195D88;
    delete lbl_80195D48;
    delete lbl_80195D40;
    delete lbl_7F1F9CB0;
    delete lbl_80195DA8;
    delete lbl_80195DB8;
    delete lbl_80195DC0;
    TUnk80195D30::ms_pSingleton = TNULL;
}

void TUnk80195D30::UpdateManagers(TFLOAT a_fDeltaTime)
{
    Update(lbl_80195D40);
    UpdateGlows(lbl_80195D48, a_fDeltaTime);
    Unk7F1E15E8(lbl_80195D60, a_fDeltaTime);
    UpdateCrystals(lbl_7F1FBFBC, a_fDeltaTime);
    Unk7F1FD618(lbl_80195DA0, a_fDeltaTime);
    Update(lbl_7F1F9CB0, a_fDeltaTime);
    UpdateRats(lbl_80195DA8, a_fDeltaTime);
    UpdateExplosions(lbl_80195DB8, a_fDeltaTime);
    UpdateWeather(lbl_80195DC0, a_fDeltaTime);
}

void TUnk80195D30::UpdateManagerBillboards()
{
    UpdateFollowers(lbl_80195D88);
    UpdateGlowBillboards(lbl_80195D48);
    UpdateExplosionBillboards(lbl_80195DB8);
}
