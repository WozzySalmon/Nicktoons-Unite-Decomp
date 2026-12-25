// Unit 0x7F039DC4-0x7F03AE0C: AMusicManager.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TStringManager.h"
#include "game/AMusicManager.h"

// FMOD and the OS, which this unit calls (their names are unknown).
extern "C" {
TINT fn_80028688(TINT);
void fn_800286F0(TINT);
void fn_8001A088(TINT);
void fn_7F2D7938(TINT);
void fn_7F2D75BC(void);
void fn_7F2DA7A0(TINT, TINT);
void fn_7F2D4C64(void *, TINT, TINT, TINT, TINT);
TINT fn_7F2D6EB0(TINT, TINT, TINT);
void fn_7F2DA7D8(void);
void fn_7F2E0BFC(TINT);
void fn_7F2D7CA4(TFLOAT);
void fn_7F2D7D34(TFLOAT);
void fn_7F2D7C44(TFLOAT);
}

// The sound manager's memory blocks (the sound block is the second).
extern TMemory::MemBlock *g_apPoolBlocks[3] __asm__("g_apPoolBlocks");

// The music commands (their create functions are the manager's
// Play, FadeOut and SetPausedOverTime, the constructors inline).

// Type 1: fades the music out and stops it.
class AMusicFadeOutCommand : public AMusicCommand {
public:
    AMusicFadeOutCommand(AMusicManager *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fDuration = a_fDuration;
        m_fTimeLeft = a_fDuration;
    }
    virtual ~AMusicFadeOutCommand() {}
    virtual TINT GetType() { return 1; }
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        if (m_fDuration <= 0.0f) {
            m_pManager->StopTrack();
            return TTRUE;
        }
        if (m_pManager->IsPlaying() == 0)
            return TTRUE;
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft > 0.0f) {
            m_pManager->SetTrackVolume(m_fTimeLeft / m_fDuration);
            return TFALSE;
        }
        m_pManager->StopTrack();
        return TTRUE;
    }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 0: starts a track and fades it in over m_fDuration.
class AMusicPlayCommand : public AMusicCommand {
public:
    AMusicPlayCommand(AMusicManager *a_pManager, TINT a_iTrack, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicPlayCommand() {}
    virtual TINT GetType() { return 0; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->StopTrack();
        m_pManager->StartTrack(m_iTrack);
        if (m_fDuration <= 0.0f) {
            m_pManager->SetTrackVolume(1.0f);
            return;
        }
        m_pManager->SetTrackVolume(0.0f);
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetTrackVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetTrackVolume(1.0f);
        return bDone;
    }

    TINT m_iTrack;      // 0xC
    TFLOAT m_fElapsed;  // 0x10
    TFLOAT m_fDuration; // 0x14
};

// Type 2: fades the music out and pauses it.
class AMusicPauseCommand : public AMusicCommand {
public:
    AMusicPauseCommand(AMusicManager *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fTimeLeft = a_fDuration;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicPauseCommand() {}
    virtual TINT GetType() { return 2; }
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        if (m_pManager->IsPlaying() == 0 || m_pManager->IsPaused() == 1)
            return TTRUE;
        if (m_fDuration <= 0.0f) {
            m_pManager->SetPaused(1);
            return TTRUE;
        }
        if (m_pManager->IsPlaying() == 0)
            return TTRUE;
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft > 0.0f) {
            m_pManager->SetTrackVolume(m_fTimeLeft / m_fDuration);
            return TFALSE;
        }
        m_pManager->SetPaused(1);
        return TTRUE;
    }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 3: resumes the music with a fade in.
class AMusicResumeCommand : public AMusicCommand {
public:
    AMusicResumeCommand(AMusicManager *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicResumeCommand() {}
    virtual TINT GetType() { return 3; }
    virtual void Start()
    {
        if (m_pManager->IsPlaying() != 0) {
            m_pManager->SetPaused(0);
            if (m_fDuration <= 0.0f) {
                m_pManager->SetTrackVolume(1.0f);
                return;
            }
            m_pManager->SetTrackVolume(0.0f);
        }
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetTrackVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetTrackVolume(1.0f);
        return bDone;
    }

    TFLOAT m_fElapsed;  // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 4: starts a streamed track (a track and two values for the
// sound manager) and fades it in over m_fDuration.
class AMusicStreamCommand : public AMusicCommand {
public:
    AMusicStreamCommand(AMusicManager *a_pManager, TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_iUnk10 = a_iUnk10;
        m_iUnk1C = a_iUnk1C;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicStreamCommand() {}
    virtual TINT GetType() { return 4; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->StopTrack();
        m_pManager->PlayStreamed(m_iTrack, m_iUnk1C, m_iUnk10);
        if (m_fDuration <= 0.0f) {
            m_pManager->SetTrackVolume(1.0f);
            return;
        }
        m_pManager->SetTrackVolume(0.0f);
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetTrackVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetTrackVolume(1.0f);
        return bDone;
    }

    TINT m_iTrack;      // 0xC
    TINT m_iUnk10;      // 0x10
    TFLOAT m_fElapsed;  // 0x14
    TFLOAT m_fDuration; // 0x18
    TINT m_iUnk1C;      // 0x1C
};

AMusicManager::AMusicManager()
    : m_iVoice(-1), m_iTrack(-1), m_iNextTrack(-1), m_fGapTime(0.0f), m_fMaxGap(0.0f), m_iState(0), m_pCommand(TNULL), m_iHeld(0)
{
    m_oUnk2C.Reset();
    m_iPlaysNext = 1;
}

AMusicManager::~AMusicManager()
{
}

// Runs the current command, takes the next one from the queue, and
// restarts the track after a random pause when it has ended.
void AMusicManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_pCommand != TNULL) {
        if (m_pCommand->Update(a_fDeltaTime) != 0) {
            delete m_pCommand;
            m_pCommand = TNULL;
        }
        if (m_pCommand == TNULL)
            goto NextCommand;
    } else {
    NextCommand:
        if (!m_oCommands.IsEmpty()) {
            m_pCommand = static_cast<AMusicCommand *>(m_oCommands.PopFront());
            m_pCommand->Start();
        }
    }
    switch (m_iState) {
    case 1: {
        TINT iPlaying = ASoundManager::ms_pSingleton->IsCueActive(m_iVoice);
        if (iPlaying == 0 && m_iPlaysNext == 1) {
            TFLOAT fGap = m_fMaxGap;
            if (fGap >= 0.0f) {
                m_fGapTime = fGap * ARandom::ms_pSingleton->m_oRandom.GetFloat();
                m_iState = 2;
                return;
            }
            m_iState = iPlaying;
            m_iVoice = -1;
            return;
        }
        return;
    }
    case 2:
        m_fGapTime -= a_fDeltaTime;
        if (m_fGapTime <= 0.0f)
            Play(m_iTrack, 1.0f, 30.0f);
        break;
    case 0:
        break;
    }
}

void AMusicManager::HoldCommands(TINT a_iHold)
{
    if (a_iHold != 0) {
        m_iHeld = 1;
        return;
    }
    if (m_iHeld != 0) {
        m_iHeld = a_iHold;
        while (!m_oHeldCommands.IsEmpty())
            m_oCommands.PushBack(m_oHeldCommands.PopFront());
    }
}

void AMusicManager::QueueCommand(AMusicCommand *a_pCommand)
{
    if (m_iHeld != 0)
        m_oHeldCommands.PushBack(a_pCommand);
    else
        m_oCommands.PushBack(a_pCommand);
}

void AMusicManager::DeleteCommands()
{
    T2SList<AMusicCommand> *pList = &m_oCommands;
    while (!pList->IsEmpty()) {
        AMusicCommand *pCommand = static_cast<AMusicCommand *>(pList->PopFront());
        delete pCommand;
    }
    pList = &m_oHeldCommands;
    while (!pList->IsEmpty()) {
        AMusicCommand *pCommand = static_cast<AMusicCommand *>(pList->PopFront());
        delete pCommand;
    }
    delete m_pCommand;
    m_pCommand = TNULL;
}

void AMusicManager::Play(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fMaxGap = a_fUnk2;
    m_iTrack = a_iUnk;
    QueueCommand(new (g_apPoolBlocks[0]) AMusicPlayCommand(this, a_iUnk, a_fUnk1));
}

void AMusicManager::UnkStripped0(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration)
{
    QueueCommand(new (g_apPoolBlocks[0]) AMusicStreamCommand(this, a_iTrack, a_iUnk10, a_iUnk1C, a_fDuration));
}

void AMusicManager::FadeOut(TFLOAT a_fUnk)
{
    QueueCommand(new (g_apPoolBlocks[0]) AMusicFadeOutCommand(this, a_fUnk));
}

void AMusicManager::SetPausedOverTime(TINT a_iUnk, TFLOAT a_fUnk)
{
    if (a_iUnk != 0)
        QueueCommand(new (g_apPoolBlocks[0]) AMusicPauseCommand(this, a_fUnk));
    else
        QueueCommand(new (g_apPoolBlocks[0]) AMusicResumeCommand(this, a_fUnk));
}

TINT AMusicManager::IsPaused()
{
    TINT iResult = 0;
    if (m_iState == 3 || ASoundManager::ms_pSingleton->IsCuePaused(m_iVoice) != 0)
        iResult = 1;
    return iResult;
}

void AMusicManager::StopTrack()
{
    if (m_iVoice != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iVoice);
        m_iVoice = -1;
        m_iState = 0;
    }
}

void AMusicManager::StartTrack(TINT a_iTrack)
{
    m_iVoice = ASoundManager::ms_pSingleton->PlayMusic(a_iTrack);
    if (m_iVoice != -1)
        m_iState = 1;
    else
        m_iState = 0;
}

TFLOAT AMusicManager::GetMusicVolume()
{
    ASoundManager *pSound = ASoundManager::ms_pSingleton;
    return pSound->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"));
}

void AMusicManager::SetTrackVolume(TFLOAT a_fVolume)
{
    if (IsPlaying() != 0) {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pSound->SetCueVolume(m_iVoice, a_fVolume * GetMusicVolume());
    }
}

void AMusicManager::CheckPlaying()
{
    IsPlaying();
}

TBOOL AMusicManager::IsPlaying()
{
    return m_iVoice != -1;
}

// Pauses (a_iPause 1) or unpauses the track.
void AMusicManager::SetPaused(TINT a_iPause)
{
    if (IsPlaying()) {
        ASoundManager::ms_pSingleton->PauseCue(m_iVoice, a_iPause);
        m_iState = a_iPause ? 3 : 1;
    }
}

void AMusicManager::PlayStreamed(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2)
{
    m_iTrack = a_iTrack;
    m_iVoice = ASoundManager::ms_pSingleton->PlayCueWithOptions(a_iTrack, a_iUnk1, a_iUnk2);
    if (m_iVoice != -1)
        m_iState = 1;
    else
        m_iState = 0;
}

TBOOL AMusicManager::IsTrackPlaying(TINT a_iTrack)
{
    TBOOL bPlaying = TFALSE;
    if (m_iVoice != -1)
        bPlaying = m_iTrack == a_iTrack;
    T2SList<AMusicCommand>::Iterator it(m_oCommands.Begin());
    T2SList<AMusicCommand>::Iterator itEnd(m_oCommands.End());
    while (it != itEnd) {
        if (it->GetType() == 0 && it->GetTrack() == a_iTrack)
            bPlaying = TTRUE;
        it++;
    }
    return bPlaying;
}

void AMusicManager::Stop()
{
    DeleteCommands();
    StopTrack();
    ASoundManager::ms_pSingleton->Reset();
}

void AMusicManager::UnkStripped1(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C)
{
    UnkStripped0(a_iTrack, a_iUnk10, a_iUnk1C, 30.0f);
}

// A stand-in for another removed function: it ran a command's destructor
// directly (not through the vtable). The original's command vtable comes
// out with the others before the constants of the inline functions, and
// its destructor first among them, so an out-of-line function there used
// the vtable; the inlined destructor does.
static void UnkStripped2(AMusicCommand *a_pCommand) TSTRIPPED;
static void UnkStripped2(AMusicCommand *a_pCommand)
{
    a_pCommand->AMusicCommand::~AMusicCommand();
}
