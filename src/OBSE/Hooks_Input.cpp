#include "OBSE/obse_prefix.h"
#include "OBSE/Hooks_Input.h"
#include "OBSE/Hooks_HUDFramework.h"
#include "OBSE/EventManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/Main.h"

static OSInputGlobalsEx s_inputGlobal;
OSInputGlobalsEx* g_inputGlobal = nullptr;

// OBSE read the game's key name table; the names come from the OS keyboard layout here
static char s_keyNames[256][32];
static const char* s_mouseNames[] = { "LeftMouse", "RightMouse", "MiddleMouse", "Mouse3", "Mouse4", "Mouse5", "Mouse6", "Mouse7" };

const char* OBSEKeyName(UInt32 keycode)
{
	if (keycode < 255)
	{
		char* name = s_keyNames[keycode];
		if (!name[0])
		{
			// DirectInput codes are scan codes; 0x80 and up are the extended keys
			LONG lParam = ((keycode & 0x7F) << 16) | ((keycode & 0x80) ? (1 << 24) : 0);
			if (!GetKeyNameTextA(lParam, name, sizeof(s_keyNames[0])))
				strcpy_s(name, sizeof(s_keyNames[0]), "<no key>");
		}
		return name;
	}
	if (keycode == 255)
		keycode = 256;
	if (keycode >= 256 && keycode <= 263)
		return s_mouseNames[keycode - 256];
	if (keycode == 264)		// OB doesn't provide names for wheel up/down
		return "WheelUp";
	if (keycode == 265)
		return "WheelDown";
	return "<no key>";
}

void OSInputGlobalsEx::SetMask(UInt16 keycode) {
	//TODO handle 265 and 266
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] |= kStateDisabled;
	}
	else if(keycode < 256) KeyMaskState[keycode] |= kStateDisabled;
}

void OSInputGlobalsEx::SetUnMask(UInt16 keycode) {
	//TODO handle 265 and 266
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] &= ~kStateDisabled;
	}
	else if (keycode < 256) KeyMaskState[keycode] &= ~kStateDisabled;
}

UInt8 OSInputGlobalsEx::GetMaskStatus(UInt16 keycode) {
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		return MouseMaskState.rgbButtons[keycode - 256];
	}
	if (keycode < 256) return KeyMaskState[keycode];
	return 0;
}

void OSInputGlobalsEx::SetTap(UInt16 keycode){
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] |= kStateTap;
	}
	else if (keycode < 256) KeyMaskState[keycode] |= kStateTap;
}

void OSInputGlobalsEx::SetHold(UInt16 keycode) {
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] |= kStateHolded;
	}
	else if (keycode < 256) KeyMaskState[keycode] |= kStateHolded;
}

void OSInputGlobalsEx::SetUnHold(UInt16 keycode){
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] &= ~kStateHolded;
	}
	else if (keycode < 256) KeyMaskState[keycode] &= ~kStateHolded;
}

void OSInputGlobalsEx::SetReproHold(UInt16 keycode, bool down)
{
	if (keycode >= kMaxButtons)
		return;
	UInt8& count = ReproHoldCount[keycode];
	if (down)
		++count;
	else if (count)
		--count;
}

void OSInputGlobalsEx::SetHammer(UInt16 keycode, bool AHammer){
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] |= (AHammer ? kStateAHammered : kStateHammered);
	}
	else if (keycode < 256) KeyMaskState[keycode] |= (AHammer ?  kStateAHammered : kStateHammered);
}

void OSInputGlobalsEx::SetUnHammer(UInt16 keycode){
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		MouseMaskState.rgbButtons[keycode - 256] &= ~kStateHammered;
		MouseMaskState.rgbButtons[keycode - 256] &= ~kStateAHammered;
	}
	else if (keycode < 256) {
		KeyMaskState[keycode] &= ~kStateHammered;
		KeyMaskState[keycode] &= ~kStateAHammered;
	}
}

bool OSInputGlobalsEx::IsKeyPressedSimulated(UInt16 keycode) {
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		return  CurrentMouseState->rgbButtons[keycode - 256] == 0x80;
	}
	else if (keycode == 264) return CurrentMouseState->lZ > 0;
	else if (keycode == 265) return CurrentMouseState->lZ < 0;
	else if(keycode < 256) return CurrentKeyState[keycode] == 0x80;
	return false;
}

bool OSInputGlobalsEx::WasKeyPressedSimulated(UInt16 keycode) {
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		return  PreviousMouseState->rgbButtons[keycode - 256] == 0x80;
	}
	else if (keycode == 264) return PreviousMouseState->lZ > 0;
	else if (keycode == 265) return PreviousMouseState->lZ < 0;
	else if (keycode < 256) return PreviousKeyState[keycode] == 0x80;
	return false;
}

bool OSInputGlobalsEx::IsKeyPressedReal(UInt16 keycode) {
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		return (MouseMaskState.rgbButtons[keycode - 256] & kStateSignalled) == kStateSignalled;
	}
	else if (keycode == 264) return CurrentMouseState->lZ > 0;
	else if (keycode == 265) return CurrentMouseState->lZ < 0;
	else if (keycode < 256) return (KeyMaskState[keycode] & kStateSignalled) == kStateSignalled;
	return false;
}

bool OSInputGlobalsEx::WasKeyPressedReal(UInt16 keycode) {
	if (keycode >= 256 && keycode < kMaxButtons) {
		if (this->oldMouseButtonSwap && keycode == 256) keycode = 257;
		else if (this->oldMouseButtonSwap && keycode == 257) keycode = 256;

		return (MouseMaskState.rgbButtons[keycode - 256] & kStatePSignalled) == kStatePSignalled;
	}
	else if (keycode == 264) return PreviousMouseState->lZ > 0;
	else if (keycode == 265) return PreviousMouseState->lZ < 0;
	else if (keycode < 256) return (KeyMaskState[keycode] & kStatePSignalled) == kStatePSignalled;
	return false;
}

inline void OSInputGlobalsEx::SendKeyEvent(UInt16 idx) {
	if ((KeyMaskState[idx] & kStateSignalled) == kStateSignalled && (KeyMaskState[idx] & kStatePSignalled) != kStatePSignalled)
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Down);
	else if ((KeyMaskState[idx] & kStateSignalled) != kStateSignalled && (KeyMaskState[idx] & kStatePSignalled) == kStatePSignalled) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Up);
	}
	else if ((KeyMaskState[idx] & kStateSignalled) == kStateSignalled && (KeyMaskState[idx] & kStatePSignalled) == kStatePSignalled) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Hold);
	}
}

inline void OSInputGlobalsEx::SendMouseEvent(UInt16 idx) {
	UInt16 idxs = idx;
	if (this->oldMouseButtonSwap && idx == 1) idxs = 0;
	else if (this->oldMouseButtonSwap && idx == 0) idxs = 1;  //Reapply swap to forward the correct event
	void* nomralizedKey = (void*)(uintptr_t)(idx + 256);
//	_MESSAGE("Key %u", nomralizedKey);

	if ((MouseMaskState.rgbButtons[idxs] & kStateSignalled) == kStateSignalled && (MouseMaskState.rgbButtons[idxs] & kStatePSignalled) != kStatePSignalled)
		EventManager::HandleEvent(EventManager::kEventID_EventKey, nomralizedKey, (void*)(uintptr_t)KeyEvent_Down);
	else if ((MouseMaskState.rgbButtons[idxs] & kStateSignalled) != kStateSignalled && (MouseMaskState.rgbButtons[idxs] & kStatePSignalled) == kStatePSignalled) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, nomralizedKey, (void*)(uintptr_t)KeyEvent_Up);
	}
	else if ((MouseMaskState.rgbButtons[idxs] & kStateSignalled) == kStateSignalled && (MouseMaskState.rgbButtons[idxs] & kStatePSignalled) == kStatePSignalled) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, nomralizedKey, (void*)(uintptr_t)KeyEvent_Hold);
	}
}

inline void OSInputGlobalsEx::SendControlEvents() {
	for (UInt8 idx = 0; idx < 29; idx++) {
		UInt8 key = KeyboardInputControls[idx];
		if (key != 0xFF) {
			if ((KeyMaskState[key] & kStateSignalled) == kStateSignalled && (KeyMaskState[key] & kStatePSignalled) != kStatePSignalled) {
				EventManager::HandleEvent(EventManager::kEventID_EventControl, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Down);
				continue;
			}
			else if ((KeyMaskState[key] & kStateSignalled) != kStateSignalled && (KeyMaskState[key] & kStatePSignalled) == kStatePSignalled) {
				EventManager::HandleEvent(EventManager::kEventID_EventControl, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Up);
				continue;
			}
			else if ((KeyMaskState[key] & kStateSignalled) == kStateSignalled && (KeyMaskState[key] & kStatePSignalled) == kStatePSignalled) {
				EventManager::HandleEvent(EventManager::kEventID_EventControl, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Hold);
				continue;
			}
		}
		key = MouseInputControls[idx];
		if (key != 0xFF) {
			if (this->oldMouseButtonSwap && key == 0) key = 1;
			else if (this->oldMouseButtonSwap && key == 1) key = 0;

			if ((MouseMaskState.rgbButtons[key] & kStateSignalled) == kStateSignalled && (MouseMaskState.rgbButtons[key] & kStatePSignalled) != kStatePSignalled)
				EventManager::HandleEvent(EventManager::kEventID_EventControl, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Down);
			else if ((MouseMaskState.rgbButtons[key] & kStateSignalled) != kStateSignalled && (MouseMaskState.rgbButtons[key] & kStatePSignalled) == kStatePSignalled) {
				EventManager::HandleEvent(EventManager::kEventID_EventControl, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Up);
			}
			else if ((MouseMaskState.rgbButtons[key] & kStateSignalled) == kStateSignalled && (MouseMaskState.rgbButtons[key] & kStatePSignalled) == kStatePSignalled) {
				EventManager::HandleEvent(EventManager::kEventID_EventControl, (void*)(uintptr_t)idx, (void*)(uintptr_t)KeyEvent_Hold);
			}
		}
	}
}

inline void OSInputGlobalsEx::SendWheelEvents() {
	if (CurrentMouseState->lZ > 0  && PreviousMouseState->lZ > 0) {//264
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)264, (void*)(uintptr_t)KeyEvent_Hold);
	}
	else if (CurrentMouseState->lZ > 0 && PreviousMouseState->lZ == 0) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)264, (void*)(uintptr_t)KeyEvent_Down);
	}
	else if (CurrentMouseState->lZ > 0 && PreviousMouseState->lZ < 0) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)265, (void*)(uintptr_t)KeyEvent_Up);
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)264, (void*)(uintptr_t)KeyEvent_Down);

	}
	else if (CurrentMouseState->lZ < 0 && PreviousMouseState->lZ < 0) {//265
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)265, (void*)(uintptr_t)KeyEvent_Hold);
	}
	else if (CurrentMouseState->lZ < 0 && PreviousMouseState->lZ == 0) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)265, (void*)(uintptr_t)KeyEvent_Down);
	}
	else if (CurrentMouseState->lZ < 0 && PreviousMouseState->lZ > 0) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)264, (void*)(uintptr_t)KeyEvent_Up);
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)265, (void*)(uintptr_t)KeyEvent_Down);
	}
	else if (CurrentMouseState->lZ == 0 && PreviousMouseState->lZ < 0) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)265, (void*)(uintptr_t)KeyEvent_Up);
	}
	else if (CurrentMouseState->lZ == 0 && PreviousMouseState->lZ > 0) {
		EventManager::HandleEvent(EventManager::kEventID_EventKey, (void*)(uintptr_t)264, (void*)(uintptr_t)KeyEvent_Up);
	}
}

void OSInputGlobalsEx::FakeBufferedKeyTap(UInt32 key){
	DIDEVICEOBJECTDATA data;
	data.uAppData=-1;
	data.dwTimeStamp=GetTickCount();
	data.dwSequence=0;
	data.dwOfs=key;
	data.dwData=0x80;
	fakeBuffered.push_back(data);
	data.dwData=0x00;
	fakeBuffered.push_back(data);
}
void OSInputGlobalsEx::FakeBufferedKeyPress(UInt32 key){
	DIDEVICEOBJECTDATA data;
	data.uAppData=-1;
	data.dwTimeStamp=GetTickCount();
	data.dwSequence=0;
	data.dwOfs=key;
	data.dwData=0x80;
	fakeBuffered.push_back(data);
}
void OSInputGlobalsEx::FakeBufferedKeyRelease(UInt32 key){
	DIDEVICEOBJECTDATA data;
	data.uAppData=-1;
	data.dwTimeStamp=GetTickCount();
	data.dwSequence=0;
	data.dwOfs=key;
	data.dwData=0x00;
	fakeBuffered.push_back(data);
}

UInt16 OSInputGlobalsEx::GetMouseControlKey(UInt16 ctrl)
{
	UInt16 key = MouseInputControls[ctrl];
	if (this->oldMouseButtonSwap && key == 1) key = 0;
	else if (this->oldMouseButtonSwap && key == 0) key = 1;
	return key;
}

// order: hammer (by frame), hold, disable, tap; disable beats hold and hammer but not tap
void OSInputGlobalsEx::InputPollFakeHandle() {
	if (MouseDisabled) {
		CurrentMouseState->lX = 0;
		CurrentMouseState->lY = 0;
	}
	DWORD time = GetTickCount();
	lastFrameLength = (float)(time - lastFrameTime) / 1000.0f;
	lastFrameTime = time;
	CurrentMouseState->lX += MouseMaskState.lX;
	CurrentMouseState->lY += MouseMaskState.lY;
	MouseMaskState.lX = 0;
	MouseMaskState.lY = 0;

	if (MouseAxisMovementPerSecond[0]) {  //Move the mouse in X
		float move = MouseAxisMovementPerSecond[0] * lastFrameLength;
		CurrentMouseState->lX += move;
		float rem = fmodf(move, 1.0f);
		MouseAxisAccumulator[0] += rem;
		if (rem > 0) {
			if (MouseAxisAccumulator[0] > 1) {
				CurrentMouseState->lX += 1;
				MouseAxisAccumulator[0] -= 1;
			}
		}
		else if(rem < 0) {
			if (MouseAxisAccumulator[0] < -1) {
				CurrentMouseState->lX -= 1;
				MouseAxisAccumulator[0] += 1;
			}
		}
	}
	if (MouseAxisMovementPerSecond[1]) {  //Move the mouse in y
		float move = MouseAxisMovementPerSecond[1] * lastFrameLength;
		CurrentMouseState->lY += move;
		float rem = fmodf(move, 1.0f);
		MouseAxisAccumulator[1] += rem;
		if (rem > 0) {
			if (MouseAxisAccumulator[1] > 1) {
				CurrentMouseState->lY += 1;
				MouseAxisAccumulator[1] -= 1;
			}
		}
		else if (rem < 0) {
			if (MouseAxisAccumulator[1] < -1) {
				CurrentMouseState->lY -= 1;
				MouseAxisAccumulator[1] += 1;
			}
		}
	}

	for (UInt16 idx = 0; idx <= 255; idx++) {
		
		if (idx < 8) {
			UInt16 idxs = idx;
			if (this->oldMouseButtonSwap && idx == 1) idxs = 0;
			else if (this->oldMouseButtonSwap && idx == 0) idxs = 1;
			
			if ((MouseMaskState.rgbButtons[idxs] & kStateSignalled) == kStateSignalled) MouseMaskState.rgbButtons[idxs] |= kStatePSignalled;
			else MouseMaskState.rgbButtons[idxs] &= ~kStatePSignalled;

			if (CurrentMouseState->rgbButtons[idxs] == 0x80) MouseMaskState.rgbButtons[idxs] |= kStateSignalled;
			else MouseMaskState.rgbButtons[idxs] &= ~kStateSignalled;

			if (FrameIndex == 0 && (MouseMaskState.rgbButtons[idxs] & kStateHammered) == kStateHammered) CurrentMouseState->rgbButtons[idxs] = 0x80;
			
			if (FrameIndex == 1 && (MouseMaskState.rgbButtons[idxs] & kStateAHammered) == kStateAHammered) CurrentMouseState->rgbButtons[idxs] = 0x80;
			
			if ((MouseMaskState.rgbButtons[idxs] & kStateHolded) == kStateHolded || ReproHoldCount[256 + idx])
				CurrentMouseState->rgbButtons[idxs] = 0x80;
			
			if ((MouseMaskState.rgbButtons[idxs] & kStateDisabled) == kStateDisabled) CurrentMouseState->rgbButtons[idxs] = 0;
		
			if ((MouseMaskState.rgbButtons[idxs] & kStateTap) == kStateTap) CurrentMouseState->rgbButtons[idxs] = 0x80;
			MouseMaskState.rgbButtons[idxs] &= ~kStateTap;

			SendMouseEvent(idxs); //Invert the swap inside 
		}
		if ((KeyMaskState[idx] & kStateSignalled) == kStateSignalled) KeyMaskState[idx] |= kStatePSignalled;
		else KeyMaskState[idx] &= ~kStatePSignalled;

		if (CurrentKeyState[idx] == 0x80) KeyMaskState[idx] |= kStateSignalled;
		else KeyMaskState[idx] &= ~kStateSignalled;

		if (FrameIndex == 0 && (KeyMaskState[idx] & kStateHammered) == kStateHammered) CurrentKeyState[idx] = 0x80;

		if (FrameIndex == 1 && (KeyMaskState[idx] & kStateAHammered) == kStateAHammered) CurrentKeyState[idx] = 0x80;

		if ((KeyMaskState[idx] & kStateHolded) == kStateHolded || ReproHoldCount[idx])
			CurrentKeyState[idx] = 0x80;

		if ((KeyMaskState[idx] & kStateDisabled) == kStateDisabled) CurrentKeyState[idx] = 0;

		if ((KeyMaskState[idx] & kStateTap) == kStateTap ) CurrentKeyState[idx] = 0x80;
		KeyMaskState[idx] &= ~kStateTap;
		SendKeyEvent(idx);

	}
	SendControlEvents();
	SendWheelEvents();
	FrameIndex = (FrameIndex + 1) % 2;

}

UInt8 OSInputGlobalsEx::GetControlFromKeycode(UInt16 keycode) {
	UInt8* controlArray = KeyboardInputControls;
	if (keycode >= 256) {
		controlArray = MouseInputControls;
		keycode -= 256;
	}
	for (UInt8 idx = 0; idx < kControlsMapped; idx++) {
		if (controlArray[idx] == keycode) return idx;
	}
	return 0xFF;
}

// OBSE replaced the game's GetBufferedKeyStateChange; the game reads the device itself when this returns 0
int OSInputGlobalsEx::GetBufferedKeyStateChange(UInt32* key) {
	if (fakeBuffered.empty()) return 0;
	DIDEVICEOBJECTDATA temp = fakeBuffered.front();
	fakeBuffered.pop_front();
	*key = temp.dwOfs;
	return 2 - ((temp.dwData & 0x80) == 0x80);
}

#ifdef VIBLIVION_OBSE
// OBSE's InitializeEx, run after the game's input constructor
void OBSEHooks::InputInit(char (*apKeyState)[0x100], _DIMOUSESTATE2* apMouseState, UInt8 (*apControlMap)[0x1D],
	bool abMouseButtonsSwapped)
{
	OSInputGlobalsEx* input = &s_inputGlobal;
	input->CurrentKeyState = (UInt8*)apKeyState[0];
	input->PreviousKeyState = (UInt8*)apKeyState[1];
	input->CurrentMouseState = &apMouseState[0];
	input->PreviousMouseState = &apMouseState[1];
	input->KeyboardInputControls = apControlMap[0];
	input->MouseInputControls = apControlMap[1];
	input->JoystickInputControls = apControlMap[2];
	input->oldMouseButtonSwap = abMouseButtonsSwapped;
	ZeroMemory(input->KeyMaskState, sizeof(input->KeyMaskState));
	ZeroMemory(&input->MouseMaskState, sizeof(input->MouseMaskState));
	ZeroMemory(input->ReproHoldCount, sizeof(input->ReproHoldCount));
	input->MouseDisabled = 0;
	input->FrameIndex = 0;
	input->MouseAxisMovementPerSecond[0] = 0;
	input->MouseAxisMovementPerSecond[1] = 0;
	input->MouseAxisAccumulator[0] = 0;
	input->MouseAxisAccumulator[1] = 0;
	input->lastFrameLength = 0;
	input->lastFrameTime = GetTickCount();
	input->fakeBuffered.clear();
	g_inputGlobal = input;
}

void OBSEHooks::InputPoll()
{
	if (g_inputGlobal)
		g_inputGlobal->InputPollFakeHandle();
	HUDFilterInput();
}

SInt32 OBSEHooks::InputFakeBufferedKey(UInt32* apKey)
{
	return g_inputGlobal ? g_inputGlobal->GetBufferedKeyStateChange(apKey) : 0;
}
#endif

// menu class whose shortcut keys text input disabled, 0 for none
static SInt32 s_shortcutsDisabledClass = 0;

#ifdef VIBLIVION_OBSE
bool OBSEHooks::MenuKeysDisabled(Menu* apMenu)
{
	return s_shortcutsDisabledClass && apMenu && apMenu->GetClass() == s_shortcutsDisabledClass;
}
#endif

bool ToggleMenuShortcutKeys(bool bEnable, Menu* menu)
{
	if (bEnable) {
		if (!s_shortcutsDisabledClass)
			return false;
		s_shortcutsDisabledClass = 0;
		return true;
	}
	if (!menu || s_shortcutsDisabledClass)
		return false;
	s_shortcutsDisabledClass = menu->GetClass();
	return true;
}

char ScancodeToChar(UInt32 scanCode, bool bUppercase)
{
	Controls* controls = appMain ? appMain->GetControls() : NULL;
	return controls ? (char)controls->TranslateKeystroke(scanCode, bUppercase) : 0;
}

namespace PluginAPI {
	void DisableKey(UInt16 dxCode) { g_inputGlobal->SetMask(dxCode); }
	void EnableKey(UInt16 dxCode) { g_inputGlobal->SetUnMask(dxCode); }
	void DisableControl(UInt16 controlCode) {
		UInt8 keyCode = g_inputGlobal->KeyboardInputControls[controlCode];
		if (keyCode != 0xFF) g_inputGlobal->SetMask(keyCode);
		keyCode = g_inputGlobal->MouseInputControls[controlCode];
		if (keyCode != 0xFF) g_inputGlobal->SetMask(keyCode + 256);
	}
	void EnableControl(UInt16 controlCode) {
		UInt8 keyCode = g_inputGlobal->KeyboardInputControls[controlCode];
		if (keyCode != 0xFF) g_inputGlobal->SetUnMask(keyCode);
		keyCode = g_inputGlobal->MouseInputControls[controlCode];
		if (keyCode != 0xFF) g_inputGlobal->SetUnMask(keyCode + 256);
	}
	bool IsKeyPressedReal(UInt16 dxCode) { return g_inputGlobal->IsKeyPressedReal(dxCode); }
	bool IsKeyPressedSimulated(UInt16 dxCode) { return g_inputGlobal->IsKeyPressedSimulated(dxCode); }
	bool IsControlPressedReal(UInt16 controlCode) {
		UInt8 keyCode = g_inputGlobal->KeyboardInputControls[controlCode];
		bool result = false;
		if (keyCode != 0xFF) result = g_inputGlobal->IsKeyPressedReal(keyCode);
		keyCode = g_inputGlobal->MouseInputControls[controlCode];
		if (keyCode != 0xFF && !result) result = g_inputGlobal->IsKeyPressedReal(keyCode + 256);
		return result;
	}
	bool IsControlPressedSimulated(UInt16 controlCode) {
		UInt8 keyCode = g_inputGlobal->KeyboardInputControls[controlCode];
		bool result = false;
		if (keyCode != 0xFF) result = g_inputGlobal->IsKeyPressedSimulated(keyCode);
		keyCode = g_inputGlobal->MouseInputControls[controlCode];
		if (keyCode != 0xFF && !result) result = g_inputGlobal->IsKeyPressedSimulated(keyCode + 256);
		return result;
	}
}
