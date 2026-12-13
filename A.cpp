#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class FlameoutSurgeException : public exception {
private:
    string faultAlert;

public:
    FlameoutSurgeException(string alert) : faultAlert(alert) {}

    const char* what() const noexcept override {
        return faultAlert.c_str();
    }
};

template <typename T>
class CombustionPulseLog {
private:
    T pressures[3];
    int count;

public:
    CombustionPulseLog() : count(0) {}

    void logReading(T val) {
        if (count < 3) {
            pressures[count++] = val;
        }
    }

    T getRange() const {
        if (count < 2) {
            return 0;
        }
        T minVal = pressures[0];
        T maxVal = pressures[0];
        for (int i = 1; i < count; i++) {
            if (pressures[i] < minVal) {
                minVal = pressures[i];
            }
            if (pressures[i] > maxVal) {
                maxVal = pressures[i];
            }
        }
        return maxVal - minVal;
    }
};

class TelemetryBunker {
private:
    string cellID;
    double ambientNoiseDb;

public:
    TelemetryBunker(string id, double noise) : cellID(id), ambientNoiseDb(noise) {}

    void reportBunkerLink() const {
        cout << "Monitored from Acoustic Bunker [" << cellID << "] (External Noise: "
             << fixed << setprecision(1) << ambientNoiseDb << " dB)." << endl;
    }
};

class FuelInjectorManifold {
private:
    double hydrogenFlowKgSec;

public:
    FuelInjectorManifold(double flow) : hydrogenFlowKgSec(flow) {}

    void verifyCryoFuelFeed() const {
        if (hydrogenFlowKgSec < 1.8) {
            throw FlameoutSurgeException("LEAN FLAMEOUT FAULT: Liquid hydrogen flow dropped below 1.8 kg/s.");
        }
        cout << "Cryogenic LH2 injector manifold feeding at " << fixed << setprecision(2)
             << hydrogenFlowKgSec << " kg/s." << endl;
    }
};

class ScramjetEngineUnit {
protected:
    string engineID;
    bool igniterArmed;

public:
    static int activeEngines;

    ScramjetEngineUnit(string id) : engineID(id), igniterArmed(true) {
        activeEngines++;
    }

    virtual ~ScramjetEngineUnit() {
        activeEngines--;
    }

    virtual void executeHotFireTest() = 0;

    friend class PropulsionTestDirector;

    friend ostream& operator<<(ostream& out, const ScramjetEngineUnit& engine) {
        out << "[Scramjet: " << engine.engineID << " | Combustor: " << (engine.igniterArmed ? "IGNITED" : "PURGED") << "]";
        return out;
    }
};

int ScramjetEngineUnit::activeEngines = 0;

class SupersonicDiffuserModule : virtual public ScramjetEngineUnit {
protected:
    double intakeMachNumber;

public:
    SupersonicDiffuserModule(string id, double mach) : ScramjetEngineUnit(id), intakeMachNumber(mach) {}

    void checkShockCompression() {
        if (intakeMachNumber < 5.0) {
            throw FlameoutSurgeException("UNSTART SURGE: Intake airflow dropped below Mach 5.0 supersonic ram threshold.");
        }
        cout << "Variable-geometry inlet [" << engineID << "] compressing flow at Mach " << intakeMachNumber << "." << endl;
    }
};

class RegenerativeCoolingModule : virtual public ScramjetEngineUnit {
protected:
    double wallTempKelvin;

public:
    RegenerativeCoolingModule(string id, double temp) : ScramjetEngineUnit(id), wallTempKelvin(temp) {}

    void monitorCombustorLiner() {
        if (wallTempKelvin > 2400.0) {
            throw FlameoutSurgeException("THERMAL MELTDOWN: Combustor liner exceeded 2400 K structural limit.");
        }
        cout << "Regenerative cooling jacket [" << engineID << "] wall temperature: " << wallTempKelvin << " K." << endl;
    }
};

class DualModeScramjetTestbed : public SupersonicDiffuserModule, public RegenerativeCoolingModule {
private:
    FuelInjectorManifold fuelSystem;
    TelemetryBunker* controlBunker;
    CombustionPulseLog<double> chamberPressureKPa;
    double netThrustKN;

public:
    DualModeScramjetTestbed(string id, double mach, double wallTemp, double fuelFlow, TelemetryBunker* bunker, double thrustKN)
        : ScramjetEngineUnit(id),
          SupersonicDiffuserModule(id, mach),
          RegenerativeCoolingModule(id, wallTemp),
          fuelSystem(fuelFlow),
          controlBunker(bunker),
          netThrustKN(thrustKN) {
        chamberPressureKPa.logReading(412.5);
        chamberPressureKPa.logReading(428.0);
        chamberPressureKPa.logReading(419.2);
    }

    ~DualModeScramjetTestbed() {
        cout << "Engine " << engineID << " hydrogen valves slammed shut and nitrogen purge completed." << endl;
    }

    double operator+(const DualModeScramjetTestbed& other) const {
        return this->netThrustKN + other.netThrustKN;
    }

    void executeHotFireTest() override {
        cout << "\n--- Hypersonic Scramjet Testbed Telemetry: " << *this << " ---" << endl;
        if (controlBunker != nullptr) {
            controlBunker->reportBunkerLink();
        }
        fuelSystem.verifyCryoFuelFeed();
        checkShockCompression();
        monitorCombustorLiner();
        cout << "Combustion Pressure Ripple: " << fixed << setprecision(1) << chamberPressureKPa.getRange() << " kPa" << endl;
        cout << "Measured Net Axial Thrust: " << setprecision(2) << netThrustKN << " kN" << endl;
    }
};

class PropulsionTestDirector {
public:
    void triggerEmergencyNitrogenPurge(ScramjetEngineUnit& engine) {
        engine.igniterArmed = false;
        cout << "Test Director Override -> Emergency nitrogen purge activated on " << engine.engineID << endl;
    }
};

int main() {
    TelemetryBunker mojaveBunker("TEST-CELL-07", 118.4);

    DualModeScramjetTestbed* scramjetAlpha = new DualModeScramjetTestbed("X51-WAVERIDER-A", 6.8, 1980.0, 2.45, &mojaveBunker, 142.60);
    DualModeScramjetTestbed* scramjetBeta = new DualModeScramjetTestbed("X51-WAVERIDER-B", 7.2, 2510.0, 2.80, &mojaveBunker, 168.40);

    ScramjetEngineUnit* testFacility[2] = { scramjetAlpha, scramjetBeta };

    for (int i = 0; i < 2; i++) {
        try {
            testFacility[i]->executeHotFireTest();
        } catch (const FlameoutSurgeException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    double totalTestbedThrust = *scramjetAlpha + *scramjetBeta;
    cout << "\nCombined Dual-Pod Hypersonic Thrust: " << fixed << setprecision(2) << totalTestbedThrust << " kN" << endl;

    PropulsionTestDirector director;
    director.triggerEmergencyNitrogenPurge(*scramjetAlpha);

    cout << "\nActive Scramjet Testbeds: " << ScramjetEngineUnit::activeEngines << endl;

    for (int i = 0; i < 2; i++) {
        delete testFacility[i];
    }

    cout << "Active Testbeds After Purge: " << ScramjetEngineUnit::activeEngines << endl;

    return 0;
}
