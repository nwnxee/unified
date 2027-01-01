### Fixed
- Watchcat: a stall report now gives the real length of the stall (it always said about `STALL_MSEC`), and names the NWScript script stack (resref and `OBJECT_SELF` per recursion level) the main thread was in, also when the stall kills the server.
