# NonbiriEngine architecture

## Alpha 0.6 baseline

This snapshot describes `d4f5a8e` on `main` before the audio addition. CMake builds
`Core/src` into the static `NonbiriCore` library. Its public headers live under
`Core/include/Nonbiri`. The sandbox in `main.cpp` links this library as
`NonbiriApp` and includes `<Nonbiri/Nonbiri.hpp>`.

```text
NonbiriApp (main.cpp)
├── Nonbiri::Application
│   ├── Window         owns the native SDL window and renderer, polls events
│   ├── Renderer       borrows the native renderer from Window
│   ├── GUI::Buttons   handles mouse events and draws through Renderer
│   └── flecs::world   runs systems registered through GetWorld()
└── Entity::EntityManager
    └── flecs::world   separate world, advanced by EntityManager::update()
```

Each frame, `Application::Run()` computes elapsed time, calls
`Window::PollEvents()`, begins a render frame, advances its Flecs world, renders
the buttons and ends the frame. The window forwards events to the GUI through a
callback installed by `Application`. `RawInput` exists separately and is not
wired into this loop. Entity IDs belong to their own world.

## Audio addition

`Application::GetAudio()` creates one [Audio](../Core/include/Nonbiri/Platform/Audio.hpp)
on first use. Like `Renderer`, it lives in the platform layer. Its implementation
keeps SDL types private. The frame loop, window, GUI and both worlds stay unchanged.

```text
Game thread                                    SDL audio callback
LoadWAV → decoded stereo samples ─────────────→ AudioMixer reads samples
Play / Stop / SetVoiceMix → voice slots ──────→ mixes into a stereo buffer
                                               ↓
                                               SDL audio stream → default device
```

A **sound** is a reusable buffer. A **voice** is one playback of that buffer
with its own cursor, left and right gains, and loop setting. Loading once lets
several buttons or entities play the same sound at the same time. Keep handles
within the `Audio` instance that created them.

### UI click

Add this after constructing `app` and before `app.Run()`. Supply a WAV file
relative to the program's working directory. The button still works with a
missing file or device because playing an invalid sound is harmless.

```cpp
auto& audio = app.GetAudio();
const auto click = audio.LoadWAV("assets/click.wav");

app.GetGUI().createButton(20, 20, 160, 40, [&audio, click] {
    audio.Play(click, {.Volume = 0.6f});
    Debug::Logger::LogInfo("Button pressed");
});
```

### Moving sound source

Keep spatial decisions in game code. This example starts a loop once, then
updates its stereo balance and distance attenuation from a main-thread Flecs
system. It uses a listener at the world origin and a range of 600 world units.
Include `<algorithm>` and `<cmath>` for the math.

```cpp
struct Emitter { Nonbiri::VoiceID Voice; };

auto& audio = app.GetAudio();
auto& world = app.GetWorld();
const auto wind = audio.LoadWAV("assets/wind.wav");
const auto voice = audio.Play(wind, {.Volume = 0.0f, .Loop = true});

world.entity("Wind")
    .set<Entity::Position>({150.0f, 50.0f})
    .set<Emitter>({voice});

world.system<const Entity::Position, const Emitter>("UpdateAudio")
    .each([&audio](const Entity::Position& pos, const Emitter& emitter) {
        const float distance = std::hypot(pos.x, pos.y);
        const float volume = std::max(0.0f, 1.0f - distance / 600.0f);
        audio.SetVoiceMix(emitter.Voice, volume, pos.x / 600.0f);
    });

world.observer<Emitter>().event(flecs::OnRemove)
    .each([&audio](Emitter& emitter) { audio.Stop(emitter.Voice); });
```

The removal observer stops a loop when its emitter goes away. Use
`audio.Unload(wind)` when the scene no longer needs the asset. This stops
every voice playing that sound and releases the samples.

### Playback rules

- Call the public API on the game thread. Load trusted WAV assets during scene
  setup. [SDL_LoadWAV](https://wiki.libsdl.org/SDL3/SDL_LoadWAV) and
  [SDL_ConvertAudioSamples](https://wiki.libsdl.org/SDL3/SDL_ConvertAudioSamples)
  decode and convert each load to interleaved stereo floats at 48 kHz.
  Each second occupies about 375 KiB. Long music tracks would benefit from a
  separate streaming decoder.
- `IsAvailable()` reports whether playback opened. Initialization failures
  produce a warning and let the game continue. Load failures return
  `SoundID::Invalid`. Unknown sounds and requests beyond the 32 simultaneous
  voices return `VoiceID::Invalid`. Finished slots get fresh IDs when reused.
- Volume and master volume range from 0 to 1. Pan ranges from −1 (left) to
  +1 (right). Center preserves both channels. The mixer attenuates the opposite
  channel as pan moves off center. It applies master gain to the sum before
  clipping each sample to [−1, 1].
- `IsPlaying()` tracks the mixer cursor. Samples already submitted to the
  device may remain audible briefly after a stop or natural completion.

### Threading and lifetime

[SDL_OpenAudioDeviceStream](https://wiki.libsdl.org/SDL3/SDL_OpenAudioDeviceStream)
opens a paused playback stream. Audio resumes it once the mixer is ready.
The [callback](https://wiki.libsdl.org/SDL3/SDL_AudioStreamCallback) fills requests
in chunks of up to 512 stereo frames. It reads fixed voice slots and immutable
samples, with no game callbacks, ECS access, file reads or logging.

SDL holds the [stream lock](https://wiki.libsdl.org/SDL3/SDL_LockAudioStream)
during the callback. Game-thread voice changes take the same lock briefly.
Loading and freeing buffers happen outside the lock. Unload first clears all
voices borrowing the buffer under the lock.

Application members are destroyed in reverse declaration order. The Flecs world
and GUI release their callbacks first. Audio destroys its stream, closing the
device before its buffers disappear, then releases the audio subsystem.
`Window` calls `SDL_Quit()` last.

## Verification

With SDL3 development files available and Flecs accessible to CMake, run

```sh
cmake -S . -B build-audio -DNONBIRI_BUILD_TESTS=ON
cmake --build build-audio --target NonbiriApp NonbiriAudioTests
ctest --test-dir build-audio --output-on-failure
```

The tests compare exact mixer samples, play a short in-memory fixture saved as
a WAV through SDL's dummy driver, run an application frame and exercise startup
with a missing audio driver. They require no display or speakers.
