#pragma once 

#include <string>

class Building {
private:
    static inline int nextId = 1;
    int id;
    std::string type;
    int x;
    int y;
    int level;

public:
    Building(const std::string& buildingType, int posX, int posY);

    int getID() const;
    const std::string& getType() const;
    int getX() const;
    int getY() const;
    int getLevel() const;

    void upgrade();
};