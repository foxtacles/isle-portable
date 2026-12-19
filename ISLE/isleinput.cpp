#define INITGUID

#include "isleinput.h"

#include "realtime/matrix4d.inl.h"
#include "realtime/vectorlength.inl.h"
#include "realtime/orientableroi.h"

#include "3dmanager/lego3dmanager.h"
#include "isleapp.h"
#include "legoeventnotificationparam.h"
#include "legoinputdevices.h"
#include "legoinputmanager.h"
#include "legomain.h"
#include "legovideomanager.h"
#include "misc.h"
#include "mxutilities.h"
#include "platform/platform.h"

#include <array>
#include <miniwin/miniwindevice.h>
#include <utility>
#include <vec.h>

#ifdef __EMSCRIPTEN__
#include "emscripten/window.h"
#endif

static MxFloat g_lastJoystickMouseX = 0;
static MxFloat g_lastJoystickMouseY = 0;
static MxFloat g_lastMouseX = 320;
static MxFloat g_lastMouseY = 240;
static MxBool g_mouseWarped = FALSE;

bool g_dpadUp = false;
bool g_dpadDown = false;
bool g_dpadLeft = false;
bool g_dpadRight = false;

static MxS32 g_cpadX = 0;
static MxS32 g_cpadY = 0;
static MxS32 g_cstickX = 0;
static MxS32 g_cstickY = 0;

IDirect3DRMMiniwinDevice* GetD3DRMMiniwinDevice()
{
	LegoVideoManager* videoManager = LegoOmni::GetInstance()->GetVideoManager();
	if (!videoManager) {
		return nullptr;
	}
	Lego3DManager* lego3DManager = videoManager->Get3DManager();
	if (!lego3DManager) {
		return nullptr;
	}
	Lego3DView* lego3DView = lego3DManager->GetLego3DView();
	if (!lego3DView) {
		return nullptr;
	}
	Tgl::Device* tglDevice = lego3DView->GetDevice();
	if (!tglDevice) {
		return nullptr;
	}
	IDirect3DRMDevice2* d3drmdev = *(IDirect3DRMDevice2**) tglDevice->ImplementationDataPtr();
	if (!d3drmdev) {
		return nullptr;
	}
	IDirect3DRMMiniwinDevice* d3drmMiniwinDev = nullptr;
	if (!SUCCEEDED(d3drmdev->QueryInterface(IID_IDirect3DRMMiniwinDevice, (void**) &d3drmMiniwinDev))) {
		return nullptr;
	}
	return d3drmMiniwinDev;
}

static SDL_GamepadButton GetGamepadClickButton(SDL_JoystickID p_joystickID)
{
	SDL_Gamepad* gamepad = SDL_GetGamepadFromID(p_joystickID);
	if (gamepad && SDL_GetGamepadButtonLabel(gamepad, SDL_GAMEPAD_BUTTON_EAST) == SDL_GAMEPAD_BUTTON_LABEL_A) {
		return SDL_GAMEPAD_BUTTON_EAST;
	}
	return SDL_GAMEPAD_BUTTON_SOUTH;
}

static void ShowSystemCursor()
{
	SDL_ShowCursor();
	g_isle->SetDrawCursor(FALSE);
	if (VideoManager()) {
		VideoManager()->SetCursorBitmap(NULL);
	}
}

static void HideSystemCursorForTouch()
{
	SDL_HideCursor();
	g_isle->SetDrawCursor(FALSE);
	if (VideoManager()) {
		VideoManager()->SetCursorBitmap(NULL);
	}
}

MxU8 IsleInput::TranslateKeycodeToVirtualKey(SDL_Keycode p_key)
{
	if (p_key >= SDLK_A && p_key <= SDLK_Z) {
		return 'A' + (p_key - SDLK_A);
	}

	if (p_key >= SDLK_0 && p_key <= SDLK_9) {
		return '0' + (p_key - SDLK_0);
	}

	if (p_key >= SDLK_F1 && p_key <= SDLK_F12) {
		return VK_F1 + (p_key - SDLK_F1);
	}

	if (p_key >= SDLK_F13 && p_key <= SDLK_F24) {
		return VK_F13 + (p_key - SDLK_F13);
	}

	if (p_key >= SDLK_KP_1 && p_key <= SDLK_KP_9) {
		return VK_NUMPAD1 + (p_key - SDLK_KP_1);
	}

	if (p_key >= 0xc0 && p_key <= 0xff) {
		return p_key;
	}

	switch (p_key) {
	case SDLK_BACKSPACE:
		return VK_BACK;
	case SDLK_TAB:
		return VK_TAB;
	case SDLK_CLEAR:
		return VK_CLEAR;
	case SDLK_RETURN:
	case SDLK_KP_ENTER:
		return VK_RETURN;
	case SDLK_LSHIFT:
	case SDLK_RSHIFT:
		return VK_SHIFT;
	case SDLK_LCTRL:
	case SDLK_RCTRL:
		return VK_CONTROL;
	case SDLK_LALT:
	case SDLK_RALT:
		return VK_MENU;
	case SDLK_PAUSE:
		return VK_PAUSE;
	case SDLK_CAPSLOCK:
		return VK_CAPITAL;
	case SDLK_ESCAPE:
		return VK_ESCAPE;
	case SDLK_SPACE:
		return VK_SPACE;
	case SDLK_PAGEUP:
		return VK_PRIOR;
	case SDLK_PAGEDOWN:
		return VK_NEXT;
	case SDLK_END:
		return VK_END;
	case SDLK_HOME:
		return VK_HOME;
	case SDLK_LEFT:
		return VK_LEFT;
	case SDLK_UP:
		return VK_UP;
	case SDLK_RIGHT:
		return VK_RIGHT;
	case SDLK_DOWN:
		return VK_DOWN;
	case SDLK_SELECT:
		return VK_SELECT;
	case SDLK_EXECUTE:
		return VK_EXECUTE;
	case SDLK_PRINTSCREEN:
		return VK_SNAPSHOT;
	case SDLK_INSERT:
		return VK_INSERT;
	case SDLK_DELETE:
		return VK_DELETE;
	case SDLK_HELP:
		return VK_HELP;
	case SDLK_LGUI:
		return VK_LWIN;
	case SDLK_RGUI:
		return VK_RWIN;
	case SDLK_APPLICATION:
		return VK_APPS;
	case SDLK_KP_0:
		return VK_NUMPAD0;
	case SDLK_KP_MULTIPLY:
		return VK_MULTIPLY;
	case SDLK_KP_PLUS:
		return VK_ADD;
	case SDLK_KP_MINUS:
		return VK_SUBTRACT;
	case SDLK_KP_PERIOD:
		return VK_DECIMAL;
	case SDLK_KP_DIVIDE:
		return VK_DIVIDE;
	case SDLK_NUMLOCKCLEAR:
		return VK_NUMLOCK;
	case SDLK_SCROLLLOCK:
		return VK_SCROLL;
	case SDLK_SEMICOLON:
		return VK_OEM_1;
	case SDLK_EQUALS:
	case SDLK_PLUS:
		return VK_OEM_PLUS;
	case SDLK_COMMA:
		return VK_OEM_COMMA;
	case SDLK_MINUS:
		return VK_OEM_MINUS;
	case SDLK_PERIOD:
		return VK_OEM_PERIOD;
	case SDLK_SLASH:
	case SDLK_HASH:
		return VK_OEM_2;
	case SDLK_GRAVE:
		return VK_OEM_3;
	case SDLK_LEFTBRACKET:
		return VK_OEM_4;
	case SDLK_BACKSLASH:
		return VK_OEM_5;
	case SDLK_RIGHTBRACKET:
		return VK_OEM_6;
	case SDLK_APOSTROPHE:
		return VK_OEM_7;
	case SDLK_LESS:
		return VK_OEM_102;
	default:
		return 0;
	}
}

MxU8 IsleInput::MapMouseButtonFlagsToModifier(SDL_MouseButtonFlags p_flags)
{
	// [library:window]
	// Map button states to Windows button states (LegoEventNotificationParam)
	// Not mapping mod keys SHIFT and CTRL since they are not used by the game.

	MxU8 modifier = 0;
	if (p_flags & SDL_BUTTON_LMASK) {
		modifier |= LegoEventNotificationParam::c_lButtonState;
	}
	if (p_flags & SDL_BUTTON_RMASK) {
		modifier |= LegoEventNotificationParam::c_rButtonState;
	}

	return modifier;
}

void IsleInput::ConvertEventToRenderCoordinates(SDL_Event* p_event)
{
	switch (p_event->type) {
	case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
	case SDL_EVENT_MOUSE_MOTION:
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
	case SDL_EVENT_MOUSE_BUTTON_UP:
	case SDL_EVENT_FINGER_MOTION:
	case SDL_EVENT_FINGER_DOWN:
	case SDL_EVENT_FINGER_UP:
	case SDL_EVENT_FINGER_CANCELED:
		IDirect3DRMMiniwinDevice* device = GetD3DRMMiniwinDevice();
		if (device) {
			if (!device->ConvertEventToRenderCoordinates(p_event)) {
				SDL_Log("Failed to convert event coordinates: %s", SDL_GetError());
			}

			device->Release();
		}

#ifdef __EMSCRIPTEN__
		Emscripten_ConvertEventToRenderCoordinates(p_event);
#endif
		break;
	}
}

void IsleInput::HandleKeyDown(const SDL_KeyboardEvent& p_event)
{
	if (p_event.repeat) {
		return;
	}

	SDL_Keycode keyCode = p_event.key;

	if ((p_event.mod & SDL_KMOD_LALT) && keyCode == SDLK_RETURN) {
		SDL_SetWindowFullscreen(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN));
	}
	else {
		if (InputManager()) {
			InputManager()->QueueEvent(c_notificationKeyPress, 0, 0, 0, TranslateKeycodeToVirtualKey(keyCode));
		}
	}
}

void IsleInput::HandleGamepadButtonDown(const SDL_GamepadButtonEvent& p_event)
{
	switch (p_event.button) {
	case SDL_GAMEPAD_BUTTON_DPAD_UP:
		g_dpadUp = true;
		break;
	case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
		g_dpadDown = true;
		break;
	case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
		g_dpadLeft = true;
		break;
	case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
		g_dpadRight = true;
		break;
	case SDL_GAMEPAD_BUTTON_EAST:
	case SDL_GAMEPAD_BUTTON_SOUTH:
		if (p_event.button == GetGamepadClickButton(p_event.which)) {
			g_mousedown = TRUE;
			if (InputManager()) {
				InputManager()->QueueEvent(
					c_notificationButtonDown,
					LegoEventNotificationParam::c_lButtonState,
					g_lastMouseX,
					g_lastMouseY,
					0
				);
			}
		}
		else if (InputManager()) {
			InputManager()->QueueEvent(c_notificationKeyPress, 0, 0, 0, VK_SPACE);
		}
		break;
	case SDL_GAMEPAD_BUTTON_BACK:
		if (InputManager()) {
			InputManager()->QueueEvent(c_notificationKeyPress, 0, 0, 0, VK_ESCAPE);
		}
		break;
	case SDL_GAMEPAD_BUTTON_START:
		if (Platform()->GetInputProfile().m_startIsPause && InputManager()) {
			InputManager()->QueueEvent(c_notificationKeyPress, 0, 0, 0, VK_PAUSE);
		}
		break;
	}
}

void IsleInput::HandleGamepadButtonUp(const SDL_GamepadButtonEvent& p_event)
{
	switch (p_event.button) {
	case SDL_GAMEPAD_BUTTON_DPAD_UP:
		g_dpadUp = false;
		break;
	case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
		g_dpadDown = false;
		break;
	case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
		g_dpadLeft = false;
		break;
	case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
		g_dpadRight = false;
		break;
	case SDL_GAMEPAD_BUTTON_EAST:
	case SDL_GAMEPAD_BUTTON_SOUTH:
		if (p_event.button == GetGamepadClickButton(p_event.which)) {
			g_mousedown = FALSE;
			if (InputManager()) {
				InputManager()->QueueEvent(
					c_notificationButtonUp,
					LegoEventNotificationParam::c_lButtonState,
					g_lastMouseX,
					g_lastMouseY,
					0
				);
			}
		}
		break;
	}
}

void IsleInput::HandleGamepadAxisMotion(const SDL_GamepadAxisEvent& p_event)
{
	MxS16 axisValue = 0;
	if (p_event.value < -8000 || p_event.value > 8000) {
		// Ignore small axis values
		axisValue = p_event.value;
	}

	// The circle pad (left stick) doubles as a cursor stick since only
	// New 3DS models have a C-stick; both contribute to cursor movement
	if (Platform()->GetInputProfile().m_leftStickMovesCursor) {
		switch (p_event.axis) {
		case SDL_GAMEPAD_AXIS_LEFTX:
			g_cpadX = axisValue;
			break;
		case SDL_GAMEPAD_AXIS_LEFTY:
			g_cpadY = axisValue;
			break;
		case SDL_GAMEPAD_AXIS_RIGHTX:
			g_cstickX = axisValue;
			break;
		case SDL_GAMEPAD_AXIS_RIGHTY:
			g_cstickY = axisValue;
			break;
		}
		MxS32 combinedX = SDL_clamp(g_cpadX + g_cstickX, -SDL_JOYSTICK_AXIS_MAX, SDL_JOYSTICK_AXIS_MAX);
		MxS32 combinedY = SDL_clamp(g_cpadY + g_cstickY, -SDL_JOYSTICK_AXIS_MAX, SDL_JOYSTICK_AXIS_MAX);
		g_lastJoystickMouseX = ((MxFloat) combinedX) / SDL_JOYSTICK_AXIS_MAX * g_isle->GetCursorSensitivity();
		g_lastJoystickMouseY = ((MxFloat) combinedY) / SDL_JOYSTICK_AXIS_MAX * g_isle->GetCursorSensitivity();
	}
	else {
		if (p_event.axis == SDL_GAMEPAD_AXIS_RIGHTX) {
			g_lastJoystickMouseX = ((MxFloat) axisValue) / SDL_JOYSTICK_AXIS_MAX * g_isle->GetCursorSensitivity();
		}
		else if (p_event.axis == SDL_GAMEPAD_AXIS_RIGHTY) {
			g_lastJoystickMouseY = ((MxFloat) axisValue) / SDL_JOYSTICK_AXIS_MAX * g_isle->GetCursorSensitivity();
		}
	}

	if (p_event.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) {
		if (axisValue != 0 && !g_mousedown) {
			g_mousedown = TRUE;

			if (InputManager()) {
				InputManager()->QueueEvent(
					c_notificationButtonDown,
					LegoEventNotificationParam::c_lButtonState,
					g_lastMouseX,
					g_lastMouseY,
					0
				);
			}
		}
		else if (axisValue == 0 && g_mousedown) {
			g_mousedown = FALSE;

			if (InputManager()) {
				InputManager()->QueueEvent(
					c_notificationButtonUp,
					LegoEventNotificationParam::c_lButtonState,
					g_lastMouseX,
					g_lastMouseY,
					0
				);
			}
		}
	}
}

void IsleInput::HandleMouseMotion(const SDL_MouseMotionEvent& p_event)
{
	if (g_mouseWarped) {
		g_mouseWarped = FALSE;
		return;
	}

	g_mousemoved = TRUE;

	if (InputManager()) {
		InputManager()->QueueEvent(
			c_notificationMouseMove,
			MapMouseButtonFlagsToModifier(p_event.state),
			p_event.x,
			p_event.y,
			0
		);
	}

	g_lastMouseX = p_event.x;
	g_lastMouseY = p_event.y;

	if (Platform()->GetInputProfile().m_drawCursorOnly) {
		if (VideoManager()) {
			VideoManager()->MoveCursor(Min((MxS32) g_lastMouseX, 639), Min((MxS32) g_lastMouseY, 479));
		}
	}
	else {
		ShowSystemCursor();
	}
}

void IsleInput::HandleMouseButtonDown(const SDL_MouseButtonEvent& p_event)
{
	g_mousedown = TRUE;

	if (InputManager()) {
		InputManager()->QueueEvent(
			c_notificationButtonDown,
			MapMouseButtonFlagsToModifier(SDL_GetMouseState(NULL, NULL)),
			p_event.x,
			p_event.y,
			0
		);
	}
}

void IsleInput::HandleMouseButtonUp(const SDL_MouseButtonEvent& p_event)
{
	g_mousedown = FALSE;

	if (InputManager()) {
		InputManager()->QueueEvent(
			c_notificationButtonUp,
			MapMouseButtonFlagsToModifier(SDL_GetMouseState(NULL, NULL)),
			p_event.x,
			p_event.y,
			0
		);
	}
}

void IsleInput::HandleFingerMotion(SDL_Event* p_event)
{
	g_mousemoved = TRUE;

	float x = p_event->tfinger.x * g_targetWidth;
	float y = p_event->tfinger.y * g_targetHeight;
	bool emulateMouse = true;
#ifdef __EMSCRIPTEN__
	Emscripten_ClampToRenderArea(x, y);
	emulateMouse = Emscripten_DidTouchStartInRenderArea(p_event);
#endif

	if (InputManager()) {
		MxU8 modifier = LegoEventNotificationParam::c_lButtonState;
		if (InputDevices()->HandleTouchEvent(p_event, g_isle->GetTouchScheme())) {
			modifier |= LegoEventNotificationParam::c_motionHandled;
		}

		if (emulateMouse) {
			InputManager()->QueueEvent(c_notificationMouseMove, modifier, x, y, 0);
		}
	}

	g_lastMouseX = x;
	g_lastMouseY = y;

	HideSystemCursorForTouch();
}

void IsleInput::HandleFingerDown(SDL_Event* p_event)
{
	g_mousedown = TRUE;

	float x = p_event->tfinger.x * g_targetWidth;
	float y = p_event->tfinger.y * g_targetHeight;
	bool emulateMouse = true;
#ifdef __EMSCRIPTEN__
	Emscripten_ClampToRenderArea(x, y);
	emulateMouse = Emscripten_DidTouchStartInRenderArea(p_event);
#endif

	if (InputManager()) {
		InputDevices()->HandleTouchEvent(p_event, g_isle->GetTouchScheme());
		if (emulateMouse) {
			InputManager()->QueueEvent(c_notificationButtonDown, LegoEventNotificationParam::c_lButtonState, x, y, 0);
		}
	}

	g_lastMouseX = x;
	g_lastMouseY = y;

	HideSystemCursorForTouch();
}

void IsleInput::HandleFingerUp(SDL_Event* p_event)
{
	g_mousedown = FALSE;

	float x = p_event->tfinger.x * g_targetWidth;
	float y = p_event->tfinger.y * g_targetHeight;
	bool emulateMouse = true;
#ifdef __EMSCRIPTEN__
	Emscripten_ClampToRenderArea(x, y);
	emulateMouse = Emscripten_DidTouchStartInRenderArea(p_event);
#endif

	DetectDoubleTap(p_event->tfinger);

	if (InputManager()) {
		InputDevices()->HandleTouchEvent(p_event, g_isle->GetTouchScheme());
		if (emulateMouse) {
			InputManager()->QueueEvent(c_notificationButtonUp, 0, x, y, 0);
		}
	}
}

void IsleInput::MoveVirtualMouseViaJoystick()
{
	// Cursor sensitivity is expressed in pixels per 60 Hz frame
	static Uint64 g_lastMoveTime = 0;
	Uint64 now = SDL_GetTicksNS();
	float frames = 1.0f;
	if (g_lastMoveTime != 0) {
		frames = SDL_min((float) (now - g_lastMoveTime), SDL_NS_PER_SECOND / 10.0f) * (60.0f / SDL_NS_PER_SECOND);
	}
	g_lastMoveTime = now;

	float dpadX = 0.0f;
	float dpadY = 0.0f;

	if (Platform()->GetInputProfile().m_dpadMovesCursor) {
		if (g_dpadLeft) {
			dpadX -= g_isle->GetCursorSensitivity();
		}
		if (g_dpadRight) {
			dpadX += g_isle->GetCursorSensitivity();
		}
		if (g_dpadUp) {
			dpadY -= g_isle->GetCursorSensitivity();
		}
		if (g_dpadDown) {
			dpadY += g_isle->GetCursorSensitivity();
		}
	}

	// Use joystick axis if non-zero, else fall back to dpad
	float moveX = ((g_lastJoystickMouseX != 0) ? g_lastJoystickMouseX : dpadX) * frames;
	float moveY = ((g_lastJoystickMouseY != 0) ? g_lastJoystickMouseY : dpadY) * frames;

	if (moveX != 0 || moveY != 0) {
		g_mousemoved = TRUE;

		g_lastMouseX = SDL_clamp(g_lastMouseX + moveX, 0, g_targetWidth);
		g_lastMouseY = SDL_clamp(g_lastMouseY + moveY, 0, g_targetHeight);

		if (InputManager()) {
			InputManager()->QueueEvent(
				c_notificationMouseMove,
				g_mousedown ? LegoEventNotificationParam::c_lButtonState : 0,
				g_lastMouseX,
				g_lastMouseY,
				0
			);
		}

		SDL_HideCursor();
		g_isle->SetDrawCursor(TRUE);
		if (VideoManager()) {
			VideoManager()->SetCursorBitmap(g_isle->GetCursorCurrentBitmap());
			VideoManager()->MoveCursor(Min((MxS32) g_lastMouseX, 639), Min((MxS32) g_lastMouseY, 479));
		}
		IDirect3DRMMiniwinDevice* device = GetD3DRMMiniwinDevice();
		if (device) {
			Sint32 x, y;
			device->ConvertRenderToWindowCoordinates(g_lastMouseX, g_lastMouseY, x, y);
			g_mouseWarped = TRUE;
			SDL_WarpMouseInWindow(window, x, y);
		}
	}
}

void IsleInput::DetectDoubleTap(const SDL_TouchFingerEvent& p_event)
{
	typedef std::pair<Uint64, std::array<float, 2>> LastTap;

	const MxU32 doubleTapMs = 500;
	const float doubleTapDist = 0.001;
	static LastTap lastTap = {0, {0, 0}};

	LastTap currentTap = {p_event.timestamp, {p_event.x, p_event.y}};
	if (SDL_NS_TO_MS(currentTap.first - lastTap.first) < doubleTapMs &&
		DISTSQRD2(currentTap.second, lastTap.second) < doubleTapDist) {

		if (InputManager()) {
			InputManager()->QueueEvent(c_notificationKeyPress, 0, 0, 0, VK_SPACE);
		}

		lastTap = {0, {0, 0}};
	}
	else {
		lastTap = currentTap;
	}
}
