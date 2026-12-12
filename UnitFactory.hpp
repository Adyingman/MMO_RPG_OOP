#pragma once 

#include "Unit.hpp"
#include <memory>

enum class UnitVariant {
	First,
	Second
};

class UnitFactory {
public:
	virtual ~UnitFactory() = default;
	virtual std::unique_ptr<Unit> createUnit(UnitVariant variant, int startX = 0, int startY = 0) const = 0;
};

class InfantryFactory : public UnitFactory {
public:
	std::unique_ptr<Unit> createUnit(UnitVariant variant, int startX = 0, int startY = 0) const override;
};

class ArcherFactory : public UnitFactory {
public:
	std::unique_ptr<Unit> createUnit(UnitVariant variant, int startX = 0, int startY = 0) const override;
};

class CavalryFactory : public UnitFactory {
public:
	std::unique_ptr<Unit> createUnit(UnitVariant variant, int startX = 0, int startY = 0) const override;
};