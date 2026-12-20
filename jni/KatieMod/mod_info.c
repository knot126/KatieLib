// Automatically generated information about this modification.
#define YIPLOADER_NO_FUNCTION_POINTERS
#include <yiploader/yiploader.h>
#undef YIPLOADER_NO_FUNCTION_POINTERS

#include "version.h"

YipModInfo yiploader_version = {
	.name = "YipLoader",
	.version = 2,
};

YipModInfo mod_info = {
	.name = "KatieLib",
	.author = "knot126",
	.description = "Support for KnShim features when using YipLoader with supported games",
	.game = "smashhit",
	.version = SHIM_VERSION_INT,
	.assumes = &yiploader_version,
	.conflicts = NULL,
};

// This include is needed so you can use the YipLoader APIs
#include <yiploader/yipstub.h>
