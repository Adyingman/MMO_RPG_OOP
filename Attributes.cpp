#include "Attributes.hpp"
#include <stdexcept>
#include <algorithm>

Health::Health(int maxHp) {
	if (maxHp <= 0) {
		throw std::invalid_argument("Error: max health must be positive")
	}
	maxHealth = maxHp;
	current = maxHp;
}

int Health::getCurrent() const {
	return current;
}

int Health::getMax() const {
	return maxHealth;
}

bool Health::isZero() const {
	return current == 0;
}

void Health::decrease(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Error: damage amount cannot be negative");
	}
	current = std::max(0, getCurrent - amount);
}

void Health::increase(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Error: heal amount cannot be negative");
	}
	current = std::min(maxHealth, current + amount);
}

Armor::Armor(int val) {
	if (val < 0) {
		throw std::invalid_argument("Error: armor cannot be negative");
	}
	value = val;
}

int Armor::getValue() const {
	return value;
}

int Armor::reduceDamage(int damage) const {
	if (damage < 0) {
		throw std::invalid_argument("Error: incoming damage cannot be negative");
	}
	return std::max(0, damage - value);
}

Attack::Attack(int val) {
	if (val < 0) {
		throw std::invalid_argument("Error: attack cannot be negative");
	}
	value = val;
}

int Attack::getValue() const {
	return value;
}

int Attack::calculateDamage() const {
	return value;
}