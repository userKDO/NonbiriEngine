#pragma once

#include <cstdint>
#include "Nonbiri/Platform/Window.hpp"

struct SDL_Renderer;
struct SDL_FRect;

namespace Nonbiri {

	struct Color {
		std::uint8_t r = 0;
		std::uint8_t g = 0;
		std::uint8_t b = 0;
		std::uint8_t a = 255;
	};

	class Renderer {
		public:
			explicit Renderer(Window& window);
			~Renderer() = default;

			Renderer(const Renderer&) = delete;
			Renderer& operator =(const Renderer&) = delete;

			void BeginFrame(const Color& clearColor = { 30, 30, 35, 255 });
			void EndFrame();

			void DrawFilledRect(float x, float y, float w, float h, const Color& color);

			SDL_Renderer* GetNativeRenderer() const { return m_Renderer; }

		private:
			SDL_Renderer* m_Renderer = nullptr;
	};

}
