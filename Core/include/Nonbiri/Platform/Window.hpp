#pragma once

#include <cstdint>
#include <string>

struct SDL_Window;

struct SDL_Window;
struct SDL_Renderer;

namespace Nonbiri {
	
	struct WindowProps {
		std::string Title = "Nonbiri Engine";
		uint32_t Width = 1280;
		uint32_t Height = 720;
	};
	
	class Window {
		public:
			explicit Window(const WindowProps& props = WindowProps());
			~Window();
			
			Window(const Window&) = delete;
			Window& operator=(const Window&) = delete;
			
			uint32_t GetWidth() const { return m_Data.Width; }
			uint32_t GetHeight() const { return m_Data.Height; }
			SDL_Window* GetNativeWindow() const { return m_Window; }
			
			SDL_Renderer* GetNativeRenderer() const { return m_Renderer; }
			
		private:
			SDL_Window* m_Window = nullptr;
			WindowProps m_Data;
			
			SDL_Renderer* m_Renderer = nullptr;
	};
	

	
}
