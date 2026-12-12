#pragma once 

class Health {
private:
	int current;
	int maxHealth;

public:
	Health(int macHp);

	int getCurrent() const;
	int getMax() const;
	bool isZero() const;

	void decrease(int amount);
	void increase(int amount);
};

class Armor {
private:
	int value;

public:
	Armor(int val);

	int getValue() const;
	int reduceDamage(int damage) const;
};

class Attack {
private:
	int value;

public:
	Attack(int val);

	int getValue() const;
	int calculateDamage() const;
};