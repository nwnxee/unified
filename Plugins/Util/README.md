@page util Readme
@ingroup util 

Provide various utility functions that don't have a better home

## Environment Variables

| Variable Name | Value | Default | Notes |
| ------------- | :---: | ------- | ----- |
| `NWNX_UTIL_PRE_MODULE_START_SCRIPT` | string | Unset | Allows you to set a NWScript that runs before the OnModuleLoad event
| `NWNX_UTIL_PRE_MODULE_START_SCRIPT_CHUNK` | string | Unset | Allows you to set a NWScript Chunk that runs before the OnModuleLoad event
| `NWNX_UTIL_FIFO_DIR` | string | UserDirectory/fifo | Folder for the named pipes of `NWNX_Util_ReadFifo()` and `NWNX_Util_WriteFifo()`
