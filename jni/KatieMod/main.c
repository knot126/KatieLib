#include <yiploader/yiploader.h>

#include "log.h"
#include "smash_hit/smashhit.h"

/* Shim-wide globals. I have nowhere else to put these. */
struct android_app *gApp;
Leaf *gLeaf;
Game **gGamePtr;
void *gLibAndroid;
void *gLibC;
const char *gGameName;
const char *gPackageCodePath;
char *gPackageName;
YipModInit *gInfo;

typedef const char *(*ModuleInitFunc)(void);

/* Sub-mod init functions */
const char *KNInitLuaUpgrade(void);
const char *KNInitLua(void);
const char *KNInitDatabase(void);
const char *KNInitAntitamper(void);
const char *KNInitOverlay(void);
const char *KNInitShutdown(void);
const char *KNInitKeyboard(void);
const char *KNInitEvents(void);
const char *KNInitCoexistance(void);

ModuleInitFunc submod_init_functions[] = {
#ifdef ANDROID
	KNInitLuaUpgrade,
#endif
	KNInitLua,
	KNInitDatabase,
#ifdef ANDROID
	KNInitAntitamper,
	KNInitOverlay,
#endif
	KNInitShutdown,
	KNInitKeyboard,
	KNInitEvents,
	KNInitCoexistance,
	NULL,
};

const char *kaite_init_globals(void) {
	/**
	 * Initialise some core stuff the mod needs.
	 */
	
	LogI("Setup globals");
	
	gApp = gInfo->app;
	gLeaf = gInfo->leaf;
	gGameName = "smashhit";
	char *KNGetPackageName(void);
	gPackageName = KNGetPackageName();
	
	LogI("libandroid.so");
	
#ifdef ANDROID
	gLibAndroid = dlopen("libandroid.so", RTLD_NOW | RTLD_GLOBAL);
	
	if (!gLibAndroid) {
		return "Loading libandroid.so failed";
	}
	
	LogI("libc.so");
	
	gLibC = dlopen("libc.so", RTLD_NOW | RTLD_GLOBAL);
	
	if (!gLibC) {
		return "Loading libc.so failed";
	}
#endif
	
	LogI("gGamePtr");
	
	LogI("YipLookupSymbol = <%p>\nAddr of ptr = <%p>", YipLookupSymbol, &YipLookupSymbol);
	
	gGamePtr = YipLookupSymbol("gGame");
	
	if (!gGamePtr) {
		return "Failed to find address of gGame";
	}
	
	LogI("Return from katie globals");
	
	return NULL;
}


int mod_init(YipModInit *info) {
	gInfo = info;
	
	const char *err = NULL;
	
	LogI("its purple time");
	
	if ((err = kaite_init_globals())) {
		LogE("%s", err);
		return -1;
	}
	
	LogI("Start submod init");
	
	// Init sub-mods
	for (size_t i = 0; submod_init_functions[i] != NULL; i++) {
		LogI("Want to init submodule at index %zu", i);
		
		const char *status = (submod_init_functions[i])();
		
		if (status) {
			LogF("KatieLib submodule at index %zu failed to load: %s", i, status);
			abort();
		}
	}
	
	return 0;
}
