# Sharing the Flecs world

Previously, `EntityManager` created a private Flecs world. Systems registered
through `app.GetWorld()` queried a different set of entities, so they could
never match the player created by the manager.

The [manager constructor](../Core/include/Nonbiri/Core/EntityManager.hpp) now
takes a `flecs::world&`. Pass `app.GetWorld()` when creating the manager. The
application owns the world and must outlive the manager.

## Migrating game code

Replace `Entity::EntityManager entities;` with
`Entity::EntityManager entities(app.GetWorld());` and remove any
`entities.update(deltaTime)` calls. [Application::Run](../Core/src/Core/Application.cpp)
already advances the world once per frame. The manager no longer has an
`update` method.

```cpp
#include <Nonbiri/Nonbiri.hpp>

int main() {
    Nonbiri::Application app;
    Entity::EntityManager entities(app.GetWorld());

    const EntityID player = entities.createEntity("player");
    entities.setPosition(player, 100.0f, 250.0f);

    app.GetWorld().system<Entity::Position>("MoveRight")
        .each([](flecs::iter& it, size_t, Entity::Position& pos) {
            pos.x += 60.0f * it.delta_time();
        });

    app.Run();
}
```

The system moves every entity with a position, including the player. Both
APIs access the same component. After the system runs, `entities.getPosition(player)`
reads the updated position. Likewise, `app.GetWorld().lookup("player").id()`
returns the ID from `createEntity`.

## Lifetime and cleanup

- Destroying the manager leaves the world and its entities alive. Use
  `destroyEntity` to remove an individual entity.
- The [manager implementation](../Core/src/Core/EntityManager.cpp) registers
  `CheckDeathSystem` once per world. It removes entities whose
  `Entity::Health::current` is zero or lower, including entities created
  directly through Flecs. Flecs can defer deletion until systems finish,
  so check liveness after the frame completes.
- For a standalone simulation, pass a caller-owned `flecs::world` and call
  `world.progress(deltaTime)` from that simulation's loop.

## Verifying the sandbox

In [main.cpp](../main.cpp), the player stays alive through `app.Run()`.
The application's `StartupCheck` system reads its position and health on
the first frame. Look for the same ID in the creation and startup logs,
with position `(100, 250)` and `70/100 HP` after 30 damage. The sandbox
destroys the player when the loop returns.
