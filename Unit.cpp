#include "Unit.hpp"
#include <stdexcept>

Unit::Unit(int maxHp, int armVal, int atkVal, int startX, int startY)
    : id(nextID++), x(startX), y(startY), health(maxHp), armor(armVal), attack(atkVal) {}

int Unit::getId() const {
    return id;
}

int Unit::getX() const {
    return x;
}

int Unit::getY() const {
    return y;
}

const Health& Unit::getHealth() const {
    return health;
}

const Armor& Unit::getArmor() const {
    return armor;
}

const Attack& Unit::getAttack() const {
    return attack;
}

void Unit::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

void Unit::takeDamage(int rawDamage) {
    bool wasAlive = !health.isZero();
    int finalDamage = armor.reduceDamage(rawDamage);
    health.decrease(finalDamage);

    if (finalDamage > 0) {
        notify({ UnitEventType::Damaged, id, finalDamage, "combat_tick" });
    }
    if (wasAlive && health.isZero()) {
        notify({ UnitEventType::Destroyed, id, finalDamage, "combat_tick" });
    }
}

void Unit::heal(int amount) {
    health.increase(amount);
}

void Unit::attackTarget(Unit& target) {
    if (this == &target) {
        throw std::invalid_argument("Error: unit cannot attack itself");
    }
    if (health.isZero()) {
        throw std::runtime_error("Error: dead unit cannot attack");
    }
    int dmg = attack.calculateDamage();
    target.takeDamage(dmg);
}



void Unit::restoreState(int savedID, int currentHp, int xPos, int yPos) {
    id = savedID;
    if (savedID >= nextID) {
        nextID = savedID + 1;
    }
    x = xPos;
    y = yPos;
    health.decrease(health.getMax()); // Сбрасываем в 0
    health.increase(currentHp);       // Восстанавливаем точное значение HP
}



std::string Infantry::getCategory() const {
    return "Infantry";
}

std::string Archer::getCategory() const {
    return "Archer";
}

std::string Cavalry::getCategory() const {
    return "Cavalry";
}



Swordsman::Swordsman(int startX, int startY)
    : Infantry(120, 15, 25, startX, startY) {
}

std::unique_ptr<Unit> Swordsman::clone() const {
    return std::make_unique<Swordsman>(*this);
}

std::string Swordsman::getType() const {
    return "Swordsman";
}

Spearman::Spearman(int startX, int startY)
    : Infantry(110, 20, 22, startX, startY) {
}

std::unique_ptr<Unit> Spearman::clone() const {
    return std::make_unique<Spearman>(*this);
}

std::string Spearman::getType() const {
    return "Spearman";
}



LightArcher::LightArcher(int startX, int startY)
    : Archer(80, 5, 35, startX, startY) {
}

std::unique_ptr<Unit> LightArcher::clone() const {
    return std::make_unique<LightArcher>(*this);
}

std::string LightArcher::getType() const {
    return "LightArcher";
}

HeavyArcher::HeavyArcher(int startX, int startY)
    : Archer(100, 12, 30, startX, startY) {
}

std::unique_ptr<Unit> HeavyArcher::clone() const {
    return std::make_unique<HeavyArcher>(*this);
}

std::string HeavyArcher::getType() const {
    return "HeavyArcher";
}



Cataphract::Cataphract(int startX, int startY)
    : Cavalry(160, 25, 30, startX, startY) {
}

std::unique_ptr<Unit> Cataphract::clone() const {
    return std::make_unique<Cataphract>(*this);
}

std::string Cataphract::getType() const {
    return "Cataphract";
}

HorseArcher::HorseArcher(int startX, int startY)
    : Cavalry(110, 10, 32, startX, startY) {
}

std::unique_ptr<Unit> HorseArcher::clone() const {
    return std::make_unique<HorseArcher>(*this);
}

std::string HorseArcher::getType() const {
    return "HorseArcher";
}



std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << unit.getType() << " (ID=" << unit.getId() << ", Cat=" << unit.getCategory()
        << ", Pos=(" << unit.getX() << "," << unit.getY() << ")"
        << ", HP=" << unit.getHealth().getCurrent() << "/" << unit.getHealth().getMax() << ")";
    return os;
}