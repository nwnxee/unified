#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWAmbientSound)
#endif

struct CNWAmbientSound
{
    BOOL m_bMusicPlaying;
    int32_t m_nMusicDelay;
    int32_t m_nMusicDayTrack;
    int32_t m_nMusicNightTrack;
    BOOL m_bBattlePlaying;
    int32_t m_nBattleTrack;
    BOOL m_bSoundPlaying;
    int32_t m_nSoundDayTrack;
    int32_t m_nSoundNightTrack;
    uint8_t m_nDayVolume;
    uint8_t m_nNightVolume;

    CNWAmbientSound() : m_bMusicPlaying(true), m_nMusicDelay(5000), m_nMusicDayTrack(2), m_nMusicNightTrack(3), m_bBattlePlaying(false), m_nBattleTrack(1), m_bSoundPlaying(true), m_nSoundDayTrack(1), m_nSoundNightTrack(2), m_nDayVolume(0), m_nNightVolume(0) {}
    ~CNWAmbientSound() {}
    virtual void PlayMusic(BOOL bPlay) = 0;
    virtual void SetMusicDelay(int32_t nDelay) = 0;
    virtual void SetMusicDayTrack(int32_t nTrack) = 0;
    virtual void SetMusicNightTrack(int32_t nTrack) = 0;
    virtual void PlayBattleMusic(BOOL bPlay) = 0;
    virtual void SetBattleMusicTrack(int32_t nTrack) = 0;
    virtual void PlayAmbientSound(BOOL bPlay) = 0;
    virtual void SetAmbientDayTrack(int32_t nTrack) = 0;
    virtual void SetAmbientNightTrack(int32_t nTrack) = 0;

#ifdef NWN_CLASS_EXTENSION_CNWAmbientSound
    NWN_CLASS_EXTENSION_CNWAmbientSound
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWAmbientSound)
#endif
