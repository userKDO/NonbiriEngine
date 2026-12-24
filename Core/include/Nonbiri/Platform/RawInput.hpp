#pragma once

#include <cstdint>
#include <array>
#include <cstddef>

union SDL_Event;

namespace Nonbiri {
	
	enum class KeyState : uint8_t {
		None = 0,
		Pressed,
		Held,
		Released
	};
	
	class RawInput {
		public:
			void BeginFrame();
			void ProcessEvent(const SDL_Event& event);
			
			bool IsKeyPressed(uint16_t scancode) const { return m_Keys[scancode] == KeyState::Pressed; }
			bool IsKeyHeld(uint16_t scancode) const { return m_Keys[scancode] == KeyState::Pressed || m_Keys[scancode] == KeyState::Held; }
			bool IsKeyReleased(uint16_t scancode) const { return m_Keys[scancode] == KeyState::Released; }
			
			float GetMouseDeltaX() const { return m_MouseDelta.x; }
			float GetMouseDeltaY() const { return m_MouseDelta.y; }
		
		private:
			static constexpr size_t MaxKeys = 512;
			std::array<KeyState, MaxKeys>m_Keys{};
			struct { float x, y; } m_MouseDelta{0.0f, 0.0f};
	};

}
