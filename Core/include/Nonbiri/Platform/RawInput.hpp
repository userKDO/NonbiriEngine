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

	enum class Key : uint16_t {
        Unknown = 0,

        A = 4, B = 5, C = 6, D = 7, E = 8, F = 9, G = 10, H = 11,
        I = 12, J = 13, K = 14, L = 15, M = 16, N = 17, O = 18, P = 19,
        Q = 20, R = 21, S = 22, T = 23, U = 24, V = 25, W = 26, X = 27,
        Y = 28, Z = 29,

        Num1 = 30, Num2 = 31, Num3 = 32, Num4 = 33, Num5 = 34,
        Num6 = 35, Num7 = 36, Num8 = 37, Num9 = 38, Num0 = 39,

        Enter = 40,
        Escape = 41,
        Backspace = 42,
        Tab = 43,
        Space = 44,

        Right = 79,
        Left = 80,
        Down = 81,
        Up = 82,

        LCtrl = 224,
        LShift = 225,
        LAlt = 226
    }; // AI generated btw, so if smthn will go wrong with that class, you know where to find the problem

	class RawInput {
		public:

			void BeginFrame();
			void ProcessEvent(const SDL_Event& event);

			bool IsKeyPressed(Key key) const { return m_Keys[static_cast<uint16_t>(key)] == KeyState::Pressed; }
			bool IsKeyHeld(Key key) const { return m_Keys[static_cast<uint16_t>(key)] == KeyState::Pressed || m_Keys[static_cast<uint16_t>(key)] == KeyState::Held; }
			bool IsKeyReleased(Key key) const { return m_Keys[static_cast<uint16_t>(key)] == KeyState::Released; }

			float GetMouseDeltaX() const { return m_MouseDelta.x; }
			float GetMouseDeltaY() const { return m_MouseDelta.y; }

		private:
			static constexpr size_t MaxKeys = 512;
			std::array<KeyState, MaxKeys>m_Keys{};
			struct { float x, y; } m_MouseDelta{0.0f, 0.0f};
	};

}
