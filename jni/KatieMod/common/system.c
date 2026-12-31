#include "lua_utils.h"
#include "../version.h"
#include "../util.h"

char *gAndroidInternalDataPath;
char *gAndroidExternalDataPath;

int knSystemAbi(lua_State *script) {
	/**
	 * abi = knSystemAbi()
	 * 
	 * Return the system ABI/CPU architecture as a string.
	 * 
	 * * ARMv7 is "armeabi-v7a"
	 * * ARMv8 is "arm64-v8a"
	 * * x86 is "x86"
	 * * Anything else returns "unknown"
	 */
	
	lua_pushstring(script, KN_ARCH_STRING);
	return 1;
}

int knSystemName(lua_State *script) {
	/**
	 * os_name = knSystemName()
	 * 
	 * Return the name of the current OS.
	 * 
	 * - Android is "android"
	 * - Windows is "windows"
	 * - Linux is "linux"
	 */
	
	lua_pushstring(script, KN_OS_STRING);
	return 1;
}

int knIsOnPC(lua_State *script) {
	/**
	 * Return true if the current platform is a PC platform.
	 */
	
	lua_pushboolean(script, KN_IS_PC);
	return 1;
}

int knGetShimVersion(lua_State *script) {
	lua_pushstring(script, SHIM_VERSION);
	return 1;
}

int knGetAppVersion(lua_State *script) {
	char buf[256];
	
	if (KNGetAppVersion(buf, sizeof buf)) {
		lua_pushstring(script, buf);
	}
	else {
		lua_pushnil(script);
	}
	
	return 1;
}

int knGetAppSdk(lua_State *script) {
	lua_pushinteger(script, KNGetAppSDK());
	return 1;
}

int knGetDeviceSdk(lua_State *script) {
	lua_pushinteger(script, KNGetDeviceSDK());
	return 1;
}

int knGetInternalDataPath(lua_State *script) {
	lua_pushstring(script, gAndroidInternalDataPath);
	return 1;
}

int knGetExternalDataPath(lua_State *script) {
	lua_pushstring(script, gAndroidExternalDataPath);
	return 1;
}

int knAccquireMulticastLock(lua_State *script) {
	lua_pushboolean(script, KNAccquireMulticastLock());
	return 1;
}

int knInclude(lua_State *script) {
	/**
	 * Include a lua script from the APK assets directory.
	 */
	
	const char * const path = lua_tostring(script, 1);
	char *data = NULL;
	size_t size = 0;
	
	if (!path) {
		return luaL_error(script, "path to script is null or not a string");
	}
	
	bool success = KNLoadAsset(path, (void**)&data, &size);
	
	if (success) {
		int lerror = (luaL_loadbuffer(script, data, size, path) || lua_pcall(script, 0, LUA_MULTRET, 0));
		
		free(data);
		
		// If there is an error present within dostring, it will have been
		// pushed to the top of the stack, so just throw it after freeing our
		// buffer.
		if (lerror != 0) {
			return lua_error(script);
		}
	}
	else {
		return luaL_error(script, "failed to load script %s", path);
	}
	
	return lua_gettop(script) - 1;
}

int knEnableSystem(lua_State *script) {
	knRegisterFunc(script, knSystemAbi);
	knRegisterFunc(script, knSystemName);
	knRegisterFunc(script, knIsOnPC);
	knRegisterFunc(script, knGetShimVersion);
	knRegisterFunc(script, knGetAppVersion);
	knRegisterFunc(script, knGetAppSdk);
	knRegisterFunc(script, knGetDeviceSdk);
	knRegisterFunc(script, knGetInternalDataPath);
	knRegisterFunc(script, knGetExternalDataPath);
	knRegisterFunc(script, knAccquireMulticastLock);
	knRegisterFunc(script, knInclude);
	
	luaL_dostring(script,
		"__KN_LOADED_MODULES = {}\n"
		"function knInstall(module)\n"
		"    if init==nil then error('Main script not loaded while trying to install ' .. module .. '.') end\n"
		"    for i, v in ipairs(__KN_LOADED_MODULES) do if module == v then return end end\n"
		"    knInclude('libraries/' .. module .. '.lua')\n"
		"    __KN_LOADED_MODULES[#__KN_LOADED_MODULES + 1] = module\n"
		"end\n"
		"function knRequire(module)\n"
		"    for i, v in ipairs(__KN_LOADED_MODULES) do if module == v then return end end\n"
		"    error('Required module ' .. module .. ' is not loaded.')\n"
		"end\n"
	);
	
	return 0;
}
