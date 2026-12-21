#ifdef ANDROID
#include "../extern/android_native_app_glue.h"
#include <android/log.h>
#else
#include <stdio.h>
#endif

#include "lua_utils.h"
#include "../util.h"

#ifndef ANDROID
#define ANDROID_LOG_INFO 0
#define ANDROID_LOG_WARN 1
#define ANDROID_LOG_ERROR 2
#endif

// LOG
int knLog(lua_State *script) {
	/**
	 * knLog((string) message)
	 * knLog((enum) level, (string) message)
	 * 
	 * Log a message to the android debug log
	 */
	
	int args = lua_gettop(script);
	
	if (args < 1 || args > 2) {
		return luaL_error(script, "Invalid number of arguments");
	}
	
	const char *msg = lua_tostring(script, args);
	
	int level = (args == 2) ? lua_tointeger(script, 1) : ANDROID_LOG_INFO;
	
	if (msg) {
#ifdef ANDROID
		__android_log_write(level, KN_GAME_STRING, msg);
#else
		printf("[%d] %s\n", level, msg);
#endif
	}
	else {
		return luaL_error(script, "Message is NULL");
	}
	
	return 0;
}
// END LOG

int knEnableLog(lua_State *script) {
	lua_register(script, "knLog", knLog);
	lua_pushinteger(script, ANDROID_LOG_INFO); lua_setglobal(script, "LOG_INFO");
	lua_pushinteger(script, ANDROID_LOG_WARN); lua_setglobal(script, "LOG_WARN");
	lua_pushinteger(script, ANDROID_LOG_ERROR); lua_setglobal(script, "LOG_ERROR");
	
	return 0;
}
