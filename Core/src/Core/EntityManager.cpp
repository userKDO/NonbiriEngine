#include "Nonbiri/Core/EntityManager.hpp"
#include "Nonbiri/Core/DebugTools.hpp"
#include "flecs.h"


namespace Entity {

    struct EntityManager::Impl {
        flecs::world world;
    };

    EntityManager::EntityManager() : m_impl(std::make_unique<Impl>()) {
        m_impl->world.system<Health>("CheckDeathSystem")
            .each([](flecs::entity e, Health& hp) {
                if (0 >= hp.current) {
                    e.destruct();
                }
            });
    }

    EntityManager::~EntityManager() = default;
    EntityManager::EntityManager(EntityManager&&) noexcept = default;
    EntityManager& EntityManager::operator=(EntityManager&&) noexcept = default;

    EntityID EntityManager::createEntity(const std::string& name) {
        flecs::entity e = name.empty()
            ? m_impl->world.entity()
            : m_impl->world.entity(name.c_str());
        Debug::Logger::LogInfo("Entity: {} created with ID: {}", name, e.id());
        return e.id();
    }

    EntityID EntityManager::findEntity(const std::string& name) const {
        flecs::entity e = m_impl->world.lookup(name.c_str());
        return e.is_valid() ? e.id() : INVALID_ENTITY;
    }

    void EntityManager::destroyEntity(EntityID id) {
        if (id == INVALID_ENTITY) return;
        flecs::entity e(m_impl->world, id);
        if (e.is_alive()) {
            e.destruct();
        }
    }

    bool EntityManager::isAlive(EntityID id) const {
        if (id == INVALID_ENTITY) return false;
        return flecs::entity(m_impl->world, id).is_alive();
    }

    void EntityManager::setPosition(EntityID id, float x, float y) {
        if (id == INVALID_ENTITY) return;
        flecs::entity e(m_impl->world, id);
        if (e.is_alive()) {
            e.set<Position>({x, y});
        }
    }

    Position EntityManager::getPosition(EntityID id) const {
        if (id != INVALID_ENTITY) {
            flecs::entity e(m_impl->world, id);
            if (e.is_alive() && e.has<Position>()) {
                return *e.get<Position>();
            }
        }
        return Position{0.0f, 0.0f};
    }

    bool EntityManager::hasPosition(EntityID id) const {
        if (id == INVALID_ENTITY) return false;
        flecs::entity e(m_impl->world, id);
        return e.is_alive() && e.has<Position>();
    }

    void EntityManager::setHealth(EntityID id, int current, int max) {
        if (id == INVALID_ENTITY) return;
        flecs::entity e(m_impl->world, id);
        if (e.is_alive()) {
            e.set<Health>({current, max});
        }
    }

    Health EntityManager::getHealth(EntityID id) const {
        if (id != INVALID_ENTITY) {
            flecs::entity e(m_impl->world, id);
            if (e.is_alive() && e.has<Health>()) {
				
                return *e.get<Health>();
            }
        }
        return Health{0, 0};
    }

    void EntityManager::damageEntity(EntityID id, int amount) {
        if (id == INVALID_ENTITY) return;
        flecs::entity e(m_impl->world, id);
        if (e.is_alive() && e.has<Health>()) {
            e.get_mut<Health>()->current -= amount;
        }
    }

    void EntityManager::update(float deltaTime) {
        m_impl->world.progress(deltaTime);
    }
}
