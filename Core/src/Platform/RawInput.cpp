#include "Nonbiri/Platform/RawInput.hpp"
#include "SDL3/SDL.h"

namespace Nonbiri {
	
	void RawInput::BeginFrame() {
		
		static_assert(SDL_SCANCODE_COUNT <= Nonbiri::RawInput::MaxKeys, "MaxKeys is smaller than SDL_NUM_SCANCODES");
		
		for (auto& state: m_Keys) {
			if (state == KeyState::Pressed) state = KeyState::Held;
			else if (state == KeyState::Released) state = KeyState::None;
		}
		m_MouseDelta = { 0.0f, 0.0f};
	}
	
	void RawInput::ProcessEvent(const SDL_Event& event) {
		if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
			m_Keys[event.key.scancode] = KeyState::Pressed;
		}
		else if (event.type == SDL_EVENT_KEY_UP) {
			m_Keys[event.key.scancode] = KeyState::Released;
		}
		else if (event.type == SDL_EVENT_MOUSE_MOTION) {
			m_MouseDelta.x += event.motion.xrel;
			m_MouseDelta.y += event.motion.yrel;
		}
	}
	
}
