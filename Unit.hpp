#pragma once 

#include "Attributes.hpp"
#include "Observer.hpp"
#include <string>
#include <memory>
#include <ostream>

class Unit : public IObservable {
private:
	static inline int nextID = 1;

protected:
	int id;
	int x;
	int y;
	Health health;
	Armor armor;
	Attack attack;

public:
	Unit(int maxHp, int armVal, int atkVal, int startX = 0, int startY = 0);
	virtual ~Unit() = default;

	virtual std::unique_ptr<Unit> clone() const = 0;
	virtual std::string getType() const = 0;
	virtual std::string getCategory() const = 0;

	int getId() const;
	int getX() const;
	int getY() const;
	const Health& getHealth() const;
	const Armor& getArmor() const;
	const Attack& getAttack() const;

	void setPosition(int newX, int newY);
	void takeDamage(int rawDamage);
	void heal(int amount);
	void attackTarget(Unit& target);

	void restoreState(int savedID, int currentHp, int xPos, int yPos);
};



class Infantry : public Unit {
public:
	using Unit::Unit;
	std::string getCategory() const override;
};

class Archer : public Unit {
public:
	using Unit::Unit;
	std::string getCategory() const override;
};

class Cavalry : public Unit {
public:
	using Unit::Unit;
	std::string getCategory() const override;
};



class Swordsman : public Infantry {
public:
	Swordsman(int startX = 0, int startY = 0);
	std::unique_ptr<Unit> clone() const override;
	std::string getType() const override;
};

class Spearman : public Infantry {
public:
	Spearman(int startX = 0, int startY = 0);
	std::unique_ptr<Unit> clone() const override;
	std::string getType() const override;
};



class LightArcher : public Archer {
public:
	LightArcher(int startX = 0, int startY = 0);
	std::unique_ptr<Unit> clone() const override;
	std::string getType() const override;
};

class HeavyArcher : public Archer {
public:
	HeavyArcher(int startX = 0, int startY = 0);
	std::unique_ptr<Unit> clone() const override;
	std::string getType() const override;
};



class Cataphract : public Cavalry {
public:
	Cataphract(int startX = 0, int startY = 0);
	std::unique_ptr<Unit> clone() const override;
	std::string getType() const override;
};

class HorseArcher : public Cavalry {
public:
	HorseArcher(int startX = 0, int startY = 0);
	std::unique_ptr<Unit> clone() const override;
	std::string getType() const override;
};



std::ostream& operator<<(std::ostream& os, const Unit& unit);