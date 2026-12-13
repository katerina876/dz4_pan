#include <iostream>
#include <iomanip>

class Engine {
private:
    double thrust;
    double fuelFlow;
    double fuel;

public:
    Engine(double thrust, double fuelFlow, double fuel)
        : thrust(thrust), fuelFlow(fuelFlow), fuel(fuel) {}

    double getThrust() const {
        return fuel > 0.0 ? thrust : 0.0;
    }

    bool hasFuel() const {
        return fuel > 0.0;
    }

    void burn(double dt) {
        fuel -= fuelFlow * dt;
        if (fuel < 0.0) {
            fuel = 0.0;
        }
    }

    double getFuel() const {
        return fuel;
    }
};

class Aerodynamics {
private:
    double dragCoefficient;
    double airDensity;
    double wingArea;

public:
    Aerodynamics(double cd, double rho, double s)
        : dragCoefficient(cd), airDensity(rho), wingArea(s) {}

    double computeDrag(double velocity) const {
        return 0.5 * airDensity * velocity * velocity * dragCoefficient * wingArea;
    }
};

class FlightSystem {
private:
    Engine engine;
    Aerodynamics aero;
    double altitude;
    double velocity;
    double mass;
    double time;

public:
    FlightSystem(Engine engine, Aerodynamics aero, double mass)
        : engine(engine), aero(aero), altitude(0.0), velocity(0.0), mass(mass), time(0.0) {}

    void simulate(double dt, double totalTime) {
        const double g = 9.81;
        while (time < totalTime) {
            double T = 0.0;
            if (engine.hasFuel()) {
                T = engine.getThrust();
                engine.burn(dt);
            }
            double D = aero.computeDrag(velocity);
            double a = (T - D) / mass - g;
            velocity += a * dt;
            if (velocity < 0.0 && altitude <= 0.0) {
                velocity = 0.0;
            }
            altitude += velocity * dt;
            if (altitude < 0.0) {
                altitude = 0.0;
                velocity = 0.0;
            }
            time += dt;
            std::cout << std::fixed << std::setprecision(2)
                      << "Time: " << time << " s | Altitude: " << altitude
                      << " m | Velocity: " << velocity << " m/s | Fuel: "
                      << engine.getFuel() << " kg" << std::endl;
        }
    }

    void printSummary() const {
        std::cout << std::fixed << std::setprecision(2)
                  << "Final Time: " << time << " s\n"
                  << "Final Altitude: " << altitude << " m\n"
                  << "Final Velocity: " << velocity << " m/s\n"
                  << "Remaining Fuel: " << engine.getFuel() << " kg" << std::endl;
    }
};

int main() {
    Engine engine(25000.0, 2.5, 100.0);
    Aerodynamics aero(0.03, 1.225, 15.0);
    FlightSystem flight(engine, aero, 1500.0);

    flight.simulate(1.0, 50.0);
    flight.printSummary();

    return 0;
}
