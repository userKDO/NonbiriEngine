#pragma once

#include "Nonbiri/Platform/Window.hpp"
#include "Nonbiri/Platform/Renderer.hpp"
#include "Nonbiri/Platform/Audio.hpp"
#include "Nonbiri/Platform/RawInput.hpp"
#include "Nonbiri/Platform/GUI.hpp"
#include <flecs.h>
#include <memory>

namespace GUI {
   class Buttons;
}

namespace Nonbiri {

	class Application {
		public:
			explicit Application(const WindowProps& props = WindowProps());
			virtual ~Application() = default;

			void Run();
			void Close() { m_IsRunning = false; }

			flecs::world& GetWorld() { return m_World; }
			Window& GetWindow() { return *m_Window; }
			Renderer& GetRenderer() { return *m_Renderer; }
			Audio& GetAudio();
			GUI::Buttons& GetGUI() { return m_GUI; }
			RawInput& GetInput() { return *m_RawInput; }

		private:
			std::unique_ptr<Window> m_Window;
			std::unique_ptr<Renderer> m_Renderer;
			// Destroy audio before Window shuts down SDL.
			std::unique_ptr<Audio> m_Audio;
			std::unique_ptr<RawInput> m_RawInput;
			GUI::Buttons m_GUI;
			flecs::world m_World;
			bool m_IsRunning = true;
	};

}
