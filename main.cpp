#include <Nonbiri/Nonbiri.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
	try {
		Nonbiri::WindowProps props;
		props.Title = "Nonbiri Engine - Sandbox";
		props.Width = 1280;
		props.Height = 720;
		
		Nonbiri::Application app(props);
		
		Entity::EntityManager entityManager;
		
		EntityID player = entityManager.createEntity("player");
	
		app.GetWorld().system("StartupCheck")
			.kind(flecs::OnStart)
			.run([](flecs::iter& it) {
				Debug::Logger::LogInfo("Flecs OnStart system executed");
			});
			
		app.Run();
	} catch (const std::exception& e) {
		std::cerr << "Fatal Error: " << e.what() << "\n";
		return -1;
	}
	
	return 0;
}
