// Unit 0x7F295128-0x7F2955DC (split from game/Unk7F295128.cpp): Toshi's
// random number generator, ISAAC as in OpenBarnyard's TRandom.cpp.

#include <new>
#include "toshi/TRandom.h"
#include "toshi/THPTimer.h"

#define ind(mm, x) (*(TUINT32 *)((TUINT8 *)(mm) + ((x) & ((RANDSIZ - 1) << 2))))
#define rngstep(mix, a, b, mm, m, m2, r, x)            \
    {                                                  \
        x = *m;                                        \
        a = (a ^ (mix)) + *(m2++);                     \
        *(m++) = y = ind(mm, x) + a + b;               \
        *(r++) = b = ind(mm, y >> RANDSIZL) + x;       \
    }

#define mix(a, b, c, d, e, f, g, h) \
    {                               \
        a ^= b << 11;               \
        d += a;                     \
        b += c;                     \
        b ^= c >> 2;                \
        e += b;                     \
        c += d;                     \
        c ^= d << 8;                \
        f += c;                     \
        d += e;                     \
        d ^= e >> 16;               \
        g += d;                     \
        e += f;                     \
        e ^= f << 10;               \
        h += e;                     \
        f += g;                     \
        f ^= g >> 4;                \
        a += f;                     \
        g += h;                     \
        g ^= h << 8;                \
        b += g;                     \
        h += a;                     \
        h ^= a >> 9;                \
        c += h;                     \
        a += b;                     \
    }

#define shuffle(a, b, mm, m, m2, r, x)          \
    {                                           \
        rngstep(a << 13, a, b, mm, m, m2, r, x); \
        rngstep(a >> 6, a, b, mm, m, m2, r, x);  \
        rngstep(a << 2, a, b, mm, m, m2, r, x);  \
        rngstep(a >> 16, a, b, mm, m, m2, r, x); \
    }

TRandom::TRandom()
{
    THPTimer oTimer;
    SetSeed(oTimer.GetRaw32());
}

TINT TRandom::GetInt(TUINT32 a_iUpper)
{
    return RandRaw() % a_iUpper;
}

void TRandom::Isaac()
{
    TUINT32 a, b, x, y, *m, *mm, *m2, *r, *mend;
    mm = m_pRandmem;
    r = m_pRandrsl;
    a = m_uiRandA;
    b = m_uiRandB + (++m_uiRandC);

    m = mm;
    mend = m2 = m + (RANDSIZ / 2);
    while (m < mend) {
        shuffle(a, b, mm, m, m2, r, x);
    }

    m2 = mm;
    while (m2 < mend) {
        shuffle(a, b, mm, m, m2, r, x);
    }

    m_uiRandB = b;
    m_uiRandA = a;
}

void TRandom::RandInit()
{
    TUINT32 a, b, c, d, e, f, g, h;
    TINT i;
    TUINT32 *m = m_pRandmem;

    m_uiRandA = m_uiRandB = m_uiRandC = 0;

    a = b = c = d = e = f = g = h = 0x9e3779b9 + m_uiSeed;

    for (i = 0; i < RANDSIZL; i++) {
        mix(a, b, c, d, e, f, g, h);
    }

    for (i = 0; i < RANDSIZ; i += 8) {
        mix(a, b, c, d, e, f, g, h);
        m[i] = a;
        m[i + 1] = b;
        m[i + 2] = c;
        m[i + 3] = d;
        m[i + 4] = e;
        m[i + 5] = f;
        m[i + 6] = g;
        m[i + 7] = h;
    }

    Isaac();
    m_uiRndCnt = RANDSIZ;
}
