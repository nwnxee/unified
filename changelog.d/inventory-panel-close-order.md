### Fixed
- Tweaks: `NWNX_TWEAKS_FIX_INVENTORY_PANEL_OWNER_CRASH` closes the panel before the player's object update instead of while it is written, which threw away the update: a creature that left the game while a player had its inventory open stayed on that player's screen.
