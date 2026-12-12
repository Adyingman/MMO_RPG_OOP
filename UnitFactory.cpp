#include "UnitFactory.hpp"
#include <stdexcept>

std::unique_ptr<Unit> InfantryFactory::createUnit(UnitVariant variant, int startX, int startY) const {
    switch (variant) {
    case UnitVariant::First:
        return std::make_unique<Swordsman>(startX, startY);
    case UnitVariant::Second:
        return std::make_unique<Spearman>(startX, startY);
    default:
        throw std::invalid_argument("Error: unknown infantry unit variant");
    }
}

std::unique_ptr<Unit> ArcherFactory::createUnit(UnitVariant variant, int startX, int startY) const {
    switch (variant) {
    case UnitVariant::First:
        return std::make_unique<LightArcher>(startX, startY);
    case UnitVariant::Second:
        return std::make_unique<HeavyArcher>(startX, startY);
    default:
        throw std::invalid_argument("Error: unknown archer unit variant");
    }
}

std::unique_ptr<Unit> CavalryFactory::createUnit(UnitVariant variant, int startX, int startY) const {
    switch (variant) {
    case UnitVariant::First:
        return std::make_unique<Cataphract>(startX, startY);
    case UnitVariant::Second:
        return std::make_unique<HorseArcher>(startX, startY);
    default:
        throw std::invalid_argument("Error: unknown cavalry unit variant");
    }
}