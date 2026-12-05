#include "TerrainMap.h"
#include "TerrainProxy.h"
#include "Plains.h"
#include <stdexcept>

TerrainMap::TerrainMap(int width, int height) : width(width), height(height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Размеры карты должны быть положительными!");
    }

    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].reserve(width);
        for (int x = 0; x < width; ++x) {
            grid[y].push_back(std::make_unique<TerrainProxy>(std::make_unique<Plains>()));
        }
    }
}

bool TerrainMap::isValidPosition(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

bool TerrainMap::isValidPosition(const Position& pos) const {
    return isValidPosition(pos.x, pos.y);
}

void TerrainMap::setTerrain(int x, int y, std::unique_ptr<Terrain> terrain) {
    if (!isValidPosition(x, y)) {
        throw std::out_of_range("Координаты выходят за пределы карты при установке ландшафта!");
    }
    if (!terrain) {
        throw std::invalid_argument("Ландшафт не может быть nullptr!");
    }
    // Если передали не Proxy, автоматически оборачиваем в TerrainProxy
    if (dynamic_cast<TerrainProxy*>(terrain.get()) == nullptr) {
        grid[y][x] = std::make_unique<TerrainProxy>(std::move(terrain));
    } else {
        grid[y][x] = std::move(terrain);
    }
}

void TerrainMap::setTerrain(const Position& pos, std::unique_ptr<Terrain> terrain) {
    setTerrain(pos.x, pos.y, std::move(terrain));
}

Terrain* TerrainMap::getTerrain(int x, int y) const {
    if (!isValidPosition(x, y)) {
        return nullptr;
    }
    return grid[y][x].get();
}

Terrain* TerrainMap::getTerrain(const Position& pos) const {
    return getTerrain(pos.x, pos.y);
}

int TerrainMap::getWidth() const {
    return width;
}

int TerrainMap::getHeight() const {
    return height;
}
