#pragma once

#include <functional>
#include <vector>
#include <format>

union SDL_Event;

namespace Nonbiri {
	class Renderer;
	class Window;
}

namespace GUI {

	using ButtonID = std::size_t;

	class Buttons {
		private:
			struct Button;
			std::vector<Button> m_Buttons;

			bool pointInRect(float x, float y, const Button& btn) const;

			// ImGui methods
			bool m_Initialized = false;

			void ImGuiSDL3Init(Nonbiri::Window& window, Nonbiri::Renderer& renderer);
			void ImGuiImplSDLRenderer3Init(Nonbiri::Renderer& renderer);

			void ImGuiSDL3_NewFrame();
			void ImGuiSDLRenderer3_NewFrame();

		public:
			Buttons();
			~Buttons(); // destructor

			ButtonID createButton(float x, float y, float w, float h, std::function<void()> onClick = nullptr);

			void handleButtonEvent(const SDL_Event& e);

			void SetPosition(ButtonID id, float x, float y);
			void SetVisible(ButtonID id, bool visible);

			void render(Nonbiri::Renderer& renderer) const;

			// ImGui methods
			void Init(Nonbiri::Window& window, Nonbiri::Renderer& renderer);
			void ImGui_NewFrame();
			void ImGui_Render();
			//void ImGui_RenderClear();
			void ImGuiSetRenderDrawData(Nonbiri::Renderer& renderer);
			void ImGui_ProcessEvent(const SDL_Event& e);

			void ImGui_GarbageCollector();
			// Interface part
			void ImGui_ShowDemoWindow();
			void ImGui_ShowProgressBar();
			void ImGui_ShowFPS(const std::string& msg);
			template<typename... Args>
			static void ImGui_ShowFPS(std::format_string<Args...> fmt, Args&&... args) {
			   ImGui_ShowFPS(std::format(fmt, std::forward<Args>(args)...));
			}
	};

}
