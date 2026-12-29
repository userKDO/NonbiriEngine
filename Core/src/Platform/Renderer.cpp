#include "Nonbiri/Platform/Renderer.hpp"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_video.h>
#include <cstddef>
#include <cstdint>
#include <ios>
#include <stdexcept>
#include <fstream>
#include <cstring>
#include <vector>

namespace Nonbiri {

   namespace {
      std::vector<std::uint8_t> ReadBinaryFile(const std::string& path) {
         std::ifstream file(path, std::ios::binary | std::ios::ate);
         if (!file) {
            throw std::runtime_error("Failed to open shader file: " + path);
         }
         std::size_t size = static_cast<std::size_t>(file.tellg());
         std::vector<std::uint8_t> buffer(size);
         file.seekg(0);
         file.read(reinterpret_cast<char*>(buffer.data()), size);

         return buffer;
      }
   }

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

		std::uint32_t bufferSize = m_MaxRects * sizeof(RectInstance);

		SDL_GPUBufferCreateInfo bufInfo{};
		bufInfo.usage = SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ;
		bufInfo.size = bufferSize;
		m_RectStorageBuffer = SDL_CreateGPUBuffer(m_Device, &bufInfo);

		SDL_GPUTransferBufferCreateInfo transInfo{};
		transInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
		transInfo.size = bufferSize;
		m_RectTransferBuffer = SDL_CreateGPUTransferBuffer(m_Device, &transInfo);

		CreatePipeLine();
	}

	Renderer::~Renderer() {
	   if (m_Device) {
			SDL_WaitForGPUIdle(m_Device);
			if (m_RectPipeline) SDL_ReleaseGPUGraphicsPipeline(m_Device, m_RectPipeline);
			if (m_RectStorageBuffer) SDL_ReleaseGPUBuffer(m_Device, m_RectStorageBuffer);
			if (m_RectTransferBuffer) SDL_ReleaseGPUTransferBuffer(m_Device, m_RectTransferBuffer);
			SDL_ReleaseWindowFromGPUDevice(m_Device, m_Window);
			SDL_DestroyGPUDevice(m_Device);
		}
	}

	void Renderer::CreatePipeLine() {
	   auto vertCode = ReadBinaryFile(std::string(SHADER_DIR) + "/rect.vert.spv");
		auto fragCode = ReadBinaryFile(std::string(SHADER_DIR) + "/rect.frag.spv");

		SDL_GPUShaderCreateInfo vertInfo{};
		vertInfo.code = vertCode.data();
		vertInfo.code_size = vertCode.size();
		vertInfo.entrypoint = "main";
		vertInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;
		vertInfo.stage = SDL_GPU_SHADERSTAGE_VERTEX;
		vertInfo.num_storage_buffers = 1;
		vertInfo.num_uniform_buffers = 0;
		SDL_GPUShader* vertShader = SDL_CreateGPUShader(m_Device, &vertInfo);

		SDL_GPUShaderCreateInfo fragInfo{};
		fragInfo.code = fragCode.data();
		fragInfo.code_size = fragCode.size();
		fragInfo.entrypoint = "main";
		fragInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;
		fragInfo.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
		SDL_GPUShader* fragShader = SDL_CreateGPUShader(m_Device, &fragInfo);

		SDL_GPUColorTargetDescription colorDesc{};
		colorDesc.format = SDL_GetGPUSwapchainTextureFormat(m_Device, m_Window);
		colorDesc.blend_state.enable_blend = true;
		colorDesc.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
		colorDesc.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
		colorDesc.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
		colorDesc.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
		colorDesc.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
		colorDesc.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;

		SDL_GPUGraphicsPipelineCreateInfo pipeInfo{};
		pipeInfo.vertex_shader = vertShader;
		pipeInfo.fragment_shader = fragShader;
		pipeInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
		pipeInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
		pipeInfo.target_info.color_target_descriptions = &colorDesc;
		pipeInfo.target_info.num_color_targets = 1;

		m_RectPipeline = SDL_CreateGPUGraphicsPipeline(m_Device, &pipeInfo);

		SDL_ReleaseGPUShader(m_Device, vertShader);
		SDL_ReleaseGPUShader(m_Device, fragShader);

	}

	void Renderer::BeginFrame(const Color& clearColor) {
		m_ClearColor = {
		   clearColor.r / 255.0f,
			clearColor.g / 255.0f,
			clearColor.b / 255.0f,
			clearColor.a / 255.0f
		};
		m_RectBatch.clear();
	}

	void Renderer::DrawFilledRect(float x, float y, float w, float h, const Color& color) {
	   if (m_RectBatch.size() >= m_MaxRects) return;

		int winW = 0, winH = 0;
		SDL_GetWindowSizeInPixels(m_Window, &winW, &winH);
		m_RectBatch.push_back({
		   x, y, w, h,
			color.r / 255.0f,
			color.g / 255.0f,
			color.b / 255.0f,
			color.a / 255.0f,
			static_cast<float>(winW),
			static_cast<float>(winH)
		});
	}

	void Renderer::PrepareFrame() {
	   m_CmdBuffer = SDL_AcquireGPUCommandBuffer(m_Device);

		if (!m_RectBatch.empty()) {
		   std::uint32_t dataSize = static_cast<std::uint32_t>(m_RectBatch.size() * sizeof(RectInstance));

					void* mapped = SDL_MapGPUTransferBuffer(m_Device, m_RectTransferBuffer, true);
					std::memcpy(mapped, m_RectBatch.data(), dataSize);
					SDL_UnmapGPUTransferBuffer(m_Device, m_RectTransferBuffer);

					SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(m_CmdBuffer);
					SDL_GPUTransferBufferLocation src{ m_RectTransferBuffer, 0 };
					SDL_GPUBufferRegion dst{ m_RectStorageBuffer, 0, dataSize};
					SDL_UploadToGPUBuffer(copyPass, &src, &dst, true);
					SDL_EndGPUCopyPass(copyPass);
		}
	}

	void Renderer::RenderScene() {
	   SDL_GPUTexture* swapchainTexture = nullptr;
		std::uint32_t w = 0, h = 0;
		if (!SDL_WaitAndAcquireGPUSwapchainTexture(m_CmdBuffer, m_Window, &swapchainTexture, &w, &h) || !swapchainTexture) {
		   return;
		}

		SDL_GPUColorTargetInfo colorTarget{};
		colorTarget.texture = swapchainTexture;
		colorTarget.clear_color = m_ClearColor;
		colorTarget.load_op = SDL_GPU_LOADOP_CLEAR;
		colorTarget.store_op = SDL_GPU_STOREOP_STORE;

		m_RenderPass = SDL_BeginGPURenderPass(m_CmdBuffer, &colorTarget, 1, nullptr);

		if (!m_RectBatch.empty()) {
		   SDL_BindGPUGraphicsPipeline(m_RenderPass, m_RectPipeline);

			float screenSize[2] = { static_cast<float>(w), static_cast<float>(h) };
			SDL_PushGPUVertexUniformData(m_CmdBuffer, 0, screenSize, sizeof(screenSize));
			SDL_BindGPUVertexStorageBuffers(m_RenderPass, 0, &m_RectStorageBuffer, 1);
			SDL_DrawGPUPrimitives(m_RenderPass, static_cast<std::uint32_t>(m_RectBatch.size() * 6), 1, 0, 0);
		}
	}

	void Renderer::DisableVsync() {
	   SDL_SetGPUSwapchainParameters(m_Device, m_Window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_IMMEDIATE);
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
