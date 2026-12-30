#pragma once

#include <SDL3/SDL_gpu.h>
#include <cstdint>
#include <vector>
#include "Nonbiri/Platform/Window.hpp"

//struct SDL_Renderer;
//struct SDL_FRect;

namespace Nonbiri {

	struct Color {
		std::uint8_t r = 0;
		std::uint8_t g = 0;
		std::uint8_t b = 0;
		std::uint8_t a = 255;
	};

	struct RectInstance {
	   float x, y, w, h;
		float r, g, b, a;
		float screenW, screenH;
		float _pad0 = 0.0f, _pad1 = 0.0f;
	};

	class Renderer {
		public:
			explicit Renderer(Window& window);
			~Renderer();

			Renderer(const Renderer&) = delete;
			Renderer& operator =(const Renderer&) = delete;

			void BeginFrame(const Color& clearColor = { 0, 0, 0, 255 });
			void EndFrame();
			void PrepareFrame();
			void RenderScene();
			void CreatePipeLine();
			void DrawFilledRect(float x, float y, float w, float h, const Color& color);
			void DisableVsync();
			SDL_GPUDevice* GetDevice() const { return m_Device; }
			SDL_Window* GetWindow() const { return m_Window; }
			SDL_GPUCommandBuffer* GetCommandBuffer() const { return m_CmdBuffer; }
			SDL_GPURenderPass* GetRenderPass() const { return m_RenderPass; }
			//SDL_Renderer* GetNativeRenderer() const { return m_Renderer; }

		private:
		   SDL_Window* m_Window = nullptr;
			SDL_GPUDevice* m_Device = nullptr;
			SDL_GPUCommandBuffer* m_CmdBuffer = nullptr;
			SDL_GPURenderPass* m_RenderPass = nullptr;
			SDL_FColor m_ClearColor{};
			//SDL_Renderer* m_Renderer = nullptr;

			SDL_GPUGraphicsPipeline* m_RectPipeline = nullptr;
			SDL_GPUBuffer* m_RectStorageBuffer = nullptr;
			SDL_GPUTransferBuffer* m_RectTransferBuffer = nullptr;
			std::uint32_t m_MaxRects = 10000;
			std::vector<RectInstance> m_RectBatch;
	};

}
