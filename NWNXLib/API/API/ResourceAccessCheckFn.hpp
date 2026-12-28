#pragma once
#include "nwn_api.hpp"

#include "RESTYPE.hpp"

struct CExoKeyTable;
struct CResRef;

using ResourceAccessCheckFn = bool (*)(CExoKeyTable *, const CResRef &, RESTYPE);
