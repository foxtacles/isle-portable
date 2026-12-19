#include "miniwin.h"
#include "miniwin/dinput.h"

#include <SDL3/SDL.h>

extern const DIDATAFORMAT c_dfDIKeyboard = {sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), 0x00000002, 256, 0, NULL};

namespace
{
MiniwinKeyboardFilter g_keyboardFilter = NULL;
void* g_keyboardFilterUserdata = NULL;

BYTE ScancodeToDIK(SDL_Scancode p_scancode)
{
	if (p_scancode >= SDL_SCANCODE_F1 && p_scancode <= SDL_SCANCODE_F10) {
		return DIK_F1 + (p_scancode - SDL_SCANCODE_F1);
	}

	switch (p_scancode) {
	case SDL_SCANCODE_ESCAPE:
		return DIK_ESCAPE;
	case SDL_SCANCODE_1:
		return DIK_1;
	case SDL_SCANCODE_2:
		return DIK_2;
	case SDL_SCANCODE_3:
		return DIK_3;
	case SDL_SCANCODE_4:
		return DIK_4;
	case SDL_SCANCODE_5:
		return DIK_5;
	case SDL_SCANCODE_6:
		return DIK_6;
	case SDL_SCANCODE_7:
		return DIK_7;
	case SDL_SCANCODE_8:
		return DIK_8;
	case SDL_SCANCODE_9:
		return DIK_9;
	case SDL_SCANCODE_0:
		return DIK_0;
	case SDL_SCANCODE_MINUS:
		return DIK_MINUS;
	case SDL_SCANCODE_EQUALS:
		return DIK_EQUALS;
	case SDL_SCANCODE_BACKSPACE:
		return DIK_BACK;
	case SDL_SCANCODE_TAB:
		return DIK_TAB;
	case SDL_SCANCODE_Q:
		return DIK_Q;
	case SDL_SCANCODE_W:
		return DIK_W;
	case SDL_SCANCODE_E:
		return DIK_E;
	case SDL_SCANCODE_R:
		return DIK_R;
	case SDL_SCANCODE_T:
		return DIK_T;
	case SDL_SCANCODE_Y:
		return DIK_Y;
	case SDL_SCANCODE_U:
		return DIK_U;
	case SDL_SCANCODE_I:
		return DIK_I;
	case SDL_SCANCODE_O:
		return DIK_O;
	case SDL_SCANCODE_P:
		return DIK_P;
	case SDL_SCANCODE_LEFTBRACKET:
		return DIK_LBRACKET;
	case SDL_SCANCODE_RIGHTBRACKET:
		return DIK_RBRACKET;
	case SDL_SCANCODE_RETURN:
		return DIK_RETURN;
	case SDL_SCANCODE_LCTRL:
		return DIK_LCONTROL;
	case SDL_SCANCODE_A:
		return DIK_A;
	case SDL_SCANCODE_S:
		return DIK_S;
	case SDL_SCANCODE_D:
		return DIK_D;
	case SDL_SCANCODE_F:
		return DIK_F;
	case SDL_SCANCODE_G:
		return DIK_G;
	case SDL_SCANCODE_H:
		return DIK_H;
	case SDL_SCANCODE_J:
		return DIK_J;
	case SDL_SCANCODE_K:
		return DIK_K;
	case SDL_SCANCODE_L:
		return DIK_L;
	case SDL_SCANCODE_SEMICOLON:
		return DIK_SEMICOLON;
	case SDL_SCANCODE_APOSTROPHE:
		return DIK_APOSTROPHE;
	case SDL_SCANCODE_GRAVE:
		return DIK_GRAVE;
	case SDL_SCANCODE_LSHIFT:
		return DIK_LSHIFT;
	case SDL_SCANCODE_BACKSLASH:
	case SDL_SCANCODE_NONUSHASH:
		return DIK_BACKSLASH;
	case SDL_SCANCODE_Z:
		return DIK_Z;
	case SDL_SCANCODE_X:
		return DIK_X;
	case SDL_SCANCODE_C:
		return DIK_C;
	case SDL_SCANCODE_V:
		return DIK_V;
	case SDL_SCANCODE_B:
		return DIK_B;
	case SDL_SCANCODE_N:
		return DIK_N;
	case SDL_SCANCODE_M:
		return DIK_M;
	case SDL_SCANCODE_COMMA:
		return DIK_COMMA;
	case SDL_SCANCODE_PERIOD:
		return DIK_PERIOD;
	case SDL_SCANCODE_SLASH:
		return DIK_SLASH;
	case SDL_SCANCODE_RSHIFT:
		return DIK_RSHIFT;
	case SDL_SCANCODE_KP_MULTIPLY:
		return DIK_MULTIPLY;
	case SDL_SCANCODE_LALT:
		return DIK_LMENU;
	case SDL_SCANCODE_SPACE:
		return DIK_SPACE;
	case SDL_SCANCODE_CAPSLOCK:
		return DIK_CAPITAL;
	case SDL_SCANCODE_NUMLOCKCLEAR:
		return DIK_NUMLOCK;
	case SDL_SCANCODE_SCROLLLOCK:
		return DIK_SCROLL;
	case SDL_SCANCODE_KP_7:
		return DIK_NUMPAD7;
	case SDL_SCANCODE_KP_8:
		return DIK_NUMPAD8;
	case SDL_SCANCODE_KP_9:
		return DIK_NUMPAD9;
	case SDL_SCANCODE_KP_MINUS:
		return DIK_SUBTRACT;
	case SDL_SCANCODE_KP_4:
		return DIK_NUMPAD4;
	case SDL_SCANCODE_KP_5:
		return DIK_NUMPAD5;
	case SDL_SCANCODE_KP_6:
		return DIK_NUMPAD6;
	case SDL_SCANCODE_KP_PLUS:
		return DIK_ADD;
	case SDL_SCANCODE_KP_1:
		return DIK_NUMPAD1;
	case SDL_SCANCODE_KP_2:
		return DIK_NUMPAD2;
	case SDL_SCANCODE_KP_3:
		return DIK_NUMPAD3;
	case SDL_SCANCODE_KP_0:
		return DIK_NUMPAD0;
	case SDL_SCANCODE_KP_PERIOD:
		return DIK_DECIMAL;
	case SDL_SCANCODE_NONUSBACKSLASH:
		return DIK_OEM_102;
	case SDL_SCANCODE_F11:
		return DIK_F11;
	case SDL_SCANCODE_F12:
		return DIK_F12;
	case SDL_SCANCODE_F13:
		return DIK_F13;
	case SDL_SCANCODE_F14:
		return DIK_F14;
	case SDL_SCANCODE_F15:
		return DIK_F15;
	case SDL_SCANCODE_KP_EQUALS:
		return DIK_NUMPADEQUALS;
	case SDL_SCANCODE_KP_ENTER:
		return DIK_NUMPADENTER;
	case SDL_SCANCODE_RCTRL:
		return DIK_RCONTROL;
	case SDL_SCANCODE_KP_COMMA:
		return DIK_NUMPADCOMMA;
	case SDL_SCANCODE_KP_DIVIDE:
		return DIK_DIVIDE;
	case SDL_SCANCODE_PRINTSCREEN:
		return DIK_SYSRQ;
	case SDL_SCANCODE_RALT:
		return DIK_RMENU;
	case SDL_SCANCODE_PAUSE:
		return DIK_PAUSE;
	case SDL_SCANCODE_HOME:
		return DIK_HOME;
	case SDL_SCANCODE_UP:
		return DIK_UP;
	case SDL_SCANCODE_PAGEUP:
		return DIK_PRIOR;
	case SDL_SCANCODE_LEFT:
		return DIK_LEFT;
	case SDL_SCANCODE_RIGHT:
		return DIK_RIGHT;
	case SDL_SCANCODE_END:
		return DIK_END;
	case SDL_SCANCODE_DOWN:
		return DIK_DOWN;
	case SDL_SCANCODE_PAGEDOWN:
		return DIK_NEXT;
	case SDL_SCANCODE_INSERT:
		return DIK_INSERT;
	case SDL_SCANCODE_DELETE:
		return DIK_DELETE;
	case SDL_SCANCODE_LGUI:
		return DIK_LWIN;
	case SDL_SCANCODE_RGUI:
		return DIK_RWIN;
	case SDL_SCANCODE_APPLICATION:
		return DIK_APPS;
	default:
		return 0;
	}
}

void GetKeyboardDIKState(BYTE* p_state, DWORD p_size)
{
	SDL_memset(p_state, 0, p_size);

	int numKeys;
	const bool* keys = SDL_GetKeyboardState(&numKeys);
	for (int i = 0; i < numKeys; i++) {
		if (keys[i]) {
			BYTE dik = ScancodeToDIK((SDL_Scancode) i);
			if (dik && dik < p_size) {
				p_state[dik] = 0x80;
			}
		}
	}

	if (g_keyboardFilter) {
		g_keyboardFilter(p_state, p_size, g_keyboardFilterUserdata);
	}
}

struct DirectInputKeyboardImpl : public IDirectInputDevice {
	HRESULT Acquire() override
	{
		m_acquired = true;
		return DI_OK;
	}

	HRESULT Unacquire() override
	{
		m_acquired = false;
		return DI_OK;
	}

	HRESULT GetDeviceState(DWORD cbData, LPVOID lpvData) override
	{
		if (!m_acquired) {
			return DIERR_NOTACQUIRED;
		}

		if (!lpvData || cbData != c_dfDIKeyboard.dwDataSize) {
			return DIERR_INVALIDPARAM;
		}

		GetKeyboardDIKState((BYTE*) lpvData, cbData);
		return DI_OK;
	}

	HRESULT SetDataFormat(LPCDIDATAFORMAT lpdf) override
	{
		if (lpdf != &c_dfDIKeyboard) {
			MINIWIN_NOT_IMPLEMENTED();
			return DIERR_INVALIDPARAM;
		}

		return DI_OK;
	}

	HRESULT SetCooperativeLevel(HWND hwnd, DWORD dwFlags) override { return DI_OK; }

private:
	bool m_acquired = false;
};

struct DirectInputImpl : public IDirectInput {
	HRESULT CreateDevice(const GUID& rguid, LPDIRECTINPUTDEVICE* lplpDirectInputDevice, LPUNKNOWN pUnkOuter) override
	{
		if (SDL_memcmp(&rguid, &GUID_SysKeyboard, sizeof(GUID)) != 0) {
			MINIWIN_NOT_IMPLEMENTED();
			return DIERR_DEVICENOTREG;
		}

		*lplpDirectInputDevice = new DirectInputKeyboardImpl;
		return DI_OK;
	}
};
} // namespace

HRESULT DirectInputCreate(HINSTANCE hinst, DWORD dwVersion, LPDIRECTINPUT* lplpDirectInput, LPUNKNOWN punkOuter)
{
	*lplpDirectInput = new DirectInputImpl;
	return DI_OK;
}

void Miniwin_SetKeyboardFilter(MiniwinKeyboardFilter p_filter, void* p_userdata)
{
	g_keyboardFilter = p_filter;
	g_keyboardFilterUserdata = p_userdata;
}

SHORT GetAsyncKeyState(int vKey)
{
	BYTE state[256];
	GetKeyboardDIKState(state, sizeof(state));

	BYTE diks[2] = {0, 0};
	switch (vKey) {
	case VK_LEFT:
		diks[0] = DIK_LEFT;
		break;
	case VK_RIGHT:
		diks[0] = DIK_RIGHT;
		break;
	case VK_UP:
		diks[0] = DIK_UP;
		break;
	case VK_DOWN:
		diks[0] = DIK_DOWN;
		break;
	case VK_SHIFT:
		diks[0] = DIK_LSHIFT;
		diks[1] = DIK_RSHIFT;
		break;
	case VK_CONTROL:
		diks[0] = DIK_LCONTROL;
		diks[1] = DIK_RCONTROL;
		break;
	case VK_MENU:
		diks[0] = DIK_LMENU;
		diks[1] = DIK_RMENU;
		break;
	case VK_SPACE:
		diks[0] = DIK_SPACE;
		break;
	case VK_ESCAPE:
		diks[0] = DIK_ESCAPE;
		break;
	case VK_RETURN:
		diks[0] = DIK_RETURN;
		break;
	default:
		MINIWIN_NOT_IMPLEMENTED();
		break;
	}

	for (BYTE dik : diks) {
		if (dik && (state[dik] & 0x80)) {
			return (SHORT) 0x8000;
		}
	}

	return 0;
}
