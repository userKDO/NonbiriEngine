#include "Nonbiri/Platform/GUI.hpp"
#include "Nonbiri/Platform/Renderer.hpp"
#include <Nonbiri/Platform/Window.hpp>
#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_render.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlgpu3.h>

namespace GUI {

	struct Buttons::Button {
		SDL_FRect rect {0.0f, 0.0f, 0.0f, 0.0f};
		bool hovered = false;
		bool pressed = false;
		bool visible = true;
		std::function<void()> onClick;
	};

	Buttons::Buttons() = default;
	Buttons::~Buttons() {
		ImGui_GarbageCollector();
	}

	ButtonID Buttons::createButton(float x, float y, float w, float h, std::function<void()> onClick) {
		Button btn;
		btn.rect = SDL_FRect{x, y, w, h};
		btn.onClick = std::move(onClick);
		m_Buttons.push_back(std::move(btn));
		return m_Buttons.size() - 1;
	}

	bool Buttons::pointInRect(float x, float y, const Button& btn) const {
		SDL_FPoint p{x, y};
		return SDL_PointInRectFloat(&p, &btn.rect);
	}

	void Buttons::handleButtonEvent(const SDL_Event& e) {
		for (auto& btn : m_Buttons) {
			if (!btn.visible) continue;

			if (e.type == SDL_EVENT_MOUSE_MOTION) {
				btn.hovered = pointInRect(e.motion.x, e.motion.y, btn);
			}
			else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
				if (pointInRect(e.button.x, e.button.y, btn)) {
					btn.pressed = true;
				}
			}
			else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
				if (btn.pressed && pointInRect(e.button.x, e.button.y, btn)) {
					if (btn.onClick) {
						btn.onClick();
					}
				}
				btn.pressed = false;
			}
		}
	}

	void Buttons::render(Nonbiri::Renderer& renderer) const {
	   (void)renderer;
	}
		//for (const auto& btn : m_Buttons) {
			//if (!btn.visible) continue;

			//Nonbiri::Color color{ 70, 130, 220, 255 };
			//if (btn.pressed) {
			//	color = { 50, 110, 200, 255 };
			//} else if (btn.hovered) {
			//	color = { 90, 155, 245, 255 };
			//}

			//renderer.DrawFilledRect(btn.rect.x, btn.rect.y, btn.rect.w, btn.rect.h, color);
			//}
			//}

	void Buttons::SetPosition(ButtonID id, float x, float y) {
		if (id < m_Buttons.size()) {
			m_Buttons[id].rect.x = x;
			m_Buttons[id].rect.y = y;
		}
	}

	void Buttons::SetVisible(ButtonID id, bool visible) {
		if (id < m_Buttons.size()) {
			m_Buttons[id].visible = visible;
		}
	}

	void Buttons::Init(Nonbiri::Window& window, Nonbiri::Renderer& renderer) {
	   if (m_Initialized) return;

	   IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable; // enables docking

		ImGui::StyleColorsDark();

		ImGui_ImplSDL3_InitForSDLGPU(window.GetNativeWindow());

		ImGui_ImplSDLGPU3_InitInfo initInfo{};
		initInfo.Device = renderer.GetDevice();
		initInfo.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(renderer.GetDevice(), window.GetNativeWindow());
		initInfo.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
		ImGui_ImplSDLGPU3_Init(&initInfo);
		m_Initialized = true;
	}

	void Buttons::ImGui_NewFrame() {
	   ImGui_ImplSDLGPU3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();
	}

	void Buttons::ImGui_Render() {
	   ImGui::Render();
	}

	void Buttons::ImGui_PrepareDrawData(Nonbiri::Renderer& renderer) {
	   if (auto* cmd = renderer.GetCommandBuffer()) {
			ImGui_ImplSDLGPU3_PrepareDrawData(ImGui::GetDrawData(), cmd);
		}
	}

	void Buttons::ImGui_SetRenderDrawData(Nonbiri::Renderer &renderer) {
	   auto* cmd = renderer.GetCommandBuffer();
		auto* pass = renderer.GetRenderPass();
		if (cmd && pass) {
		   ImGui_ImplSDLGPU3_RenderDrawData(ImGui::GetDrawData(), cmd, pass);
		}
	}

	// REALISATION OF OTHER GUI COMPONENTS HERE

	void Buttons::ImGui_ShowDemoWindow() {
	   ImGui::ShowDemoWindow();
		ImGui::Begin("GOLDA");
		ImGui::Text("TEST");
		ImGui::End();
	}

	void Buttons::ImGui_ShowProgressBar() {
	   float progress = 0.0f;
		ImGui::ProgressBar(progress);
	}

	void Buttons::ImGui_ShowFPS(const std::string& msg) {
	   ImGui::Text("%s: %.1f", msg.c_str(), ImGui::GetIO().Framerate);
	}
	// - - - - - - - - - - - - - - - - - - - - - - - - -

	void Buttons::ImGui_GarbageCollector() {
	   if (!m_Initialized) return;

	   SDL_WaitForGPUIdle(ImGui::GetIO().BackendRendererUserData ? nullptr : nullptr);

		ImGui_ImplSDLGPU3_Shutdown();
		ImGui_ImplSDL3_Shutdown();
	   ImGui::DestroyContext();

		m_Initialized = false;
	}

	void Buttons::ImGui_ProcessEvent(const SDL_Event &e) {
	   if (!m_Initialized) return;
		ImGui_ImplSDL3_ProcessEvent(&e);
	}

  void Buttons::ImGui_DrawApplication() {
    const ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(vp->WorkSize);

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_MenuBar;

    ImGui::Begin("Application", nullptr, flags);

    // Menu bar
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
          ImGui::MenuItem("New");
          ImGui::MenuItem("Open");
          ImGui::MenuItem("Save");
          ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Edit")) {
          ImGui::MenuItem("Chyoto");
          ImGui::EndMenu();
        }

        ImGui::EndMenuBar();
    }

    // Toolbar
    ImGui::Button("Scene");

    ImGui::Separator();

    // Reserve space for the status bar
    float height = ImGui::GetContentRegionAvail().y
                 - ImGui::GetFrameHeightWithSpacing();

    // Sidebar
    ImGui::BeginChild("Sidebar", ImVec2(200, height),
        ImGuiChildFlags_Borders |
        ImGuiChildFlags_ResizeX);

    ImGui::SeparatorText("Workspace");

    static int selected = 0;

    if (ImGui::Selectable("Projects", selected == 0))
        selected = 0;

    if (ImGui::Selectable("Documents", selected == 1))
        selected = 1;

    if (ImGui::Selectable("Settings", selected == 2))
        selected = 2;

    ImGui::EndChild();

    ImGui::SameLine();

    // Main content
    ImGui::BeginChild("Content", ImVec2(0, height),
                      ImGuiChildFlags_Borders);

    switch (selected) {
        case 0: ImGui::Text("Projects");  break;
        case 1: ImGui::Text("Documents"); break;
        case 2: ImGui::Text("Settings");  break;
    }

    ImGui::EndChild();

    // Status bar
    ImGui::TextDisabled("Ready");

    ImGui::End();
  }
}
