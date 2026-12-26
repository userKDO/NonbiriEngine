#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace Nonbiri {

	enum class SoundID : std::uint64_t { Invalid = 0 };
	enum class VoiceID : std::uint64_t { Invalid = 0 };

	struct PlayOptions {
		float Volume = 1.0f; // 0 silent, 1 full
		float Pan = 0.0f;    // -1 left, 0 center, 1 right
		bool Loop = false;
	};

	// Game-thread interface. A sound can have several independent voices.
	class Audio {
	public:
		static constexpr std::size_t MaxVoices = 32;

		Audio();
		~Audio();
		Audio(const Audio&) = delete;
		Audio& operator=(const Audio&) = delete;

		bool IsAvailable() const;
		[[nodiscard]] SoundID LoadWAV(const std::string& path);
		void Unload(SoundID sound); // Also stops all voices using this sound.

		VoiceID Play(SoundID sound, PlayOptions options = {});
		bool IsPlaying(VoiceID voice) const;
		void Stop(VoiceID voice);
		void SetVoiceMix(VoiceID voice, float volume, float pan);
		void SetMasterVolume(float volume);

	private:
		struct Impl;
		std::unique_ptr<Impl> m_Impl;
	};

}
