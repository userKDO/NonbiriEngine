#include <Nonbiri/Nonbiri.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
	try {
		Nonbiri::WindowProps props;
		props.Title = "Nonbiri Engine - Sandbox";
		props.Width = 1280;
		props.Height = 720;
		
		Nonbiri::Application app(props);
		
		Entity::EntityManager entityManager(app.GetWorld());
	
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
	
		app.GetGUI().createButton(120.0f, 120.0f, 100.0f, 10.0f, [&app]() {
			Debug::Logger::LogInfo("Button does works!");
		});
	
		app.GetWorld().system<const Entity::Position, const Entity::Health>("StartupCheck")
			.kind(flecs::OnStart)
			.each([](flecs::entity e, const Entity::Position& pos, const Entity::Health& hp) {
				Debug::Logger::LogInfo("Startup entity {} at ({}, {}) with {}/{} HP",
					e.id(), pos.x, pos.y, hp.current, hp.max);
			});
			
		app.Run();
		entityManager.destroyEntity(player);
	} catch (const std::exception& e) {
		std::cerr << "Fatal Error: " << e.what() << "\n";
		return -1;
	}
	
	return 0;
}
