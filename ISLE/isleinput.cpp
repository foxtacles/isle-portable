#define INITGUID

#include "isleinput.h"

#include "3dmanager/lego3dmanager.h"
#include "isleapp.h"
#include "legoeventnotificationparam.h"
#include "legoinputmanager.h"
#include "legomain.h"
#include "legovideomanager.h"
#include "misc.h"

#include <miniwin/miniwindevice.h>

#ifdef __EMSCRIPTEN__
#include "emscripten/window.h"
#endif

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
