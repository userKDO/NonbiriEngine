#include "Nonbiri/Platform/Renderer.hpp"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <stdexcept>

namespace Nonbiri {

	Renderer::Renderer(Window& window) : m_Window(window.GetNativeWindow()) {
	   m_Device = SDL_CreateGPUDevice(
			SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL,
			true,
			nullptr
		);
		if (!m_Device) {
		   throw std::runtime_error(std::string("Failed to create GPU device: ") + SDL_GetError());
		}

		if (!SDL_ClaimWindowForGPUDevice(m_Device, m_Window)) {
		   SDL_DestroyGPUDevice(m_Device);
			throw std::runtime_error(std::string("Failed to claim window: ") + SDL_GetError());
		}
	}

	Renderer::~Renderer() {
	   if (m_Device) {
			SDL_WaitForGPUIdle(m_Device);
			SDL_ReleaseWindowFromGPUDevice(m_Device, m_Window);
			SDL_DestroyGPUDevice(m_Device);
		}
	}

	void Renderer::BeginFrame(const Color& clearColor) {
		m_ClearColor = {
		   clearColor.r / 255.0f,
			clearColor.g / 255.0f,
			clearColor.b / 255.0f,
			clearColor.a / 255.0f
		};
	}

	void Renderer::PrepareFrame() {
	   m_CmdBuffer = SDL_AcquireGPUCommandBuffer(m_Device);
	}

	void Renderer::RenderScene() {
	   SDL_GPUTexture* swapchainTexture = nullptr;
		if (!SDL_WaitAndAcquireGPUSwapchainTexture(m_CmdBuffer, m_Window, &swapchainTexture, nullptr, nullptr) || !swapchainTexture) {
		   return;
		}

		SDL_GPUColorTargetInfo colorTarget{};
		colorTarget.texture = swapchainTexture;
		colorTarget.clear_color = m_ClearColor;
		colorTarget.load_op = SDL_GPU_LOADOP_CLEAR;
		colorTarget.store_op = SDL_GPU_STOREOP_STORE;

		m_RenderPass = SDL_BeginGPURenderPass(m_CmdBuffer, &colorTarget, 1, nullptr);
	}

	void Renderer::EndFrame() {
		if (m_RenderPass) {
		   SDL_EndGPURenderPass(m_RenderPass);
					m_RenderPass = nullptr;
		}
		if (m_CmdBuffer) {
		   SDL_SubmitGPUCommandBuffer(m_CmdBuffer);
			m_CmdBuffer = nullptr;
		}
	}


}
