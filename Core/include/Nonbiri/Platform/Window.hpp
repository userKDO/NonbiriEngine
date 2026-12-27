#pragma once

#include <SDL3/SDL_render.h>
#include <cstdint>
#include <string>
#include <functional>

struct SDL_Window;

struct SDL_Renderer;
union SDL_Event;

namespace Nonbiri {

	struct WindowProps {
		std::string Title = "Nonbiri Engine";
		uint32_t Width = 1280;
		uint32_t Height = 720;

		uint32_t LogicalWidth = 0;
		uint32_t LogicalHeight = 0;
		SDL_RendererLogicalPresentation PresentationMode = SDL_LOGICAL_PRESENTATION_LETTERBOX;
	};

	class Window {
		public:
			using EventCallback = std::function<void(const SDL_Event&)>;

			explicit Window(const WindowProps& props = WindowProps());
			~Window();

			Window(const Window&) = delete;
			Window& operator=(const Window&) = delete;

			void SetEventCallback(EventCallback callback) { m_EventCallback = std::move(callback); }
			void PollEvents(bool& isRunning);

			void SetLogicalPresentation(uint32_t width, uint32_t height, SDL_RendererLogicalPresentation mode);

			static float GetTime();

			uint32_t GetWidth() const { return m_Data.Width; }
			uint32_t GetHeight() const { return m_Data.Height; }

			SDL_Window* GetNativeWindow() const { return m_Window; }
			SDL_Renderer* GetNativeRenderer() const { return m_Renderer; }
		private:
			SDL_Window* m_Window = nullptr;
			SDL_Renderer* m_Renderer = nullptr;
			WindowProps m_Data;
			EventCallback m_EventCallback;
	};


}
