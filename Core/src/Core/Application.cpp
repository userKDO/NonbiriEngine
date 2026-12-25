#include "Nonbiri/Core/Application.hpp"
#include <SDL3/SDL.h>

namespace Nonbiri {
	
	Application::Application(const WindowProps& props) {
		m_Window = std::make_unique<Window>(props);
	}
	
	void Application::Run() {
		uint64_t lastTime = SDL_GetTicksNS();
		
		while(m_IsRunning) {
			uint64_t currentTime = SDL_GetTicksNS();
			float deltaTime = static_cast<float>(currentTime - lastTime) / 1'000'000'000.0f;
			lastTime = currentTime;
			
			PollEvents();
		
			SDL_Renderer* renderer = m_Window->GetNativeRenderer();
			SDL_SetRenderDrawColor(renderer, 30,30,35,255);
			SDL_RenderClear(renderer);
		
			m_World.progress(deltaTime);
		
			m_GUI.render(renderer);
			
			SDL_RenderPresent(renderer);
		}
	}
	
	void Application::PollEvents() {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				m_IsRunning = false;
			}
			
			m_GUI.handleButtonEvent(event);
		}
	}
	
	
}
