// Unit 0x7F051598-0x7F0516D4 (split from game/AMoviePlayer.cpp): the movie
// player's base class (include/game/AMoviePlayer.h), as in OpenBarnyard's
// AMoviePlayer.cpp.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/AMoviePlayer.h"

AMoviePlayer::AMoviePlayer() : m_SomeEmitter(this)
{
    m_bCreated = TFALSE;
    m_bIsFullscreen = TTRUE;
    m_bIsMuted = TFALSE;
    m_bIsHidden = TTRUE;
}

AMoviePlayer::~AMoviePlayer()
{
}

TBOOL AMoviePlayer::OnCreate()
{
    m_bCreated = TTRUE;
    return TTRUE;
}

void AMoviePlayer::OnDestroy()
{
    m_bCreated = TFALSE;
}

void AMoviePlayer::OnActivate()
{
}

void AMoviePlayer::OnDeactivate()
{
}

TBOOL AMoviePlayer::OnUpdate(TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

void AMoviePlayer::ThrowEvent(TBOOL a_bEvent)
{
    m_SomeEmitter.Throw(a_bEvent);
}
