#include "Nonbiri/Platform/AudioMixer.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>

namespace Nonbiri::Detail {

	static float ClampVolume(float volume) {
		return std::isfinite(volume) ? std::clamp(volume, 0.0f, 1.0f) : 0.0f;
	}

	void AudioMixer::Voice::SetMix(float volume, float pan) {
		volume = ClampVolume(volume);
		pan = std::isfinite(pan) ? std::clamp(pan, -1.0f, 1.0f) : 0.0f;
		Left = volume * (1.0f - std::max(pan, 0.0f));
		Right = volume * (1.0f + std::min(pan, 0.0f));
	}

	VoiceID AudioMixer::Play(SoundID sound, std::span<const float> samples, PlayOptions options) {
		if (sound == SoundID::Invalid || samples.empty() || samples.size() % 2 != 0)
			return VoiceID::Invalid;

		for (auto& voice : m_Voices) {
			if (voice.ID != VoiceID::Invalid) continue;

			voice = Voice{VoiceID{m_NextID++}, sound, samples, 0, options.Loop};
			voice.SetMix(options.Volume, options.Pan);
			return voice.ID;
		}
		return VoiceID::Invalid;
	}

	bool AudioMixer::IsPlaying(VoiceID id) const {
		return id != VoiceID::Invalid && std::ranges::find(m_Voices, id, &Voice::ID) != m_Voices.end();
	}

	void AudioMixer::Stop(VoiceID id) {
		auto voice = std::ranges::find(m_Voices, id, &Voice::ID);
		if (voice != m_Voices.end()) *voice = {};
	}

	void AudioMixer::StopSound(SoundID sound) {
		for (auto& voice : m_Voices) {
			if (voice.Sound == sound) voice = {};
		}
	}

	void AudioMixer::SetVoiceMix(VoiceID id, float volume, float pan) {
		auto voice = std::ranges::find(m_Voices, id, &Voice::ID);
		if (voice != m_Voices.end()) voice->SetMix(volume, pan);
	}

	void AudioMixer::SetMasterVolume(float volume) {
		m_MasterVolume = ClampVolume(volume);
	}

	void AudioMixer::Mix(std::span<float> output) {
		assert(output.size() % 2 == 0);
		std::ranges::fill(output, 0.0f);

		for (auto& voice : m_Voices) {
			if (voice.ID == VoiceID::Invalid) continue;
			for (std::size_t i = 0; i < output.size(); i += 2) {
				output[i]     += voice.Samples[voice.Cursor++] * voice.Left;
				output[i + 1] += voice.Samples[voice.Cursor++] * voice.Right;
				if (voice.Cursor == voice.Samples.size()) {
					if (!voice.Loop) {
						voice = {};
						break;
					}
					voice.Cursor = 0;
				}
			}
		}

		// Apply master gain before clipping so quiet mixes keep their headroom.
		for (float& sample : output) {
			sample = std::clamp(sample * m_MasterVolume, -1.0f, 1.0f);
		}
	}

}
