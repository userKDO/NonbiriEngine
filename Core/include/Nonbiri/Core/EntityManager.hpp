#pragma once

#include <cstdint>
#include <string>
#include <memory>

namespace flecs {
    struct world;
}

using EntityID = uint64_t;
constexpr EntityID INVALID_ENTITY = 0;

namespace Entity {

    struct Position {
        float x = 0.0f;
        float y = 0.0f;
    };

    struct Velocity {
        float dx = 0.0f;
        float dy = 0.0f;
    };

    struct Health {
        int current = 100;
        int max = 100;
    };

    struct EnemyTag {};

    class EntityManager {
    public:
        // The caller owns the world and must keep it alive for this manager.
        explicit EntityManager(flecs::world& world);
        ~EntityManager();

        EntityManager(const EntityManager&) = delete;
        EntityManager& operator=(const EntityManager&) = delete;
        EntityManager(EntityManager&&) noexcept;
        EntityManager& operator=(EntityManager&&) noexcept;

        EntityID createEntity(const std::string& name = "");
        EntityID findEntity(const std::string& name) const;

        void destroyEntity(EntityID id);
        bool isAlive(EntityID id) const;

        void setPosition(EntityID id, float x, float y);
        Position getPosition(EntityID id) const;
        bool hasPosition(EntityID id) const;

        void setHealth(EntityID id, int current, int max);
        Health getHealth(EntityID id) const;
        void damageEntity(EntityID id, int amount);

    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
