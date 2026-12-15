#pragma once 

#include <vector>
#include <algorithm>
#include <string>

enum class UnitEventType {
    Created,
    Damaged,
    Destroyed
};

struct UnitEvent {
    UnitEventType type;
    int unitID;
    int damage = 0;
    std::string timestamp = "tick_0";
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onUnitEvent(const UnitEvent& event) = 0;
};

class IObservable {
private:
    std::vector<IObserver*> observers;

protected:
    IObservable() = default;
    IObservable(const IObservable&) : observers() {}
    IObservable& operator=(const IObservable& other) {
        if (this != &other) {
            observers.clear();
        }
        return *this;
    }

public:
    virtual ~IObservable() = default;

    void subscribe(IObserver* observer) {
        if (observer == nullptr) {
            return;
        }
        if (std::find(observers.begin(), observers.end(), observer) == observers.end()) {
            observers.push_back(observer);
        }
    }

    void unsubscribe(IObserver* observer) {
        observers.erase(
            std::remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
    }

    void notify(const UnitEvent& event) {
        auto observersCopy = observers;
        for (IObserver* observer : observersCopy) {
            if (observer != nullptr) {
                observer->onUnitEvent(event);
            }
        }
    }
};