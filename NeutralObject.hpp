#pragma once 

#include "Unit.hpp"
#include <string>
#include <memory>
#include <ostream>

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Unit& unit) const = 0;
    virtual std::string getStrategyName() const = 0;
};



class InfantryBuffStrategy : public IInteractionStrategy {
public:
    void apply(Unit& unit) const override;
    std::string getStrategyName() const override;
};

class ArcherBuffStrategy : public IInteractionStrategy {
public:
    void apply(Unit& unit) const override;
    std::string getStrategyName() const override;
};

class CavalryBuffStrategy : public IInteractionStrategy {
public:
    void apply(Unit& unit) const override;
    std::string getStrategyName() const override;
};



class ResourceCollectStrategy : public IInteractionStrategy {
private:
    int goldAmount;
public:
    explicit ResourceCollectStrategy(int gold = 50);
    void apply(Unit& unit) const override;
    std::string getStrategyName() const override;
};

class TrapDamageStrategy : public IInteractionStrategy {
private:
    int rawDamage;
public:
    explicit TrapDamageStrategy(int damage = 35);
    void apply(Unit& unit) const override;
    std::string getStrategyName() const override;
};

class HealStrategy : public IInteractionStrategy {
private:
    int healAmount;
public:
    explicit HealStrategy(int heal = 30);
    void apply(Unit& unit) const override;
    std::string getStrategyName() const override;
};



class NeutralObject {
protected:
    int x;
    int y;
    std::unique_ptr<IInteractionStrategy> strategy;

public:
    NeutralObject(int posX, int posY, std::unique_ptr<IInteractionStrategy> initStrategy);
    virtual ~NeutralObject() = default;

    int getX() const;
    int getY() const;
    virtual std::string getName() const = 0;

    void setStrategy(std::unique_ptr<IInteractionStrategy> newStrategy);

    virtual void interact(Unit& unit);

    void collect(Unit& unit);
    void trigger(Unit& unit);
    void empower(Unit& unit);
};

Unit& operator+=(Unit& unit, NeutralObject& obj);
Unit& operator-=(Unit& unit, NeutralObject& obj);
bool operator==(const NeutralObject& lhs, const NeutralObject& rhs);




class TreasureChest : public NeutralObject {
private:
    bool collected;
public:
    TreasureChest(int posX, int posY, int gold = 100);
    std::string getName() const override;
    void interact(Unit& unit) override;
    bool isCollected() const;

    void setCollected(bool state) { collected = state; }
};

class Trap : public NeutralObject {
public:
    Trap(int posX, int posY, int damage = 35);
    std::string getName() const override;
};

class Altar : public NeutralObject {
public:
    Altar(int posX, int posY);
    std::string getName() const override;
    void interact(Unit& unit) override;
};

class EnergySource : public NeutralObject {
public:
    EnergySource(int posX, int posY, int healAmount = 30);
    std::string getName() const override;
};



std::ostream& operator<<(std::ostream& os, const NeutralObject& obj);