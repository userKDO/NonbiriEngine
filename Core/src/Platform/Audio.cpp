#include "Nonbiri/Platform/Audio.hpp"
#include "Nonbiri/Core/DebugTools.hpp"
#include "Nonbiri/Platform/AudioMixer.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace Nonbiri {
	namespace {
		constexpr SDL_AudioSpec MixFormat{SDL_AUDIO_F32, 2, 48000};
		constexpr int FrameBytes = MixFormat.channels * sizeof(float);
		using Buffer = std::unique_ptr<Uint8, decltype(&SDL_free)>;

		struct Clip {
			Buffer Data;
			int Bytes;

			std::span<const float> Samples() const {
				return {reinterpret_cast<const float*>(Data.get()), static_cast<std::size_t>(Bytes) / sizeof(float)};
			}
		};

		// SDL already holds this lock when it calls FillStream.
		struct StreamLock {
			SDL_AudioStream* Stream;

			explicit StreamLock(SDL_AudioStream* stream) : Stream(stream) {
				if (!SDL_LockAudioStream(Stream)) throw std::runtime_error(SDL_GetError());
			}
			~StreamLock() { SDL_UnlockAudioStream(Stream); }
			StreamLock(const StreamLock&) = delete;
			StreamLock& operator=(const StreamLock&) = delete;
		};

		void SDLCALL FillStream(void* userdata, SDL_AudioStream* stream, int needed, int) {
			auto& mixer = *static_cast<Detail::AudioMixer*>(userdata);
			float buffer[512 * MixFormat.channels];
			while (needed > 0) {
				// Requests are in bytes. Always submit complete stereo frames.
				int bytes = std::min(needed, static_cast<int>(sizeof(buffer)));
				bytes = ((bytes + FrameBytes - 1) / FrameBytes) * FrameBytes;
				mixer.Mix({buffer, static_cast<std::size_t>(bytes) / sizeof(float)});
				if (!SDL_PutAudioStreamData(stream, buffer, bytes)) return;
				needed -= bytes;
			}
		}
	}

	struct Audio::Impl {
		Detail::AudioMixer Mixer;
		std::unordered_map<SoundID, Clip> Clips;
		std::uint64_t NextSound = 1;
		SDL_AudioStream* Stream = nullptr;
	};

	Audio::Audio() : m_Impl(std::make_unique<Impl>()) {
		if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
			Debug::Logger::LogWarning("Audio unavailable ({})", SDL_GetError());
			return;
		}

		auto* stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
			&MixFormat, FillStream, &m_Impl->Mixer);
		if (!stream || !SDL_ResumeAudioStreamDevice(stream)) {
			Debug::Logger::LogWarning("Audio playback unavailable ({})", SDL_GetError());
			if (stream) SDL_DestroyAudioStream(stream);
			SDL_QuitSubSystem(SDL_INIT_AUDIO);
			return;
		}
		m_Impl->Stream = stream;
	}

	Audio::~Audio() {
		if (m_Impl->Stream) {
			// Stop callbacks and close the device before releasing mixer data.
			SDL_DestroyAudioStream(m_Impl->Stream);
			SDL_QuitSubSystem(SDL_INIT_AUDIO);
		}
	}

	bool Audio::IsAvailable() const {
		return m_Impl->Stream != nullptr;
	}

	SoundID Audio::LoadWAV(const std::string& path) {
		if (!IsAvailable()) return SoundID::Invalid;

		SDL_AudioSpec source{};
		Uint8* raw = nullptr;
		Uint32 length = 0;
		if (!SDL_LoadWAV(path.c_str(), &source, &raw, &length)) {
			Debug::Logger::LogWarning("Could not load WAV '{}' ({})", path, SDL_GetError());
			return SoundID::Invalid;
		}
		Buffer original(raw, SDL_free);
		if (!length || length > std::numeric_limits<int>::max()) {
			Debug::Logger::LogWarning("Unsupported WAV size for '{}'", path);
			return SoundID::Invalid;
		}

		Uint8* converted = nullptr;
		int bytes = 0;
		if (!SDL_ConvertAudioSamples(&source, raw, static_cast<int>(length), &MixFormat, &converted, &bytes)) {
			Debug::Logger::LogWarning("Could not convert WAV '{}' ({})", path, SDL_GetError());
			return SoundID::Invalid;
		}
		Clip clip{Buffer(converted, SDL_free), bytes};
		if (bytes <= 0 || bytes % FrameBytes != 0) {
			Debug::Logger::LogWarning("Incomplete WAV data for '{}'", path);
			return SoundID::Invalid;
		}

		SoundID id{m_Impl->NextSound++};
		m_Impl->Clips.emplace(id, std::move(clip));
		return id;
	}

	void Audio::Unload(SoundID sound) {
		auto clip = m_Impl->Clips.find(sound);
		if (clip == m_Impl->Clips.end()) return;

		{
			StreamLock lock(m_Impl->Stream);
			m_Impl->Mixer.StopSound(sound);
		}
		m_Impl->Clips.erase(clip);
	}

	VoiceID Audio::Play(SoundID sound, PlayOptions options) {
		auto clip = m_Impl->Clips.find(sound);
		if (clip == m_Impl->Clips.end()) return VoiceID::Invalid;

		StreamLock lock(m_Impl->Stream);
		return m_Impl->Mixer.Play(sound, clip->second.Samples(), options);
	}

	bool Audio::IsPlaying(VoiceID voice) const {
		if (!IsAvailable()) return false;
		StreamLock lock(m_Impl->Stream);
		return m_Impl->Mixer.IsPlaying(voice);
	}

	void Audio::Stop(VoiceID voice) {
		if (!IsAvailable()) return;
		StreamLock lock(m_Impl->Stream);
		m_Impl->Mixer.Stop(voice);
	}

	void Audio::SetVoiceMix(VoiceID voice, float volume, float pan) {
		if (!IsAvailable()) return;
		StreamLock lock(m_Impl->Stream);
		m_Impl->Mixer.SetVoiceMix(voice, volume, pan);
	}

	void Audio::SetMasterVolume(float volume) {
		if (!IsAvailable()) return;
		StreamLock lock(m_Impl->Stream);
		m_Impl->Mixer.SetMasterVolume(volume);
	}

}
