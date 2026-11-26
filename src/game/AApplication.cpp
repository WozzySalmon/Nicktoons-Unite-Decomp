// AApplication: the game's application class (vmtext 0x7F004000-0x7F0063EC).
// Not all functions are decompiled yet; see config/GNOE78/symbols.txt.

#include "game/AApplication.h"

// Globals from other files, not identified yet.
class TUnk80195F48 { public: ~TUnk80195F48(); };
class TUnk80196104 { public: ~TUnk80196104(); };
extern TUnk80195F48 *lbl_80195F48;
extern TUnk80196104 *lbl_80196104;
// In .bss, not .sbss: bigger than 8 bytes, so it is not reached through r13.
// Declared incomplete so the compiler doesn't use small-data addressing.
class TUnk800E86DC;
extern TUnk800E86DC lbl_800E86DC;

AApplication g_oTheApp;

AApplication::AApplication()
    : m_unk1C(0), m_unk20(0), m_unk24(0), m_unk28(0), m_unk2C(0), m_unk30(0), m_unk34(0),
      m_unk38(0), m_unk3C(0), m_unk40(0), m_unk44(0), m_unk48(0), m_unk4C(0), m_unk50(0),
      m_unk54(0), m_unk58(0), m_unk5C(0), m_unk60(0), m_unk64(0), m_unk68(0), m_unk6C(0),
      m_unk70(-1), m_unk74(0), m_unk78(0), m_unk7C(0), m_unk80(0.25f),
      m_unk88(0), m_unk8C(-1), m_unk90(-1), m_unk94(0), m_unk98(0), m_unk9C(0), m_unkA0(0),
      m_unkA4(0), m_unkB0(0), m_unkBC(0), m_unkC0(-1), m_unkD0(0)
{
    m_unk94 = 1;
}

TUnk800E86DC *GetUnk800E86DC()
{
    return &lbl_800E86DC;
}

AApplication::~AApplication()
{
    delete lbl_80195F48;
    delete lbl_80196104;
}
