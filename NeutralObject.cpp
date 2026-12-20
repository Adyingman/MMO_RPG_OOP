#include "NeutralObject.hpp"
#include <iostream>
#include <stdexcept>

void InfantryBuffStrategy::apply(Unit& unit) const {
    unit.heal(25);
    std::cout << "  [Strategy: InfantryBuff] Unit ID " << unit.getId()
        << " (" << unit.getType() << ") restored +25 HP (shield fortification).\n";
}

std::string InfantryBuffStrategy::getStrategyName() const {
    return "InfantryBuffStrategy";
}

void ArcherBuffStrategy::apply(Unit& unit) const {
    unit.heal(35);
    std::cout << "  [Strategy: ArcherBuff] Unit ID " << unit.getId()
        << " (" << unit.getType() << ") restored +35 HP (eagle eye focus).\n";
}

std::string ArcherBuffStrategy::getStrategyName() const {
    return "ArcherBuffStrategy";
}

void CavalryBuffStrategy::apply(Unit& unit) const {
    unit.heal(15);
    std::cout << "  [Strategy: CavalryBuff] Unit ID " << unit.getId()
        << " (" << unit.getType() << ") restored +15 HP (reduced altar affinity).\n";
}

std::string CavalryBuffStrategy::getStrategyName() const {
    return "CavalryBuffStrategy";
}

ResourceCollectStrategy::ResourceCollectStrategy(int gold) : goldAmount(gold) {
    if (gold < 0) {
        throw std::invalid_argument("Error: gold amount cannot be negative");
    }
}

void ResourceCollectStrategy::apply(Unit& unit) const {
    unit.heal(10); // Небольшой моральный бонус + сбор золота
    std::cout << "  [Strategy: ResourceCollect] Unit ID " << unit.getId()
        << " collected " << goldAmount << " gold and +10 HP.\n";
}

std::string ResourceCollectStrategy::getStrategyName() const {
    return "ResourceCollectStrategy";
}

TrapDamageStrategy::TrapDamageStrategy(int damage) : rawDamage(damage) {
    if (damage < 0) {
        throw std::invalid_argument("Error: trap damage cannot be negative");
    }
}

void TrapDamageStrategy::apply(Unit& unit) const {
    std::cout << "  [Strategy: TrapDamage] Trap deals " << rawDamage
        << " raw damage to Unit ID " << unit.getId() << ".\n";
    unit.takeDamage(rawDamage);
}

std::string TrapDamageStrategy::getStrategyName() const {
    return "TrapDamageStrategy";
}

HealStrategy::HealStrategy(int heal) : healAmount(heal) {
    if (heal < 0) {
        throw std::invalid_argument("Error: heal amount cannot be negative");
    }
}

void HealStrategy::apply(Unit& unit) const {
    unit.heal(healAmount);
    std::cout << "  [Strategy: Heal] EnergySource healed Unit ID " << unit.getId()
        << " by +" << healAmount << " HP (current: "
        << unit.getHealth().getCurrent() << "/" << unit.getHealth().getMax() << ").\n";
}

std::string HealStrategy::getStrategyName() const {
    return "HealStrategy";
}



NeutralObject::NeutralObject(int posX, int posY, std::unique_ptr<IInteractionStrategy> initStrategy)
    : x(posX), y(posY), strategy(std::move(initStrategy)) {
    if (!strategy) {
        throw std::invalid_argument("Error: NeutralObject requires a valid strategy");
    }
}

int NeutralObject::getX() const {
    return x;
}

int NeutralObject::getY() const {
    return y;
}

void NeutralObject::setStrategy(std::unique_ptr<IInteractionStrategy> newStrategy) {
    if (!newStrategy) {
        throw std::invalid_argument("Error: strategy cannot be null");
    }
    strategy = std::move(newStrategy);
}

void NeutralObject::interact(Unit& unit) {
    if (unit.getHealth().isZero()) {
        throw std::runtime_error("Error: dead unit cannot interact with objects");
    }
    strategy->apply(unit);
}

void NeutralObject::collect(Unit& unit) {
    std::cout << "[Action: collect] Unit ID " << unit.getId() << " collects from " << getName() << "\n";
    interact(unit);
}

void NeutralObject::trigger(Unit& unit) {
    std::cout << "[Action: trigger] Unit ID " << unit.getId() << " triggers " << getName() << "\n";
    interact(unit);
}

void NeutralObject::empower(Unit& unit) {
    std::cout << "[Action: empower] Unit ID " << unit.getId() << " empowered by " << getName() << "\n";
    interact(unit);
}



Unit& operator+=(Unit& unit, NeutralObject& obj) {
    obj.empower(unit);
    return unit;
}

Unit& operator-=(Unit& unit, NeutralObject& obj) {
    obj.trigger(unit);
    return unit;
}

bool operator==(const NeutralObject& lhs, const NeutralObject& rhs) {
    return lhs.getName() == rhs.getName() &&
        lhs.getX() == rhs.getX() &&
        lhs.getY() == rhs.getY();
}



TreasureChest::TreasureChest(int posX, int posY, int gold)
    : NeutralObject(posX, posY, std::make_unique<ResourceCollectStrategy>(gold)), collected(false) {
}

std::string TreasureChest::getName() const {
    return "TreasureChest";
}

void TreasureChest::interact(Unit& unit) {
    if (collected) {
        std::cout << "  [TreasureChest] Chest at (" << x << ", " << y << ") is already empty!\n";
        return;
    }
    NeutralObject::interact(unit);
    collected = true;
}

bool TreasureChest::isCollected() const {
    return collected;
}

Trap::Trap(int posX, int posY, int damage)
    : NeutralObject(posX, posY, std::make_unique<TrapDamageStrategy>(damage)) {
}

std::string Trap::getName() const {
    return "Trap";
}

Altar::Altar(int posX, int posY)
    : NeutralObject(posX, posY, std::make_unique<InfantryBuffStrategy>()) {
}

std::string Altar::getName() const {
    return "Altar";
}

void Altar::interact(Unit& unit) {
    if (unit.getCategory() == "Infantry") {
        setStrategy(std::make_unique<InfantryBuffStrategy>());
    }
    else if (unit.getCategory() == "Archer") {
        setStrategy(std::make_unique<ArcherBuffStrategy>());
    }
    else if (unit.getCategory() == "Cavalry") {
        setStrategy(std::make_unique<CavalryBuffStrategy>());
    }
    NeutralObject::interact(unit);
}

EnergySource::EnergySource(int posX, int posY, int healAmount)
    : NeutralObject(posX, posY, std::make_unique<HealStrategy>(healAmount)) {
}

std::string EnergySource::getName() const {
    return "EnergySource";
}



std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << obj.getName() << " at (" << obj.getX() << "," << obj.getY() << ")";
    return os;
}