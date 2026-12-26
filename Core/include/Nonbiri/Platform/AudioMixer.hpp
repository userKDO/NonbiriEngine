#pragma once

#include "Nonbiri/Platform/Audio.hpp"
#include <array>
#include <span>

namespace Nonbiri::Detail {

	// All buffers contain interleaved stereo floats. Audio owns the samples.
	class AudioMixer {
	public:
		VoiceID Play(SoundID sound, std::span<const float> samples, PlayOptions options);
		bool IsPlaying(VoiceID id) const;
		void Stop(VoiceID id);
		void StopSound(SoundID sound);
		void SetVoiceMix(VoiceID id, float volume, float pan);
		void SetMasterVolume(float volume);
		void Mix(std::span<float> output);

	private:
		struct Voice {
			VoiceID ID{};
			SoundID Sound{};
			std::span<const float> Samples;
			std::size_t Cursor = 0;
			bool Loop = false;
			float Left = 1.0f;
			float Right = 1.0f;

			void SetMix(float volume, float pan);
		};

		std::array<Voice, Audio::MaxVoices> m_Voices{};
		std::uint64_t m_NextID = 1;
		float m_MasterVolume = 1.0f;
	};

}
