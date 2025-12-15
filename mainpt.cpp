#include <iostream>
#include <string>
#include <vector>

using std::cout;
using std::string;

class ParkedCar {
private:
    string make_;
    string model_;
    string color_;
    string license_;
    int minutesParked_;

public:
    ParkedCar(string make, string model, string color, string license, int minutesParked)
        : make_(std::move(make)),
          model_(std::move(model)),
          color_(std::move(color)),
          license_(std::move(license)),
          minutesParked_(minutesParked) {}

    const string& getMake() const { return make_; }
    const string& getModel() const { return model_; }
    const string& getColor() const { return color_; }
    const string& getLicense() const { return license_; }
    int getMinutesParked() const { return minutesParked_; }

    void setMinutesParked(int minutes) { minutesParked_ = minutes; }
};

class ParkingMeter {
private:
    int minutesPurchased_;

public:
    explicit ParkingMeter(int minutesPurchased)
        : minutesPurchased_(minutesPurchased) {}

    int getMinutesPurchased() const { return minutesPurchased_; }
};

class ParkingTicket {
private:
    // Snapshot of car + officer info at the moment ticket is issued
    string officerName_;
    string officerBadge_;

    string make_;
    string model_;
    string color_;
    string license_;

    int meterMinutes_;
    int parkedMinutes_;
    int minutesInViolation_;
    int fineDollars_;

    static int computeFine(int minutesInViolation) {
        if (minutesInViolation <= 0) return 0;

        // hours (or part of an hour): ceil(minutes / 60) using integer math
        int hours = (minutesInViolation + 59) / 60;

        // $25 for first hour (or part), + $10 for each additional hour (or part)
        int fine = 25;
        if (hours > 1) fine += (hours - 1) * 10;
        return fine;
    }

public:
    ParkingTicket(const string& officerName,
                  const string& officerBadge,
                  const ParkedCar& car,
                  const ParkingMeter& meter)
        : officerName_(officerName),
          officerBadge_(officerBadge),
          make_(car.getMake()),
          model_(car.getModel()),
          color_(car.getColor()),
          license_(car.getLicense()),
          meterMinutes_(meter.getMinutesPurchased()),
          parkedMinutes_(car.getMinutesParked()),
          minutesInViolation_(car.getMinutesParked() - meter.getMinutesPurchased()),
          fineDollars_(computeFine(minutesInViolation_)) {}

    int getMinutesInViolation() const { return minutesInViolation_; }
    int getFineDollars() const { return fineDollars_; }

    void print() const {
        cout << "\n*** Parking Ticket ***\n\n";
        cout << "Officer " << officerName_ << " Badge Number " << officerBadge_ << "\n\n";

        cout << "Vehicle License Number: " << license_ << "\n";
        cout << "Make: " << make_ << " Model: " << model_ << " Color: " << color_ << "\n\n";

        cout << "Meter Minutes: " << meterMinutes_
             << " Minutes Parked: " << parkedMinutes_ << "\n";

        cout << "Minutes in Violation: " << (minutesInViolation_ > 0 ? minutesInViolation_ : 0) << "\n";
        cout << "Parking Fee: $" << fineDollars_ << "\n";
    }
};

class PoliceOfficer {
private:
    string name_;
    string badge_;

public:
    PoliceOfficer(string name, string badge)
        : name_(std::move(name)), badge_(std::move(badge)) {}

    // Returns a heap-allocated ticket if violation; otherwise nullptr.
    // Caller is responsible for delete (matches “created then discarded” idea). :contentReference[oaicite:3]{index=3}
    ParkingTicket* issueTicketIfNeeded(const ParkedCar& car, const ParkingMeter& meter) const {
        if (car.getMinutesParked() <= meter.getMinutesPurchased()) {
            return nullptr; // no violation => no ticket object :contentReference[oaicite:4]{index=4}
        }
        return new ParkingTicket(name_, badge_, car, meter);
    }
};

static void runScenario(const string& title,
                        const PoliceOfficer& officer,
                        const ParkedCar& car,
                        const ParkingMeter& meter) {
    cout << "\n==============================\n";
    cout << title << "\n";
    cout << "==============================\n";

    ParkingTicket* ticket = officer.issueTicketIfNeeded(car, meter);

    if (!ticket) {
        cout << "Result: Car is legally parked. No ticket issued.\n";
        return;
    }

    ticket->print();
    delete ticket; // discard after displaying :contentReference[oaicite:5]{index=5}
}

int main() {
    // Scenario 1: Legal (30 <= 40) :contentReference[oaicite:6]{index=6}
    {
        ParkedCar car("Toyota", "Camry", "Red", "XYZ123", 30);
        ParkingMeter meter(40);
        PoliceOfficer officer("John Doe", "5678");
        runScenario("Scenario 1: A Car Is Parked Legally", officer, car, meter);
    }

    // Scenario 2: Illegal (< 1 hour over): 70 - 60 = 10 minutes => $25 :contentReference[oaicite:7]{index=7}
    {
        ParkedCar car("Honda", "Accord", "Blue", "ABC987", 70);
        ParkingMeter meter(60);
        PoliceOfficer officer("Jane Smith", "1234");
        runScenario("Scenario 2: Illegal (Less Than an Hour Over Time)", officer, car, meter);
    }

    // Scenario 3: Illegal (multiple hours): 190 - 60 = 130 => ceil(130/60)=3 => $25 + $10 + $10 = $45 :contentReference[oaicite:8]{index=8}
    {
        ParkedCar car("Ford", "Mustang", "Black", "LMN456", 190);
        ParkingMeter meter(60);
        PoliceOfficer officer("James Brown", "4321");
        runScenario("Scenario 3: Illegal (Multiple Hours Over Time)", officer, car, meter);
    }

    // Scenario 4: Multiple cars in a lot (mix of legal + illegal) :contentReference[oaicite:9]{index=9}
    {
        cout << "\n==============================\n";
        cout << "Scenario 4: Multiple Cars in a Parking Lot\n";
        cout << "==============================\n";

        PoliceOfficer officer("Alex Rivera", "9001");

        struct Case { ParkedCar car; ParkingMeter meter; };
        std::vector<Case> lot = {
            { ParkedCar("Hyundai", "Sonata", "Silver", "A12345", 120), ParkingMeter(60) },
            { ParkedCar("Nissan", "Altima", "White",  "B22222", 35),  ParkingMeter(45) },
            { ParkedCar("Tesla",  "Model 3","Black",  "EV7777", 61),  ParkingMeter(60) }
        };

        for (size_t i = 0; i < lot.size(); ++i) {
            cout << "\n--- Car #" << (i + 1) << " ---\n";
            ParkingTicket* ticket = officer.issueTicketIfNeeded(lot[i].car, lot[i].meter);
            if (!ticket) {
                cout << "Result: Legal. No ticket.\n";
            } else {
                ticket->print();
                delete ticket;
            }
        }
    }

    cout << "\nDone.\n";
    return 0;
}
