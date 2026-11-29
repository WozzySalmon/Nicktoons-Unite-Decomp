#ifndef GAME_AGNDMOTORCOMPONENT_H
#define GAME_AGNDMOTORCOMPONENT_H

#include "game/AMotorComponent.h"

// The motor component at AActor::m_pMotor, and the component the owner's
// list is searched for. Its constructor is fn_7F0B6684; the class's own code
// and TClass are in game/Unk7F0B6614.cpp. GCC's mangled name of ms_oClass is
// the original's _18AGndMotorComponent.ms_oClass.
class AGndMotorComponent : public AMotorComponent {
public:
    static TClass ms_oClass;
};

#endif
