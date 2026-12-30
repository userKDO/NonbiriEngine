#include "Nonbiri/Core/EntityManager.hpp"
#include "Nonbiri/Core/DebugTools.hpp"
#include "flecs.h"


namespace Entity {

    struct EntityManager::Impl {
        flecs::world& world;
    };

    EntityManager::EntityManager(flecs::world& world) : m_impl(std::make_unique<Impl>(world)) {
        if (!world.lookup("CheckDeathSystem")) {
            world.system<const Health>("CheckDeathSystem")
                .each([](flecs::entity e, const Health& hp) {
                    if (hp.current <= 0) {
                        e.destruct();
                    }
                });
        }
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
        Debug::Logger::LogInfo("Entiity: (name:{}, ID: {}) found", name, e.id());
        return e.is_valid() ? e.id() : INVALID_ENTITY;
    }

    void EntityManager::destroyEntity(EntityID id) {
        if (id == INVALID_ENTITY) {
			Debug::Logger::LogWarning("There's no entity with id:{}", id);
			return;
		}
        flecs::entity e(m_impl->world, id);
        if (e.is_alive()) {
			Debug::Logger::LogInfo("Entity: (name:{}, ID:{}) destroyed", e.name().c_str(), e.id());
            e.destruct();
        }
    }

    bool EntityManager::isAlive(EntityID id) const {
        if (id == INVALID_ENTITY) {
			Debug::Logger::LogError("Invalid entity(ID:{})", id);
			return false;
		}
        return flecs::entity(m_impl->world, id).is_alive();
    }

    void EntityManager::setPosition(EntityID id, float x, float y) {
        if (id == INVALID_ENTITY) {
			Debug::Logger::LogError("Ivalid entity(ID:{})", id);
			return;
		}
        flecs::entity e(m_impl->world, id);
        if (e.is_alive()) {
			Debug::Logger::LogInfo("Entity(ID:{}) position set to: (x:{}, y:{})", e.id(), x, y);
            e.set<Position>({x, y});
        }
    }

    Position EntityManager::getPosition(EntityID id) const {
        if (id != INVALID_ENTITY) {
            flecs::entity e(m_impl->world, id);
            if (e.is_alive() && e.has<Position>()) {
				const Position* pos = e.get<Position>();
				Debug::Logger::LogInfo("Got entity(ID:{}) pos: x:{} y:{}", e.id(), pos->x, pos->y);
                return *pos;
            }
        }
        Debug::Logger::LogError("Entity does not exist");
        return Position{0.0f, 0.0f};
    }

    bool EntityManager::hasPosition(EntityID id) const {
        if (id == INVALID_ENTITY) return false;
        flecs::entity e(m_impl->world, id);
        return e.is_alive() && e.has<Position>();
    }

    void EntityManager::setHealth(EntityID id, int current, int max) {
        if (id == INVALID_ENTITY) {
			Debug::Logger::LogError("Entity with ID: {} does not exist", id);
			return;
		}
        flecs::entity e(m_impl->world, id);
        if (e.is_alive()) {
            e.set<Health>({current, max});
            Debug::Logger::LogInfo("Set Health to entity(ID:{}) to current:{}, max:{}", e.id(), current, max);
        }
    }

    Health EntityManager::getHealth(EntityID id) const {
        if (id != INVALID_ENTITY) {
            flecs::entity e(m_impl->world, id);
            if (e.is_alive() && e.has<Health>()) {
				const Health* hp = e.get<Health>();
				Debug::Logger::LogInfo("Entity's (ID:{}) health is: {}/{}", id, hp->current, hp->max);
                return *hp;
            }
        }
        Debug::Logger::LogError("Entity (ID:{}) does not exist. Returning default health: 0/0", id);
        return Health{0, 0};
    }

    void EntityManager::damageEntity(EntityID id, int amount) {
        if (id == INVALID_ENTITY) {
			Debug::Logger::LogInfo("Entity (ID:{}) does not exist", id);
			return;
		}
        flecs::entity e(m_impl->world, id);
        if (e.is_alive() && e.has<Health>()) {
            e.get_mut<Health>()->current -= amount;
            Debug::Logger::LogInfo("Damaged entity (ID:{}) with {} amount of damage", e.id(), amount);
        }
    }

}
