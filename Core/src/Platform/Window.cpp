#include "Nonbiri/Platform/Window.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_render.h>
#include <stdexcept>

namespace Nonbiri {

	Window::Window(const WindowProps& props) : m_Data(props) {
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			throw std::runtime_error(std::string("Failed to initialize SDL: ") + SDL_GetError());
		}

		m_Window = SDL_CreateWindow(
			m_Data.Title.c_str(),
			static_cast<int>(m_Data.Width),
			static_cast<int>(m_Data.Height),
			SDL_WINDOW_RESIZABLE
		);

		if (!m_Window) {
			SDL_Quit();
			throw std::runtime_error(std::string("Failed to create SDL Window: ") + SDL_GetError());
		}

		//m_Renderer = SDL_CreateRenderer(m_Window, nullptr);
		//if (!m_Renderer) {
		//	SDL_DestroyWindow(m_Window);
		//	SDL_Quit();
		//	throw std::runtime_error(std::string("Failed to create SDL Renderer: ") + SDL_GetError());
		//}

		//if (m_Data.LogicalWidth > 0 && m_Data.LogicalHeight > 0) {
		//   SetLogicalPresentation(m_Data.LogicalWidth, m_Data.LogicalHeight, m_Data.PresentationMode);
		//}

	}

	//void Window::SetLogicalPresentation(uint32_t width, uint32_t height, SDL_RendererLogicalPresentation mode) {
	//   m_Data.LogicalWidth = width;
	//	m_Data.LogicalHeight = height;
	//	m_Data.PresentationMode = mode;

	//	if (!SDL_SetRenderLogicalPresentation(m_Renderer, static_cast<int>(width), static_cast<int>(height), mode)) {
	//	   throw std::runtime_error(std::string("Failed to set logical presentation: ") + SDL_GetError());
	//	}
	//}

	Window::~Window() {
		//if (m_Renderer) {
		//	SDL_DestroyRenderer(m_Renderer);
		//}

		if (m_Window) {
			SDL_DestroyWindow(m_Window);
		}
		SDL_Quit();
	}

	void Window::PollEvents(bool& isRunning) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
		   //if (m_Data.LogicalWidth > 0 && m_Data.LogicalHeight > 0) {
			//	SDL_ConvertEventToRenderCoordinates(m_Renderer, &event);
			//}

			if (event.type == SDL_EVENT_QUIT) {
				isRunning = false;
			}
			if (m_EventCallback) {
				m_EventCallback(event);
			}
		}
	}

	float Window::GetTime() {
		return static_cast<float>(SDL_GetTicksNS()) / 1'000'000'000.0f;
	}

}
