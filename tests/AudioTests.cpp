#include <Nonbiri/Nonbiri.hpp>
#include "Platform/AudioMixer.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
	using namespace Nonbiri;

	void Check(bool condition, const char* message) {
		if (!condition) throw std::runtime_error(message);
	}

	void TestMixer() {
		Detail::AudioMixer mixer;
		constexpr SoundID sound{1};
		constexpr std::array clip{1.0f, -1.0f, 0.5f, -0.5f};
		std::array<float, 6> out{};

		auto left = mixer.Play(sound, clip, {.Pan = -1.0f, .Loop = true});
		auto right = mixer.Play(sound, clip, {.Volume = 0.5f, .Pan = 1.0f});
		mixer.Mix(out);
		Check(out == std::array{1.0f, -0.5f, 0.5f, -0.25f, 1.0f, 0.0f}, "overlap and loop boundary");
		Check(mixer.IsPlaying(left) && !mixer.IsPlaying(right), "one-shot completion");

		auto next = mixer.Play(sound, clip, {});
		mixer.Stop(right);
		Check(mixer.IsPlaying(next), "stale handle stopped reused slot");
		mixer.SetVoiceMix(left, 1.0f, 0.0f);
		mixer.SetMasterVolume(0.5f);
		mixer.Mix(out);
		Check(out == std::array{0.75f, -0.75f, 0.75f, -0.75f, 0.25f, -0.25f}, "cursor and master gain");
		mixer.StopSound(sound);
		mixer.Mix(out);
		Check(out == std::array<float, 6>{}, "silence after stop");

		for (std::size_t i = 0; i < Audio::MaxVoices; ++i)
			Check(mixer.Play(sound, clip, {}) != VoiceID::Invalid, "voice allocation");
		Check(mixer.Play(sound, clip, {}) == VoiceID::Invalid, "voice limit");
		mixer.Mix(out);
		Check(out == std::array{1.0f, -1.0f, 1.0f, -1.0f, 0.0f, 0.0f}, "output clipping");
	}

	void TestPlayback(Audio& audio) {
		Check(audio.IsAvailable(), "dummy playback device failed");
		Check(audio.LoadWAV("nonbiri-missing.wav") == SoundID::Invalid, "missing file accepted");

		// 8 kHz mono unsigned PCM exercises conversion to the stereo mix format.
		constexpr Uint8 wav[] = {
			'R','I','F','F', 44,0,0,0, 'W','A','V','E', 'f','m','t',' ',
			16,0,0,0, 1,0, 1,0, 0x40,0x1f,0,0, 0x40,0x1f,0,0, 1,0, 8,0,
			'd','a','t','a', 8,0,0,0, 128,130,132,130,128,126,124,126
		};
		const char* path = "nonbiri-audio-test.wav";
		Check(SDL_SaveFile(path, wav, sizeof(wav)), "test WAV creation");
		auto sound = audio.LoadWAV(path);
		auto ambient = audio.LoadWAV(path);
		SDL_RemovePath(path);
		Check(sound != SoundID::Invalid && ambient != SoundID::Invalid, "WAV load");

		auto loop = audio.Play(sound, {.Loop = true});
		auto once = audio.Play(sound);
		Check(loop != VoiceID::Invalid && once != VoiceID::Invalid && loop != once, "independent voices");
		const auto deadline = SDL_GetTicks() + 2000;
		while (audio.IsPlaying(once) && SDL_GetTicks() < deadline) SDL_Delay(5);
		Check(!audio.IsPlaying(once) && audio.IsPlaying(loop), "SDL callback did not advance");
		audio.SetVoiceMix(loop, 0.5f, 0.25f);
		audio.SetMasterVolume(0.75f);
		audio.Stop(loop);
		Check(!audio.IsPlaying(loop), "stop");

		auto another = audio.Play(sound, {.Loop = true});
		auto background = audio.Play(ambient, {.Loop = true});
		audio.Unload(sound);
		Check(!audio.IsPlaying(another) && audio.Play(sound) == VoiceID::Invalid, "unload");
		// Leave an unrelated loop active through Application teardown.
		Check(audio.IsPlaying(background), "unload stopped a different sound");
	}

	void TestApplication(bool unavailable) {
		Application app;
		Check(!SDL_WasInit(SDL_INIT_AUDIO), "audio should open lazily");
		auto& audio = app.GetAudio();
		Check(&audio == &app.GetAudio(), "application must reuse its audio service");
		if (unavailable) {
			Check(!audio.IsAvailable(), "expected missing driver");
			Check(audio.LoadWAV("unused.wav") == SoundID::Invalid, "load without device");
			Check(audio.Play(SoundID{1}) == VoiceID::Invalid, "play without device");
			audio.Stop(VoiceID::Invalid);
		} else {
			TestPlayback(audio);
		}

		app.GetWorld().system("CloseAfterFrame").kind(flecs::OnStart).run(
			[&app](flecs::iter&) { app.Close(); });
		app.Run();
	}
}

int main(int argc, char** argv) {
	try {
		TestMixer();
		TestApplication(argc > 1 && std::string_view(argv[1]) == "unavailable");
		Check(!SDL_WasInit(SDL_INIT_AUDIO), "audio subsystem still active");
	} catch (const std::exception& e) {
		std::cerr << e.what() << '\n';
		return 1;
	}
	return 0;
}
