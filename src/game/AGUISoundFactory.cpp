// Unit 0x7F035548-0x7F035CA8 (was game/AGUISoundFactory.cpp): AGUISoundFactory
// (include/game/AGUISoundFactory.h), the game's TGUISoundFactory.

#include <new>
#include "toshi/TMemory.h"
#include "game/AGUISoundFactory.h"

TDEFINE_CLASS(AGUISoundFactory, TGUISoundFactory, 0x10000, 4);

AGUISoundFactory::AGUISoundFactory() : m_oSounds(10, 0)
{
}

AGUISoundFactory::~AGUISoundFactory()
{
}

// Both lookups search through this. The key is a local of an inline
// function, so the key's destructor (run when this returns, before the
// caller tests the result) takes its address from a register: the original
// copies the address (`mr r18, r28`) where a temporary key in the caller
// would form it again.
static inline AGUISoundFactory::SoundArray::Iterator FindSound(AGUISoundFactory::SoundArray &a_rSounds,
                                                               const PPropertyName &a_rcName)
{
    AGUISoundFactory::AGUISoundEntry oKey(a_rcName);
    return a_rSounds.Find(oKey);
}

TINT16 AGUISoundFactory::GetSoundID(const PPropertyName &a_rcName)
{
    SoundArray::Iterator it = FindSound(m_oSounds, a_rcName);
    if (!(it == m_oSounds.End()))
        return it->m_iSoundID;
    return -1;
}

TINT16 AGUISoundFactory::Unknown_0x18(const PPropertyName &a_rcName)
{
    SoundArray::Iterator it = FindSound(m_oSounds, a_rcName);
    if (!(it == m_oSounds.End()))
        return it->m_iSoundID;
    return -1;
}

PPropertyName AGUISoundFactory::Unknown_0x1C()
{
    return PPropertyName();
}
