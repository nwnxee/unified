@addtogroup tweaks Tweaks
@page tweaks Readme
@ingroup tweaks

Tweaks stuff. See below.

## Environment Variables

| Variable Name | Value | Notes |
| ------------- | ----- | ----- |
| `NWNX_TWEAKS_HIDE_CLASSES_ON_CHAR_LIST` | true or false | Hides the classes of players on the loginscreen playerlist. |
| `NWNX_TWEAKS_PLAYER_DYING_HP_LIMIT` | Between 0 and -127 | Changes the hp limit where a creature is considered to be dying. |
| `NWNX_TWEAKS_DISABLE_PAUSE` | true or false | Disables DM pause. |
| `NWNX_TWEAKS_DISABLE_QUICKSAVE` | true or false | Disables DM quicksave. |
| `NWNX_TWEAKS_COMPARE_VARIABLES_WHEN_MERGING` | true or false | When trying to merge items, local variables are also considered. |
| `NWNX_TWEAKS_PARRY_ALL_ATTACKS` | true or false | Removes the number of parried attacks per round limit. |
| `NWNX_TWEAKS_SNEAK_ATTACK_IGNORE_CRIT_IMMUNITY` | true or false | Allow sneakattacks on creatures that are immune to critical hits. |
| `NWNX_TWEAKS_PRESERVE_DEPLETED_ITEMS` | true or false | Items that run out of charges are not destroyed. |
| `NWNX_TWEAKS_HIDE_PLAYERS_ON_CHAR_LIST` | between 1 and 3 | See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_hide_players_on_char_list). |
| `NWNX_TWEAKS_DISABLE_MONK_ABILITIES_WHEN_POLYMORPHED` | true or false | Disables monk abilities (ac, speed, etc) when polymorphed. |
| `NWNX_TWEAKS_STRINGTOINT_BASE_TO_AUTO` | true or false | Changes the base of the StringToInt() nwscript function from base10 to automatic. |
| `NWNX_TWEAKS_DEAD_CREATURES_TRIGGER_ON_AREA_EXIT` | true or false | Dead creatures will fire the on area exit event. |
| `NWNX_TWEAKS_PRESERVE_ACTIONS_ON_DM_POSSESS` | true or false | DMs possessing a creature will not clear their actions. |
| `NWNX_TWEAKS_FIX_GREATER_SANCTUARY_BUG` | true or false | Fixes a bug with greater sanctuary. |
| `NWNX_TWEAKS_FIX_SANCTUARY_TURNED_HOSTILE` | true or false | Sanctuary (and EffectEthereal) hides its target from a creature that saw the target while neutral and then turned hostile. Without it the engine never records the sanctuary result for that creature, which keeps seeing and attacking the target until it loses track of it. |
| `NWNX_TWEAKS_FAST_ITEM_REPOSITORY_FIND_POSITION` | true or false | Finding a free spot in a store, container or inventory takes time linear in the number of items instead of quadratic. See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_fast_item_repository_find_position). |
| `NWNX_TWEAKS_FIX_SKILL_CHECK_DISPLAY` | true or false | Skill check feedback with a DC over 127 (or a modifier outside -128..127) is shown with the real numbers. See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_fix_skill_check_display). |
| `NWNX_TWEAKS_ITEM_CHARGES_COST_MODE` | Between 1 and 3 | See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_item_charges_cost_mode). |
| `NWNX_TWEAKS_FIX_DISPEL_EFFECT_LEVELS` | true or false | Fixes dispel checks vs. effects created by deleted objects. |
| `NWNX_TWEAKS_ADD_PRESTIGECLASS_CASTER_LEVELS` | true or false | Adds prestige class levels to caster level. |
| `NWNX_TWEAKS_FIX_UNLIMITED_POTIONS_BUG` | true or false | Fixes a bug where scrolls/potions could have unlimited uses. |
| `NWNX_TWEAKS_UNHARDCODE_SHIELDS` | true or false | baseitems.2da will be used to define shield AC for shields and shield-like items. |
| `NWNX_TWEAKS_BLOCK_DM_SPAWNITEM` | true or false | Disables the dm_spawnitem console command. |
| `NWNX_TWEAKS_FIX_ARMOR_DEX_BONUS_UNDER_ONE` | true or false | Allows armor with a max DEX bonus of under 1. |
| `NWNX_TWEAKS_CLEAR_SPELL_EFFECTS_ON_TURDS` | true or false | Effects on logged out player characters will be removed when a caster rests. |
| `NWNX_TWEAKS_ALWAYS_RETURN_FULL_DEX_STAT` | true or false | Creatures will always have their full dex states, even when immobilized/entangled. |
| `NWNX_TWEAKS_DISPLAY_NUM_ATTACKS_OVERRIDE_IN_CHARACTER_SHEET` | true or false | The number of attacks per round overridden by SetBaseAttackBonus() will show on the character sheet. |
| `NWNX_TWEAKS_TURD_BY_CDKEY` | true or false | TURDs are associated by CDKey/CharacterName instead of PlayerName/CharacterName. Pass the CDKey instead of PlayerName when calling NWNX_Administration_DeleteTURD() |
| `NWNX_TWEAKS_LANGUAGE_OVERRIDE` | between 1 and 5, or between 128 and 131 | See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_language_override). |
| `NWNX_TWEAKS_SEND_TLK_OVERRIDE_BEFORE_CHARGEN` | true or false | TlkTable entries overridden by SetTlkOverride() will be sent before Character Generation. |
| `NWNX_TWEAKS_RETAIN_LOCAL_VARIABLES_ON_ITEM_SPLIT` | true or false | When splitting an item, local variables will be copied. |
| `NWNX_TWEAKS_PREVENT_ATTACK_BONUS_BYPASSING_REDUCTION` | true or false | Prevents attack bonus effects from bypassing damage reductions. |
| `NWNX_TWEAKS_MATERIAL_NAME_NULL_IS_ALL` | true or false | Makes SetMaterialShaderParamXxx() functions take `sMaterial=""` to mean all materials. |
| `NWNX_TWEAKS_HIDE_HARDCODED_ITEM_VFX` | int | See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_hide_hardcoded_item_vfx). |
| `NWNX_TWEAKS_CANUSEITEM_CHECK_ILR_FOR_HENCHMEN` | true or false | The CNWSCreature::CanUseItem() function will also check ILR for Henchmen. |
| `NWNX_TWEAKS_FIX_TRIGGER_ENTER_DETECTION` | true or false | Adds an additional bounds check for triggers to fix a trigger detection bug. |
| `NWNX_TWEAKS_FIX_TRIGGER_POINT_TEST` | true or false | Fixes the test of whether a point is inside a trigger for points straight south of a trigger corner. See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_fix_trigger_point_test). |
| `NWNX_TWEAKS_FIX_TAKE_GOLD_NO_CALLER_CRASH` | true or false | TakeGoldFromCreature() does nothing instead of crashing the server when OBJECT_SELF no longer exists (e.g. ExecuteScript() on a destroyed object). |
| `NWNX_TWEAKS_FIX_GRID_SEARCH_OUT_OF_BOUNDS` | true or false | The grid pathfinder (CNWSArea::PlotGridPath) no longer writes a searched mark outside its array, a heap overflow when a move's range is larger than the distance left (e.g. a spell cast at a spot well below the caster) that crashes the server later, elsewhere. |
| `NWNX_TWEAKS_UNCAP_DAMAGE_RESISTANCE_DAMAGE_FLAGS` | true or false | Uncaps the compounded damage flags of EffectDamageResistance. |
| `NWNX_TWEAKS_RANGED_WEAPONS_USE_ON_HIT_EFFECT_ITEM_PROPERTIES` | true or false | Makes all bows, crossbows, and slings use On Hit: Effect item properties (in addition to their ammunition). |
| `NWNX_TWEAKS_RANGED_WEAPONS_USE_ON_HIT_CAST_SPELL_ITEM_PROPERTIES` | true or false | Makes all bows, crossbows, and slings use On Hit: Cast Spell item properties (in addition to their ammunition). |
| `NWNX_TWEAKS_CAST_ALL_ON_HIT_CAST_SPELL_ITEM_PROPERTIES` | true or false | Casts all On Hit: Cast Spell item properties on hit, instead of only the first property. |
| `NWNX_TWEAKS_SETAREA_CALLS_SETPOSITION` | true or false | If enabled, a creature getting added to an area will fire the `NWNX_ON_MATERIALCHANGE_*` and `NWNX_ON_CREATURE_TILE_CHANGE_*` events. |
| `NWNX_TWEAKS_FIRE_EQUIP_EVENTS_FOR_ALL_CREATURES` | true or false | The module OnPlayerEquipItem and OnPlayerUnEquipItem events are fired for all creatures |
| `NWNX_TWEAKS_DONT_DELAY_EQUIP_EVENT` | true or false | Fixes Unequip/Equip events being out of sync if an item is equipped/unequipped multiple times per server tick |
| `NWNX_TWEAKS_CUTSCENE_MODE_NO_TURD` | true or false | SetCutsceneMode() will not cause a TURD to be dropped. |
| `NWNX_TWEAKS_CAN_USE_ITEMS_WHILE_POLYMORPHED` | true or false | Allow all items to be used while polymorphed. |
| `NWNX_TWEAKS_RESIST_ENERGY_STACKS_WITH_EPIC_ENERGY_RESISTANCE` | true or false | Resist Energy feats stack with Epic Energy Resistance. |
| `NWNX_TWEAKS_UNHARDCODE_SPECIAL_ABILITY_TARGET_TYPE` | true or false | Allows special abilities to be used on target types other than creatures. |
| `NWNX_TWEAKS_CHARLIST_SORT_BY_LAST_PLAYED_DATE` | true or false | Servervault characters will be sorted by last time played date, instead of character name in the character list. |
| `NWNX_TWEAKS_OPEN_BAGS_WHILE_SITTING` | true or false | A player sitting on a seat can open and close the bags they carry without standing up. Not while paralysed, stunned, asleep, petrified or uncommandable. |
| `NWNX_TWEAKS_FIX_CP1252_FROM_UTF8` | true or false | UTF-8 is converted to the whole cp1252 codepage, so ’ “ ” € … and the rest of 0x80-0x9F survive JsonString() -> JsonGetString(), JsonToObject() and NUI text instead of becoming `?`. See [here](https://github.com/nwnxee/unified/tree/master/Plugins/Tweaks#nwnx_tweaks_fix_cp1252_from_utf8). |
| `NWNX_TWEAKS_CHARLIST_SORT_BY_LAST_PLAYED_DATE_NUM_CHARS` | Between 1 and 2097152 | This number of servervault characters will be sorted by date, the rest alphabetically. Defaults to the max value if not set. `NWNX_TWEAKS_CHARLIST_SORT_BY_LAST_PLAYED_DATE` has to be `true` for this to have an effect. |
| `NWNX_TWEAKS_FIX_NUI_EVENT_CRASH` | true or false | A NUI event that makes the engine throw an exception (e.g. a string with invalid UTF-8) is dropped instead of aborting the server. |
| `NWNX_TWEAKS_FIX_MESSAGE_STRING_LENGTH` | true or false | A string in a client message whose length runs past the end of the message is read as empty instead of crashing the server. |
| `NWNX_TWEAKS_FIX_SPLIT_ITEM_IN_FOREIGN_CONTAINER` | true or false | Splitting a stack inside a container owned by another object (e.g. a bag in a chest) is refused. The engine puts the new stack in the wrong inventory, which later crashes inventory updates. Splits of items with no owner are refused too. A refused split doesn't fire the `NWNX_ON_ITEM_SPLIT_*` events. |
| `NWNX_TWEAKS_FIX_STALE_ITEMS_IN_ITEM_REPOSITORY` | true or false | Item IDs that no longer resolve to an item are removed from an inventory before it is sent to a player (`CNWSMessage::WriteRepositoryUpdate`), instead of crashing the server. The removed `NWNX_TWEAKS_FIX_ITEM_NULLPTR_IN_CITEMREPOSITORY` covered `CItemRepository::CalculateContentsWeight`, which the engine now null-checks itself; `WriteRepositoryUpdate` still lacks that check in 8193.37-17. |
| `NWNX_TWEAKS_FIX_INVENTORY_PANEL_OWNER_CRASH` | true or false | An open inventory panel whose owner is not (or no longer) a creature is closed instead of crashing the server. |
| `NWNX_TWEAKS_FIX_AOE_JUMP_WITHOUT_AREA_CRASH` | true or false | A creature jumping to another area while linked to an area of effect that is in no area no longer crashes the server. |
| `NWNX_TWEAKS_FIX_ITEM_PROPERTY_REMOVED_STALE_EFFECTS` | true or false | Removing an item property (e.g. unequipping a True Seeing or darkvision item while Darkness has left an inactive blindness) no longer frees one of its effects twice, which crashes the server. |
| `NWNX_TWEAKS_KEEP_CAMERA_HEIGHT` | true or false (default: true) | The height set with `SetCameraHeight()` is kept when a player's own body is sent to them anew (a new appearance or phenotype, changed armour, some jumps). The client then puts the camera back to its own height, and a script can only set it again a moment later, so the view flashed or stayed wrong. `AttachCamera()` and a new area still reset it. |
| `NWNX_TWEAKS_FIX_VISUAL_TRANSFORM_LERP_PROGRESS` | true or false (default: true) | A client that learns of a linear `SetObjectVisualTransform()` lerp after it began (e.g. the object comes into sight) joins it where it is instead of playing it from the start. Repeating lerps are unchanged. |

## Environment variable values

### NWNX_TWEAKS_HIDE_PLAYERS_ON_CHAR_LIST
Values between 1 and 3 are valid. Any of those values will adjust who is shown on the Module Character Listing. Note: DMs always see all PCs and DMs logged in.

| Value | Description |
|---:|----|
| 1 | DMs are hidden on the module character list. |
| 2 | PCs are hidden on the module character list. |
| 3 | Both PCs and DMs are hidden on the module character list. |

### NWNX_TWEAKS_ITEM_CHARGES_COST_MODE
Values between 1 and 3 are valid. Any of those values will adjust the item cost to the old values used in 1.69 for items with 50 charges or less.

| Value | Description |
|---:|----|
| 1 | Cost will be capped at 50 charges. Any charges over 50 won't affect the item cost. |
| 2 | Up to 50 charges the cost will be the same as it was in 1.69. Any charges over 50 will add less value, capping at twice the cost at 250 charges. |
| 3 | Cost will be calculated linearly based on the number of charges the same it was in 1.69, making items with 250 charges 5 times as expensive as 50 charges ones. |

### NWNX_TWEAKS_LANGUAGE_OVERRIDE

| Value | Description |
|---:|----|
| 1 | French |
| 2 | German |
| 3 | Italian |
| 4 | Spanish |
| 5 | Polish |
| 6 | Italian |
| 128 | Korean |
| 129 | Chinese traditional |
| 130 | Chinese simplified |
| 131 | Japanese |

### NWNX_TWEAKS_HIDE_HARDCODED_ITEM_VFX

Add the numbers of the VFX you want to hide. For example to hide all Elemental Damage Bonus, Holy Avenger and OnHitVorpal visual effects you'd set the environment variable to 318 (2 + 4 + 8 + 16 + 32 + 256)

Specific VFX values in order of priority:

| Value | Description |
|---:|----|
| 1 | Manual VFX (ItemPropertyVisualEffect) |
| 2 | (Elemental) DamageBonus |
| 4 | (Elemental) DamageBonusVSAlignmentGroup |
| 8 | (Elemental) DamageBonusVSRacialGroup |
| 16 | (Elemental) DamageBonusVSSpecificAlignment |
| 32 | HolyAvenger |
| 64 | VampiricRegeneration |
| 128 | OnHitLevelDrain |
| 256 | OnHitVorpal |
| 512 | OnHitWounding |
| 1024 | (Good/Evil) DamageBonusVSAlignmentGroup |
| 2048 | (Good/Evil) AttackBonusVSAlignmentGroup |
| 4096 | (Good/Evil) EnhancementBonusVSAlignmentGroup |
| 8192 | (Good/Evil) DamageBonusVSSpecificAlignment |
| 16384 | (Good/Evil) AttackBonusVSSpecificAlignment |
| 32768 | (Good/Evil) EnhancementBonusVSSpecificAlignment |

Some values for convenience:

| Value | Description |
|---:|----|
| 30 | All Elemental Damage Bonus |
| 896 | All OnHit Properties |
| 7168 | All Good/Evil vs AlignmentGroup |
| 57344 | All Good/Evil vs SpecificAlignment |
| 65535 | Hide All VFX |

## NWNX_TWEAKS_FAST_ITEM_REPOSITORY_FIND_POSITION

Finding a free spot for an item in a store, container or inventory is quadratic in the number of items. With this tweak it is linear, and items land in the same cells. Calls from scripts, and a repository with no room (Lost Items handling), still run the game's own code.

## NWNX_TWEAKS_FIX_TRIGGER_POINT_TEST

The game decides whether a point is inside a trigger by counting how often a line going north from the point crosses the trigger's edges. A corner exactly on that line can be counted twice, so a point straight south of a corner (same x) can get the wrong answer: outside a trigger below its bottom corner reads as inside, inside it below its top corner reads as outside. The game uses this test when creatures walk into and out of triggers and for use ranges, and `NWNX_Object_GetPositionIsInTrigger()` uses it too.

This tweak replaces the test with one that counts every corner correctly, and is two to three times faster. Other points get the same answer as before, apart from points within float rounding of an edge.

## NWNX_TWEAKS_CHARLIST_SORT_BY_LAST_PLAYED_DATE

Warning: This tweak will disable savegame characters getting sent to the client. If you are using multiplayer savegames do not use this tweak!

## NWNX_TWEAKS_FIX_SKILL_CHECK_DISPLAY

The skill check message only has room for a DC up to 127 and a skill modifier from -128 to 127, so a lock or trap with DC 200 shows as DC 72 in the combat log. The check itself uses the real values. With this tweak, a skill check that doesn't fit is sent as feedback text built from the same TLK strings and name colours as the client's line, with the real numbers. All other skill checks are unchanged, and the Feedback plugin can still hide them.

## NWNX_TWEAKS_FIX_CP1252_FROM_UTF8

The engine stores text as cp1252 and converts it to UTF-8 for json. The conversion to UTF-8 is correct, but the way back treats cp1252 as Latin-1: a character above U+00FF becomes `?`. That loses 27 characters cp1252 has at 0x80-0x9F, including ’ “ ” – — € and …. Everything that reads text from json is affected: JsonGetString(), JsonToObject() and NUI binds (JsonDump() escapes them and is not affected).

The engine converts both ways correctly when the module has an `encoding.2da`. This tweak gives the engine the cp1252 table whenever there is no `encoding.2da` and the server's locale is cp1252. A module's own `encoding.2da` still takes precedence. The server log says which one is in use after each module load.

Without the tweak, U+0080-U+009F come back as bytes 0x80-0x9F, and some tools write ’ as U+0092. With the tweak, they still come back as those bytes.
