#include "TerrainProxy.h"
#include <typeinfo>

std::map<TerrainProxy::CacheKey, bool> TerrainProxy::passabilityCache;
std::map<TerrainProxy::CacheKey, double> TerrainProxy::speedCache;
std::map<TerrainProxy::CacheKey, double> TerrainProxy::defenseCache;

TerrainProxy::TerrainProxy(std::unique_ptr<Terrain> terrain)
    : realTerrain(std::move(terrain)) {}

bool TerrainProxy::isPassable(UnitType type) const {
    if (!realTerrain) return false;

    CacheKey key{std::type_index(typeid(*realTerrain)), type};
    auto it = passabilityCache.find(key);
    if (it != passabilityCache.end()) {
        return it->second;
    }

    bool result = realTerrain->isPassable(type);
    passabilityCache[key] = result;
    return result;
}

double TerrainProxy::getSpeedModifier(UnitType type) const {
    if (!realTerrain) return 1.0; // нейтральный множитель по контракту = 1

    CacheKey key{std::type_index(typeid(*realTerrain)), type};
    auto it = speedCache.find(key);
    if (it != speedCache.end()) {
        return it->second;
    }

    double result = realTerrain->getSpeedModifier(type);
    speedCache[key] = result;
    return result;
}

double TerrainProxy::getDefenseBonus(UnitType type) const {
    if (!realTerrain) return 0.0;

    CacheKey key{std::type_index(typeid(*realTerrain)), type};
    auto it = defenseCache.find(key);
    if (it != defenseCache.end()) {
        return it->second;
    }

    double result = realTerrain->getDefenseBonus(type);
    defenseCache[key] = result;
    return result;
}

void TerrainProxy::clearCache() {
    passabilityCache.clear();
    speedCache.clear();
    defenseCache.clear();
}
