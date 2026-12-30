#include "Nonbiri/Core/Application.hpp"
#include "Nonbiri/Platform/Renderer.hpp"
#include "Nonbiri/Platform/RawInput.hpp"
#include <memory>

namespace Nonbiri {

	Application::Application(const WindowProps& props) {
		m_Window = std::make_unique<Window>(props);
		m_Renderer = std::make_unique<Renderer>(*m_Window);
		m_RawInput = std::make_unique<RawInput>();

		m_GUI.Init(*m_Window, *m_Renderer);

		m_Window->SetEventCallback([this](const SDL_Event& e) {
		   m_GUI.ImGui_ProcessEvent(e);
			m_GUI.handleButtonEvent(e);
			m_RawInput->ProcessEvent(e);
			// New events add here
		});
	}

	Audio& Application::GetAudio() {
		if (!m_Audio) {
			m_Audio = std::make_unique<Audio>();
		}
		return *m_Audio;
	}

	void Application::Run() {
		float lastTime = Window::GetTime();

		while (m_IsRunning) {
			float currentTime = Window::GetTime();
			float deltaTime = currentTime - lastTime;
			lastTime = currentTime;

			m_RawInput->BeginFrame();

			m_Window->PollEvents(m_IsRunning);

			m_Renderer->BeginFrame();
			// frame started for ImGui
			m_GUI.ImGui_NewFrame();
			//m_GUI.ImGui_ShowDemoWindow();
			//m_GUI.ImGui_ShowProgressBar();
			//m_GUI.ImGui_ShowFPS("FPS: ");
      m_GUI.ImGui_DrawApplication();

			m_World.progress(deltaTime);
			m_Renderer->DrawFilledRect(200.0f, 150.0f, 100.0f, 100.0f, { 220, 70, 70, 255 });
			m_GUI.render(*m_Renderer);

			// Finalization and render of ImGui above all of these methods
			m_GUI.ImGui_Render();

			m_Renderer->PrepareFrame();
			m_GUI.ImGui_PrepareDrawData(*m_Renderer);

			m_Renderer->RenderScene();
			m_GUI.ImGui_SetRenderDrawData(*m_Renderer);

			m_Renderer->EndFrame();
		}
	}

}
