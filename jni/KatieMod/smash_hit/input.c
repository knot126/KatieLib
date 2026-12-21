/**
 * Get touchscreen input
 */

#ifdef ANDROID
#include <android/native_activity.h>
#include <android/input.h>
#endif

#include <math.h>
#include "../util.h"
#include "../common/lua_utils.h"

#define gInput (gGame->input)

int (*QiInput_getTouchCount)(QiInput *this);
bool (*QiInput_hasTouch)(QiInput *this, int index);
int (*QiInput_getTouchPosX)(QiInput *this, int index);
int (*QiInput_getTouchPosY)(QiInput *this, int index);
bool (*QiInput_wasTouchPressed)(QiInput *this, int index);
bool (*QiInput_wasTouchReleased)(QiInput *this, int index);

bool (*QiInput_isKeyDown)(QiInput *this, int key);
bool (*QiInput_wasKeyPressed)(QiInput *this, int key);
bool (*QiInput_wasKeyReleased)(QiInput *this, int key);
void (*QiInput_registerKeyDown)(QiInput *this, int key);
void (*QiInput_registerKeyUp)(QiInput *this, int key);

int (*QiInput_getMousePosX)(QiInput *this);
int (*QiInput_getMousePosY)(QiInput *this);
void (*QiInput_registerMousePos)(QiInput *this, int x, int y);

bool (*QiInput_isButtonDown)(QiInput *this, int button);
bool (*QiInput_wasButtonPressed)(QiInput *this, int button);
bool (*QiInput_wasButtonReleased)(QiInput *this, int button);
void (*QiInput_registerButtonDown)(QiInput *this, int button);
void (*QiInput_registerButtonUp)(QiInput *this, int button);

/******************************************************************************
 * TOUCH
 ******************************************************************************/

int knGetTouchCount(lua_State *L) {
	lua_pushinteger(L, QiInput_getTouchCount(gInput));
	return 1;
}

int knHasTouch(lua_State *L) {
	lua_pushboolean(L, QiInput_hasTouch(gInput, lua_tointeger(L, 1)));
	return 1;
}

int knGetTouchPos(lua_State *L) {
	int i = lua_tointeger(L, 1);
	int x = QiInput_getTouchPosX(gInput, i);
	int y = QiInput_getTouchPosY(gInput, i);
	lua_pushinteger(L, x);
	lua_pushinteger(L, y);
	return 2;
}

int knWasTouchPressed(lua_State *L) {
	lua_pushboolean(L, QiInput_wasTouchPressed(gInput, lua_tointeger(L, 1)));
	return 1;
}

int knWasTouchReleased(lua_State *L) {
	lua_pushboolean(L, QiInput_wasTouchReleased(gInput, lua_tointeger(L, 1)));
	return 1;
}

/******************************************************************************
 * KEYBOARD
 ******************************************************************************/

enum {
	KN_KEY_ESCAPE             = 0x100, // not really known but closes dev menu
	KN_KEY_BACKSPACE          = 0x101,
	KN_KEY_DELETE             = 0x102,
	KN_KEY_TAB                = 0x103, // not actually known, toggles dev menu
	KN_KEY_ALT                = 0x104, // made up for katielib
	KN_KEY_SHIFT              = 0x105, // made up for katielib
	KN_KEY_META               = 0x106, // made up for katielib
	KN_KEY_UP_ARROW           = 0x107, // guess
	KN_KEY_DOWN_ARROW         = 0x108, // guess
	KN_KEY_LEFT_ARROW         = 0x109,
	KN_KEY_RIGHT_ARROW        = 0x10a,
	KN_KEY_CONTROL            = 0x10b,
	KN_KEY_HOME               = 0x10c,
	KN_KEY_END                = 0x10d,
	KN_KEY_MENU               = 0x10e, // made up for katielib
};

int knGetKey(lua_State *L, int index) {
	const int t = lua_type(L, index);
	
	switch (t) {
		case LUA_TNUMBER: {
			return lua_tointeger(L, index);
		}
		case LUA_TSTRING: {
			const char *s = lua_tostring(L, index);
			return s[0];
		}
		default: {
			return 0;
		}
	}
}

int knIsKeyDown(lua_State *L) {
	lua_pushboolean(L, QiInput_isKeyDown(gInput, knGetKey(L, 1)));
	return 1;
}

int knWasKeyPressed(lua_State *L) {
	lua_pushboolean(L, QiInput_wasKeyPressed(gInput, knGetKey(L, 1)));
	return 1;
}

int knWasKeyReleased(lua_State *L) {
	lua_pushboolean(L, QiInput_wasKeyReleased(gInput, knGetKey(L, 1)));
	return 1;
}

int knRegisterKeyDown(lua_State *L) {
	QiInput_registerKeyDown(gInput, knGetKey(L, 1));
	return 0;
}

int knRegisterKeyUp(lua_State *L) {
	QiInput_registerKeyUp(gInput, knGetKey(L, 1));
	return 0;
}

/******************************************************************************
 * MOUSE
 ******************************************************************************/

int knGetMousePos(lua_State *L) {
	int x = QiInput_getMousePosX(gInput);
	int y = QiInput_getMousePosY(gInput);
	lua_pushinteger(L, x);
	lua_pushinteger(L, y);
	return 2;
}

int knCaptureMouse(lua_State *L) {
	KNCaptureMouse(lua_toboolean(L, 1));
	return 0;
}

struct MouseDelta {
	int x, y;
} gMouseDelta;

int knGetMouseDelta(lua_State *L) {
	lua_pushinteger(L, gMouseDelta.x);
	lua_pushinteger(L, gMouseDelta.y);
	gMouseDelta.x = 0;
	gMouseDelta.y = 0;
	return 2;
}

/******************************************************************************
 * BUTTONS
 ******************************************************************************/

enum {
	KN_BUTTON_PRIMARY = 1,
	KN_BUTTON_SECONDARY = 2,
	KN_BUTTON_TERTIARY = 3,
	KN_BUTTON_BACK = 4,
	KN_BUTTON_FORWARD = 5,
};

int knIsButtonDown(lua_State *L) {
	lua_pushboolean(L, QiInput_isButtonDown(gInput, lua_tointeger(L, 1)));
	return 1;
}

int knWasButtonPressed(lua_State *L) {
	lua_pushboolean(L, QiInput_wasButtonPressed(gInput, lua_tointeger(L, 1)));
	return 1;
}

int knWasButtonReleased(lua_State *L) {
	lua_pushboolean(L, QiInput_wasButtonReleased(gInput, lua_tointeger(L, 1)));
	return 1;
}

int knRegisterButtonDown(lua_State *L) {
	QiInput_registerButtonDown(gInput, lua_tointeger(L, 1));
	return 0;
}

int knRegisterButtonUp(lua_State *L) {
	QiInput_registerButtonUp(gInput, lua_tointeger(L, 1));
	return 0;
}

/**
 * Keyboard implementation
 */

#ifdef ANDROID
int32_t (*onInputEvent)(struct android_app* app, AInputEvent* event);

static inline int mapKeyToChar(int32_t keyCode, int32_t meta) {
	// const bool shift = (meta & AMETA_SHIFT_ON) == AMETA_SHIFT_ON;
	
	if (keyCode >= AKEYCODE_0 && keyCode <= AKEYCODE_9) {
		return '0' + (keyCode - AKEYCODE_0);
	}
	else if (keyCode == AKEYCODE_STAR)                       { return '*'; }
	else if (keyCode == AKEYCODE_POUND)                      { return '#'; }
	else if (keyCode >= AKEYCODE_A && keyCode <= AKEYCODE_Z) {
		return 'a' + (keyCode - AKEYCODE_A);
	}
	else if (keyCode == AKEYCODE_COMMA)                      { return ','; }
	else if (keyCode == AKEYCODE_PERIOD)                     { return '.'; }
	else if (keyCode == AKEYCODE_ALT_LEFT || keyCode == AKEYCODE_ALT_RIGHT) {
		return KN_KEY_ALT;
	}
	else if (keyCode == AKEYCODE_SHIFT_LEFT || keyCode == AKEYCODE_SHIFT_RIGHT) {
		return KN_KEY_SHIFT;
	}
	else if (keyCode == AKEYCODE_TAB)                        { return KN_KEY_TAB; }
	else if (keyCode == AKEYCODE_SPACE)                      { return ' '; }
	else if (keyCode == AKEYCODE_ENTER)                      { return '\n'; }
	else if (keyCode == AKEYCODE_DEL)                        { return KN_KEY_BACKSPACE; }
	else if (keyCode == AKEYCODE_GRAVE)                      { return '`'; }
	else if (keyCode == AKEYCODE_MINUS)                      { return '-'; }
	else if (keyCode == AKEYCODE_EQUALS)                     { return '='; }
	else if (keyCode == AKEYCODE_LEFT_BRACKET)               { return '['; }
	else if (keyCode == AKEYCODE_RIGHT_BRACKET)              { return ']'; }
	else if (keyCode == AKEYCODE_BACKSLASH)                  { return '\\'; }
	else if (keyCode == AKEYCODE_SEMICOLON)                  { return ';'; }
	else if (keyCode == AKEYCODE_APOSTROPHE)                 { return '\''; }
	else if (keyCode == AKEYCODE_SLASH)                      { return '/'; }
	else if (keyCode == AKEYCODE_AT)                         { return '@'; }
	else if (keyCode == AKEYCODE_PLUS)                       { return '+'; }
	else if (keyCode == AKEYCODE_MENU)                       { return KN_KEY_MENU; }
	else if (keyCode == AKEYCODE_ESCAPE)                     { return KN_KEY_ESCAPE; } 
	else if (keyCode == AKEYCODE_FORWARD_DEL)                { return KN_KEY_DELETE; }
	else if (keyCode == AKEYCODE_CTRL_LEFT || keyCode == AKEYCODE_CTRL_RIGHT) {
		return KN_KEY_CONTROL;
	}
	else if (keyCode == AKEYCODE_META_LEFT || keyCode == AKEYCODE_META_RIGHT) {
		return KN_KEY_META;
	}
	else if (keyCode == AKEYCODE_DPAD_UP)                    { return KN_KEY_UP_ARROW; }
	else if (keyCode == AKEYCODE_DPAD_DOWN)                  { return KN_KEY_DOWN_ARROW; }
	else if (keyCode == AKEYCODE_DPAD_LEFT)                  { return KN_KEY_LEFT_ARROW; }
	else if (keyCode == AKEYCODE_DPAD_RIGHT)                 { return KN_KEY_RIGHT_ARROW; }
	else if (keyCode == AKEYCODE_MOVE_HOME)                  { return KN_KEY_HOME; }
	else if (keyCode == AKEYCODE_MOVE_END)                   { return KN_KEY_END; }
	else if (keyCode >= AKEYCODE_NUMPAD_0 && keyCode <= AKEYCODE_NUMPAD_9) {
		return '0' + (keyCode - AKEYCODE_NUMPAD_0);
	}
	else {
		return 0;
	}
}

#if 0
static inline int mapActionToMouseButton(int action) {
	if      (action & AMOTION_EVENT_BUTTON_PRIMARY)   { return KN_BUTTON_PRIMARY; }
	else if (action & AMOTION_EVENT_BUTTON_SECONDARY) { return KN_BUTTON_SECONDARY; }
	else if (action & AMOTION_EVENT_BUTTON_TERTIARY)  { return KN_BUTTON_TERTIARY; }
	else if (action & AMOTION_EVENT_BUTTON_BACK)      { return KN_BUTTON_BACK; }
	else if (action & AMOTION_EVENT_BUTTON_FORWARD)   { return KN_BUTTON_FORWARD; }
	else { return 0; }
}
#endif

static int32_t onInputEventHook(struct android_app* app, AInputEvent* event) {
	static QiInput *gAndroidInput;
	
	if (!gAndroidInput) { gAndroidInput = YipLookupSymbol("gAndroidInput"); }
	
	const uint32_t source = AInputEvent_getSource(event);
	const uint32_t type = AInputEvent_getType(event);
	
	if (type == AINPUT_EVENT_TYPE_KEY && source == AINPUT_SOURCE_KEYBOARD) {
		const int32_t keycode = AKeyEvent_getKeyCode(event);
		const int32_t action = AKeyEvent_getAction(event);
		const int32_t meta = AKeyEvent_getMetaState(event);
		const int key = mapKeyToChar(keycode, meta);
		
		if (!key) {
			return 0;
		}
		
		switch (action) {
			case AKEY_EVENT_ACTION_DOWN: {
				QiInput_registerKeyDown(gAndroidInput, key);
				break;
			}
			case AKEY_EVENT_ACTION_UP: {
				QiInput_registerKeyUp(gAndroidInput, key);
				break;
			}
		}
		
		return 1;
	}
	else if (type == AINPUT_EVENT_TYPE_MOTION &&
		(source == AINPUT_SOURCE_MOUSE)) { //|| source == AINPUT_SOURCE_MOUSE_RELATIVE)) {
		const int32_t action = AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_MASK;
		const int32_t pointer_index = (AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> 8;
		// Only available in API level 33 and later :/
		// const int32_t button = mapActionToMouseButton(AMotionEvent_getActionButton(event));
		const int32_t button = KN_BUTTON_PRIMARY;
		const int32_t x = (int32_t) AMotionEvent_getX(event, pointer_index);
		const int32_t y = (int32_t) AMotionEvent_getY(event, pointer_index);
		
		// HACK: This is a hack for more reliable mouse deltas for e.g. cameras
		// and stuff.
		gMouseDelta.x += x;
		gMouseDelta.y += y;
		
		switch (action) {
			case AMOTION_EVENT_ACTION_DOWN:
			// case AMOTION_EVENT_ACTION_BUTTON_PRESS:
			case AMOTION_EVENT_ACTION_POINTER_DOWN: {
				if (button) { QiInput_registerButtonDown(gAndroidInput, button); }
				QiInput_registerMousePos(gAndroidInput, x, y);
				break;
			}
			case AMOTION_EVENT_ACTION_CANCEL:
			case AMOTION_EVENT_ACTION_UP:
			// case AMOTION_EVENT_ACTION_BUTTON_RELEASE:
			case AMOTION_EVENT_ACTION_POINTER_UP: {
				if (button) { QiInput_registerButtonUp(gAndroidInput, button); }
				QiInput_registerMousePos(gAndroidInput, x, y);
				break;
			}
			case AMOTION_EVENT_ACTION_MOVE:
			case AMOTION_EVENT_ACTION_HOVER_MOVE:
			case AMOTION_EVENT_ACTION_HOVER_ENTER:
			case AMOTION_EVENT_ACTION_HOVER_EXIT:
			case AMOTION_EVENT_ACTION_OUTSIDE:
			case AMOTION_EVENT_ACTION_SCROLL: {
				QiInput_registerMousePos(gAndroidInput, x, y);
				break;
			}
			default: {
				QiInput_registerMousePos(gAndroidInput, x, y);
			}
		}
		
		return 1;
	}
	else {
		return onInputEvent(app, event);
	}
}
#endif

int knEnableInput(lua_State *L) {
	// Touch
	knRegisterFunc(L, knGetTouchCount);
	knRegisterFunc(L, knHasTouch);
	knRegisterFunc(L, knGetTouchPos);
	knRegisterFunc(L, knWasTouchPressed);
	knRegisterFunc(L, knWasTouchReleased);
	
	// Keyboard
	knRegisterFunc(L, knIsKeyDown);
	knRegisterFunc(L, knWasKeyPressed);
	knRegisterFunc(L, knWasKeyReleased);
	knRegisterFunc(L, knRegisterKeyDown);
	knRegisterFunc(L, knRegisterKeyUp);
	
	// Mouse
	knRegisterFunc(L, knGetMousePos);
	knRegisterFunc(L, knCaptureMouse);
	knRegisterFunc(L, knGetMouseDelta);
	
	// Buttons
	knRegisterFunc(L, knIsButtonDown);
	knRegisterFunc(L, knWasButtonPressed);
	knRegisterFunc(L, knWasButtonReleased);
	knRegisterFunc(L, knRegisterButtonDown);
	knRegisterFunc(L, knRegisterButtonUp);
	
#ifdef ANDROID
	// Key codes
	knLuaPushEnum(L, KN_KEY_ESCAPE);
	knLuaPushEnum(L, KN_KEY_BACKSPACE);
	knLuaPushEnum(L, KN_KEY_DELETE);
	knLuaPushEnum(L, KN_KEY_TAB);
	knLuaPushEnum(L, KN_KEY_ALT);
	knLuaPushEnum(L, KN_KEY_SHIFT);
	knLuaPushEnum(L, KN_KEY_META);
	knLuaPushEnum(L, KN_KEY_UP_ARROW);
	knLuaPushEnum(L, KN_KEY_DOWN_ARROW);
	knLuaPushEnum(L, KN_KEY_LEFT_ARROW);
	knLuaPushEnum(L, KN_KEY_RIGHT_ARROW);
	knLuaPushEnum(L, KN_KEY_CONTROL);
	knLuaPushEnum(L, KN_KEY_HOME);
	knLuaPushEnum(L, KN_KEY_END);
	knLuaPushEnum(L, KN_KEY_MENU);
	
	// Button codes
	knLuaPushEnum(L, KN_BUTTON_PRIMARY);
#endif
	
	return 0;
}

// #define INPUT_EVENT_HANDLER_ADDRESS 0x45b68

#ifdef ANDROID
#ifndef INPUT_EVENT_HANDLER_ADDRESS
void (*QiInput_registerBegin)(QiInput *self);
bool keyboardInputInstalled = false;

void QiInput_registerBegin_hook(QiInput *self) {
	/**
	 * HACK: We need to hook only *after* the function is set in the struct :(
	 * It would be better to hook in ALooper_pollAll() so we have it hooked on
	 * the very first frame but Leaf doesn't support PLT hooks yet even though
	 * that's planned.
	 */
	
	QiInput_registerBegin(self);
	void *fp = gInfo->app->onInputEvent;
	
	if (!keyboardInputInstalled && fp) {
		onInputEvent = YipHookFunctionPointer(fp, onInputEventHook, false);
		keyboardInputInstalled = true;
	}
}
#endif
#endif

const char *KNInitKeyboard(void) {
	// Functions from QiInput we need
	QiInput_getTouchCount = YipLookupSymbol("_ZNK7QiInput13getTouchCountEv");
	QiInput_hasTouch = YipLookupSymbol("_ZNK7QiInput8hasTouchEi");
	QiInput_getTouchPosX = YipLookupSymbol("_ZNK7QiInput12getTouchPosXEi");
	QiInput_getTouchPosY = YipLookupSymbol("_ZNK7QiInput12getTouchPosYEi");
	QiInput_wasTouchPressed = YipLookupSymbol("_ZNK7QiInput15wasTouchPressedEi");
	QiInput_wasTouchReleased = YipLookupSymbol("_ZNK7QiInput16wasTouchReleasedEi");
	
	QiInput_isKeyDown = YipLookupSymbol("_ZNK7QiInput9isKeyDownEi");
	QiInput_wasKeyPressed = YipLookupSymbol("_ZNK7QiInput13wasKeyPressedEi");
	QiInput_wasKeyReleased = YipLookupSymbol("_ZNK7QiInput14wasKeyReleasedEi");
	QiInput_registerKeyDown = YipLookupSymbol("_ZN7QiInput15registerKeyDownEi");
	QiInput_registerKeyUp = YipLookupSymbol("_ZN7QiInput13registerKeyUpEi");
	
	QiInput_getMousePosX = YipLookupSymbol("_ZNK7QiInput12getMousePosXEv");
	QiInput_getMousePosY = YipLookupSymbol("_ZNK7QiInput12getMousePosYEv");
	QiInput_registerMousePos = YipLookupSymbol("_ZN7QiInput16registerMousePosEii");
	
	QiInput_isButtonDown = YipLookupSymbol("_ZNK7QiInput12isButtonDownEi");
	QiInput_wasButtonPressed = YipLookupSymbol("_ZNK7QiInput16wasButtonPressedEi");
	QiInput_wasButtonReleased = YipLookupSymbol("_ZNK7QiInput17wasButtonReleasedEi");
	QiInput_registerButtonDown = YipLookupSymbol("_ZN7QiInput18registerButtonDownEi");
	QiInput_registerButtonUp = YipLookupSymbol("_ZN7QiInput16registerButtonUpEi");
	
#ifdef ANDROID
#ifdef INPUT_EVENT_HANDLER_ADDRESS
	onInputEvent = YipHookFunctionAt(INPUT_EVENT_HANDLER_ADDRESS, onInputEventHook, false);
#else
	QiInput_registerBegin = YipHookFunction("_ZN7QiInput13registerBeginEv", QiInput_registerBegin_hook, false);
#endif
#endif
	return NULL;
}
