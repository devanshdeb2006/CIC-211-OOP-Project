#include <iostream>
#include <vector>
#include <memory>

using namespace std;

class BatterySubsystem {
    double capacity;
public:
    BatterySubsystem(double c) : capacity(c) {}
    void showBattery() const {
        cout << "Battery Capacity: " << capacity << " kWh\n";
    }
};

class TransitAgent {
protected:
    int telemetryID;
    double x, y, payload;
    BatterySubsystem battery;
public:
    TransitAgent(int id, double a, double b, double p, double capacity)
        : telemetryID(id), x(a), y(b), payload(p), battery(capacity) {}

    virtual double calculateRouteCost() const = 0;
    virtual void dispatchMission() const = 0;
    virtual ~TransitAgent() = default;

    void showDetails() const {
        cout << "\nTelemetry ID: " << telemetryID
             << "\nCoordinates: (" << x << ", " << y << ")\n"
             << "Maximum Payload: " << payload << " kg\n";
        battery.showBattery();
    }
};

class TerrestrialRover : public TransitAgent {
    double friction;
public:
    TerrestrialRover(int id, double x, double y, double p, double b, double f)
        : TransitAgent(id, x, y, p, b), friction(f) {}

    double calculateRouteCost() const override {
        return 100 + friction * 20;
    }

    void dispatchMission() const override {
        cout << "Rover navigating road terrain.\n";
    }
};

class AerialDrone : public TransitAgent {
    double altitude;
public:
    AerialDrone(int id, double x, double y, double p, double b, double h)
        : TransitAgent(id, x, y, p, b), altitude(h) {}

    double calculateRouteCost() const override {
        return 150 + altitude * 2;
    }

    void dispatchMission() const override {
        cout << "Drone flying at altitude " << altitude << " meters.\n";
    }
};

class HybridPod : public TransitAgent {
    bool aerialMode;
public:
    HybridPod(int id, double x, double y, double p, double b, bool mode)
        : TransitAgent(id, x, y, p, b), aerialMode(mode) {}

    double calculateRouteCost() const override {
        return aerialMode ? 200 : 120;
    }

    void dispatchMission() const override {
        cout << "Hybrid Pod using " << (aerialMode ? "Aerial" : "Ground") << " mode.\n";
    }
};

int main() {
    vector<unique_ptr<TransitAgent>> fleet;

    fleet.push_back(make_unique<TerrestrialRover>(101, 10, 20, 100, 80, 0.8));
    fleet.push_back(make_unique<AerialDrone>(102, 15, 25, 20, 50, 100));
    fleet.push_back(make_unique<HybridPod>(103, 30, 40, 150, 100, true));

    cout << "AUTONOMOUS DELIVERY FLEET\n";
    for (const auto& agent : fleet) {
        agent->showDetails();
        cout << "Route Cost: " << agent->calculateRouteCost() << endl;
        agent->dispatchMission();
    }

    return 0;
}
