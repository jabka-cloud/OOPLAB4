#pragma once
#include <memory>
#include <map>
#include <typeindex>
#include <utility>
#include "Terrain.h"

class TerrainProxy : public Terrain {
private:
    std::unique_ptr<Terrain> realTerrain;

    // Кэш принадлежит классу TerrainProxy, а не конкретному объекту клетки
    using CacheKey = std::pair<std::type_index, UnitType>;
    static std::map<CacheKey, bool> passabilityCache;
    static std::map<CacheKey, double> speedCache;
    static std::map<CacheKey, double> defenseCache;

public:
    explicit TerrainProxy(std::unique_ptr<Terrain> terrain);
    ~TerrainProxy() override = default;

    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;

    static void clearCache();
};
