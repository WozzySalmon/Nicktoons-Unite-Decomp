// The unit 0x7F0C0AE4-0x7F0C0B18: only the destructor of a class whose
// constructor is in no retained code (its vtable, 0x8005CEC0, is read by
// nothing else). The vtable pointer is at 0x214, after the class's data.

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"

class TUnk7F0C0AE4 {
public:
    virtual ~TUnk7F0C0AE4();

    TUINT8 m_aUnk00[0x214]; // 0x0
};

// Stand-ins for two functions the original linker removed: each left a
// 0.0f in .rodata (0x8005CEB4 and 0x8005CEB8), before the vtable.
TSTRIPPED static TFLOAT Unk7F0C0AE4_StrippedZero1() { return 0.0f; }
TSTRIPPED static TFLOAT Unk7F0C0AE4_StrippedZero2() { return 0.0f; }

TUnk7F0C0AE4::~TUnk7F0C0AE4() {}
