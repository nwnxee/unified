/// @addtogroup testplayer TestPlayer
/// @brief Fake players for headless test servers.
/// @remark Does nothing unless NWNX_TESTPLAYER_ENABLE is set. Never enable it on a live server.
/// @{
/// @file nwnx_testplayer.nss

const string NWNX_TestPlayer = "NWNX_TestPlayer"; ///< @private

/// @brief Make a creature a player character with no client behind it.
/// @param oCreature An existing creature that isn't a player character.
/// @param sPlayerName What GetPCPlayerName() will return.
/// @param sCDKey What GetPCPublicCDKey() will return.
/// @return The fake player's id, or 0 on failure.
int NWNX_TestPlayer_Attach(object oCreature, string sPlayerName, string sCDKey);

/// @brief Turn a fake player's creature back into an ordinary creature.
/// @param oCreature The fake player's creature.
/// @return TRUE if oCreature had a fake player.
int NWNX_TestPlayer_Detach(object oCreature);

/// @brief Get whether a creature is controlled by a fake player.
/// @param oCreature The creature.
/// @return TRUE if oCreature is controlled by a fake player.
int NWNX_TestPlayer_GetIsFake(object oCreature);

/// @brief Get a fake player's player id.
/// @param oCreature The fake player's creature.
/// @return The fake player's id, or 0 if oCreature has none.
int NWNX_TestPlayer_GetPlayerId(object oCreature);

/// @brief Get the number of fake players.
/// @return How many fake players there are.
int NWNX_TestPlayer_GetCount();

/// @brief Count the messages the server has sent a fake player, by type.
/// @remark Counts since the player was attached or last cleared. For example, a destroyed item is
/// major 5 (game object update) minor 7. The message types are in NWNXLib/API/Constants/Messages.hpp.
/// @param oCreature The fake player's creature.
/// @param nMajor The message's major type.
/// @param nMinor The message's minor type, or -1 for all of them.
/// @return The number of messages, or 0 if oCreature has no fake player.
int NWNX_TestPlayer_GetMessageCount(object oCreature, int nMajor, int nMinor = -1);

/// @brief Reset a fake player's message counts.
/// @param oCreature The fake player's creature.
/// @return TRUE if oCreature had a fake player.
int NWNX_TestPlayer_ClearMessages(object oCreature);

/// @brief Set whether the server thinks a fake player's inventory window is open.
/// @remark A real client reports this itself. Some functions, like NWNX_Item_RefreshInventoryWindow(), only do something while it is open.
/// @param oCreature The fake player's creature.
/// @param bOpen TRUE for open, FALSE for closed.
/// @return TRUE if oCreature had a fake player.
int NWNX_TestPlayer_SetInventoryOpen(object oCreature, int bOpen = TRUE);

/// @brief Give a fake player the default PC faction standings and a party of its own, as a logged-in PC has.
/// @remark Without it GetStandardFactionReputation() returns -1 and AdjustReputation() does nothing on a fake player.
/// @param oCreature The fake player's creature.
/// @return TRUE if oCreature had a fake player.
int NWNX_TestPlayer_GiveReputation(object oCreature);

/// @brief Set whether a fake player's character is saved, by ExportSingleCharacter() or an autosave. Off by default.
/// @remark It is written to the server vault, in the folder of its CD key or player name as the server is set up.
/// @remark A creature made from a blueprint gets an empty level-up record for each level it has none for.
/// @param oCreature The fake player's creature.
/// @param bSaveable TRUE to save it, FALSE to not.
/// @return TRUE if oCreature had a fake player.
int NWNX_TestPlayer_SetSaveable(object oCreature, int bSaveable = TRUE);

/// @brief Level up a fake player as a client's level-up message does, through the server's own check of the choices.
/// @remark It needs the XP for the level. One hit point is taken, no feats or spells, and the domains and school it has.
/// @param oCreature The fake player's creature.
/// @param nClass The class to take the level in.
/// @param nSkill A skill to raise, or -1 for none.
/// @param nRanks The ranks to add to it.
/// @return 0 if the level was taken, the string reference of the reason if it was refused, or -1 if oCreature has no fake player.
int NWNX_TestPlayer_LevelUp(object oCreature, int nClass, int nSkill = -1, int nRanks = 0);

/// @}

int NWNX_TestPlayer_Attach(object oCreature, string sPlayerName, string sCDKey)
{
    NWNXPushString(sCDKey);
    NWNXPushString(sPlayerName);
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "Attach");
    return NWNXPopInt();
}

int NWNX_TestPlayer_Detach(object oCreature)
{
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "Detach");
    return NWNXPopInt();
}

int NWNX_TestPlayer_GetIsFake(object oCreature)
{
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "GetIsFake");
    return NWNXPopInt();
}

int NWNX_TestPlayer_GetPlayerId(object oCreature)
{
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "GetPlayerId");
    return NWNXPopInt();
}

int NWNX_TestPlayer_GetCount()
{
    NWNXCall(NWNX_TestPlayer, "GetCount");
    return NWNXPopInt();
}

int NWNX_TestPlayer_GetMessageCount(object oCreature, int nMajor, int nMinor = -1)
{
    NWNXPushInt(nMinor);
    NWNXPushInt(nMajor);
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "GetMessageCount");
    return NWNXPopInt();
}

int NWNX_TestPlayer_ClearMessages(object oCreature)
{
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "ClearMessages");
    return NWNXPopInt();
}

int NWNX_TestPlayer_SetInventoryOpen(object oCreature, int bOpen = TRUE)
{
    NWNXPushInt(bOpen);
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "SetInventoryOpen");
    return NWNXPopInt();
}

int NWNX_TestPlayer_GiveReputation(object oCreature)
{
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "GiveReputation");
    return NWNXPopInt();
}

int NWNX_TestPlayer_SetSaveable(object oCreature, int bSaveable = TRUE)
{
    NWNXPushInt(bSaveable);
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "SetSaveable");
    return NWNXPopInt();
}

int NWNX_TestPlayer_LevelUp(object oCreature, int nClass, int nSkill = -1, int nRanks = 0)
{
    NWNXPushInt(nRanks);
    NWNXPushInt(nSkill);
    NWNXPushInt(nClass);
    NWNXPushObject(oCreature);
    NWNXCall(NWNX_TestPlayer, "LevelUp");
    return NWNXPopInt();
}
