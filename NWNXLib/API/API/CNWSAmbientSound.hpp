#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "CExoArrayList.hpp"
#include "CNWAmbientSound.hpp"
#include "OBJECT_ID.hpp"

struct CNWSMessage;
struct CResGFF;
struct CResStruct;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSAmbientSound)
#endif

struct CNWSAmbientSound : CNWAmbientSound
{
    OBJECT_ID m_nArea;

    static const uint32_t BATTLE_DELAY;

    CNWSAmbientSound(OBJECT_ID nArea);
    virtual ~CNWSAmbientSound() {}
    virtual void PlayMusic(BOOL bPlay);
    virtual void SetMusicDelay(int32_t nDelay);
    virtual void SetMusicDayTrack(int32_t nTrack);
    virtual void SetMusicNightTrack(int32_t nTrack);
    virtual void PlayBattleMusic(BOOL bPlay);
    virtual void SetBattleMusicTrack(int32_t nTrack);
    virtual void PlayAmbientSound(BOOL bPlay);
    virtual void SetAmbientDayTrack(int32_t nTrack);
    virtual void SetAmbientNightTrack(int32_t nTrack);
    void SetAmbientDayVolume(int32_t nVolume);
    void SetAmbientNightVolume(int32_t nVolume);
    BOOL Load(CResGFF * pRes, CResStruct * pStruct);
    void Save(CResGFF * pRes, CResStruct * pStruct);
    void PackIntoMessage(CNWSMessage * pMessage);
    int32_t GetPlayersInArea(CExoArrayList<OBJECT_ID> * pList);

#ifdef NWN_CLASS_EXTENSION_CNWSAmbientSound
    NWN_CLASS_EXTENSION_CNWSAmbientSound
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSAmbientSound)
#endif
