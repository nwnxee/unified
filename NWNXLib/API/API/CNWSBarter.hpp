#pragma once
#include "nwn_api.hpp"

#include <cstdint>

#include "BOOL.hpp"
#include "OBJECT_ID.hpp"

struct CItemRepository;
struct CNWSCreature;
struct CNWSPlayerLUOInventory;

#ifdef NWN_API_PROLOGUE
NWN_API_PROLOGUE(CNWSBarter)
#endif

struct CNWSBarter
{
    CItemRepository * m_pBarterList;
    CNWSPlayerLUOInventory * m_pLastUpdate;
    CNWSPlayerLUOInventory * m_pOtherLastUpdate;
    BOOL m_bListLocked;
    BOOL m_bListAccepted;
    BOOL m_bInitiator;
    BOOL m_bWindowOpen;
    OBJECT_ID m_oidBarrator;
    CNWSCreature * m_pOwner;
    BOOL m_bDoReset;

    static const uint8_t MAX_WIDTH;
    static const uint8_t MAX_HEIGHT;
    static const uint8_t STATE_INITIATOR_LOCKED;
    static const uint8_t STATE_INITIATOR_ACCEPTED;
    static const uint8_t STATE_RECIPIENT_LOCKED;
    static const uint8_t STATE_RECIPIENT_ACCEPTED;
    static const uint8_t STARTBARTER_REJECTION_INVALIDTARGET;
    static const uint8_t STARTBARTER_REJECTION_BUSYRECIPIENT;
    static const uint8_t STARTBARTER_REJECTION_BUSYINITIATOR;
    static const uint8_t STARTBARTER_REJECTION_RECIPIENTREJECT;
    static const uint8_t STARTBARTER_REJECTION_TOOFARAWAY;
    static const uint8_t STARTBARTER_REJECTION_ASSOCIATE;

    CNWSBarter(CNWSCreature * pCreature);
    ~CNWSBarter();
    void Reset(OBJECT_ID oidBarrator = 0x7f000000, BOOL bInitiator = false);
    void CleanUp();
    BOOL AddItem(OBJECT_ID oidItem, uint8_t & xPos, uint8_t & yPos);
    BOOL RemoveItem(OBJECT_ID oidItem, uint8_t & xPos, uint8_t & yPos);
    BOOL MoveItem(OBJECT_ID oidItem, uint8_t & xPos, uint8_t & yPos);
    BOOL PullItemOut(OBJECT_ID oidItem);
    BOOL SetListLocked(BOOL bLocked);
    BOOL SetListAccepted(BOOL bAccepted);
    uint8_t GetState();

#ifdef NWN_CLASS_EXTENSION_CNWSBarter
    NWN_CLASS_EXTENSION_CNWSBarter
#endif
};

#ifdef NWN_API_EPILOGUE
NWN_API_EPILOGUE(CNWSBarter)
#endif
