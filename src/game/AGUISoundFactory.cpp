// Unit 0x7F035548-0x7F035CA8 (was game/Unk7F035548.cpp): AGUISoundFactory
// (include/game/AGUISoundFactory.h), the game's TGUISoundFactory.

#include <new>
#include "toshi/TMemory.h"
#include "game/AGUISoundFactory.h"

TDEFINE_CLASS(AGUISoundFactory, TGUISoundFactory, 0x10000, 4);

AGUISoundFactory::AGUISoundFactory() : m_oUnk4(10, 0)
{
}

AGUISoundFactory::~AGUISoundFactory()
{
}

// NonMatching (1 word): the original keeps the key's address in a second
// register (`mr r18, r28`) for the key's destructor after the search; here
// the destructor forms it again (tried an inline key destructor, Find taking
// the key by value or without its pointer copy).
TINT16 AGUISoundFactory::GetSoundID(const PPropertyName &a_rcName)
{
    SoundArray::Iterator it = m_oUnk4.Find(TUnk7F035610(a_rcName));
    if (!(it == m_oUnk4.End()))
        return it->m_iUnkA;
    return -1;
}

TINT16 AGUISoundFactory::Unknown_0x18(const PPropertyName &a_rcName)
{
    SoundArray::Iterator it = m_oUnk4.Find(TUnk7F035610(a_rcName));
    if (!(it == m_oUnk4.End()))
        return it->m_iUnkA;
    return -1;
}

PPropertyName AGUISoundFactory::Unknown_0x1C()
{
    return PPropertyName();
}
