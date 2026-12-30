#include "Nonbiri/Platform/Renderer.hpp"
#include <Nonbiri/Nonbiri.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
	try {
		Nonbiri::WindowProps props;
		props.Title = "Nonbiri Engine - Sandbox";
		props.Width = 1920;
		props.Height = 1080;

		//props.LogicalWidth = 1920;
		//props.LogicalHeight = 1080;

		//props.PresentationMode = SDL_LOGICAL_PRESENTATION_LETTERBOX;

		Nonbiri::Application app(props);

		Entity::EntityManager entityManager(app.GetWorld());

		app.GetRenderer().DisableVsync();

		auto& input = app.GetInput();

		auto& audio = app.GetAudio();
		const auto click = audio.LoadWAV("assets/Piko-Pop.wav");

		EntityID player = entityManager.createEntity("player");
		entityManager.setPosition(player, 100.0f, 250.0f);
		entityManager.getPosition(player);
		entityManager.setHealth(player, 100, 100);
		entityManager.damageEntity(player, 30);

		entityManager.isAlive(player);

		entityManager.getHealth(player);

		app.GetGUI().createButton(540.0f, 335.0f, 200.0f, 50.0f, [&app]() {
			app.Close();
		});

		app.GetGUI().createButton(120.0f, 120.0f, 100.0f, 10.0f, [&audio, click]() {
			audio.Play(click, {.Volume = 0.6f});
			Debug::Logger::LogInfo("Button does works!");
		});

		app.GetWorld().system<const Entity::Position, const Entity::Health>("StartupCheck")
			.kind(flecs::OnStart)
			.each([](flecs::entity e, const Entity::Position& pos, const Entity::Health& hp) {
				Debug::Logger::LogInfo("Startup entity {} at ({}, {}) with {}/{} HP",
					e.id(), pos.x, pos.y, hp.current, hp.max);
			});

		app.GetWorld().system("InputSystem")
			.kind(flecs::OnUpdate)
			.run([&](flecs::iter& it) {
				if (input.IsKeyPressed(Nonbiri::Key::Escape)) {
					app.Close();
				}
			}); // here's all input

		app.Run();
		entityManager.destroyEntity(player);
	} catch (const std::exception& e) {
		std::cerr << "Fatal Error: " << e.what() << "\n";
		return -1;
	}

	return 0;
}
