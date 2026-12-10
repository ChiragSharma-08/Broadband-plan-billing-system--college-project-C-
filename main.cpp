/*
 * ============================================================================
 *  Subject       : Object Oriented Programming (C++)
 *  Project ID    : P198
 *  Project Title : Broadband Plan Billing with Fair-Usage Limits
 *  Domain        : Telecom
 * ============================================================================
 */

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// ============================================================================
// BASE CLASS: Plan
// ============================================================================
class Plan {
protected:
    string planName;
    double monthlyRent;
    double fupLimitGB;
    double extraChargePerGB;
    const double gstRate; // Constant member (18% GST)

public:
    // Parameterized constructor initializing const member via initializer list
    Plan(string name, double rent, double fup, double extraRate, double gst = 0.18)
        : planName(name),
          monthlyRent(rent),
          fupLimitGB(fup),
          extraChargePerGB(extraRate),
          gstRate(gst) {}

    // Virtual destructor for safe deletion via base-class pointer
    virtual ~Plan() {}

    // Pure virtual function (overridden in all derived classes)
    virtual double bill(double dataUsedGB) const = 0;

    // Virtual helper functions for invoice breakdown
    virtual double getOverage(double dataUsedGB) const {
        if (dataUsedGB > fupLimitGB) {
            return (dataUsedGB - fupLimitGB) * extraChargePerGB;
        }
        return 0.0;
    }

    virtual string getFupStatus(double dataUsedGB) const {
        if (dataUsedGB > fupLimitGB) {
            return "FUP Exceeded (Post-cap charges applied)";
        }
        return "Within FUP Limit";
    }

    double getGST(double subtotal) const {
        return subtotal * gstRate;
    }

    // Getter methods
    string getPlanName() const { return planName; }
    double getMonthlyRent() const { return monthlyRent; }
    double getFupLimitGB() const { return fupLimitGB; }
    double getExtraChargePerGB() const { return extraChargePerGB; }
    double getGstRate() const { return gstRate; }
};

// ============================================================================
// DERIVED CLASS 1: BasicPlan
// Rent: Rs. 499 | FUP: 100 GB | Post-cap: Rs. 10/GB
// ============================================================================
class BasicPlan : public Plan {
public:
    BasicPlan() : Plan("Basic Plan", 499.0, 100.0, 10.0, 0.18) {}

    double bill(double dataUsedGB) const override {
        double overage = getOverage(dataUsedGB);
        double subtotal = monthlyRent + overage;
        return subtotal + getGST(subtotal);
    }
};

// ============================================================================
// DERIVED CLASS 2: StandardPlan
// Rent: Rs. 799 | FUP: 300 GB | Post-cap: Rs. 6/GB
// ============================================================================
class StandardPlan : public Plan {
public:
    StandardPlan() : Plan("Standard Plan", 799.0, 300.0, 6.0, 0.18) {}

    double bill(double dataUsedGB) const override {
        double overage = getOverage(dataUsedGB);
        double subtotal = monthlyRent + overage;
        return subtotal + getGST(subtotal);
    }
};

// ============================================================================
// DERIVED CLASS 3: UnlimitedPlan
// Rent: Rs. 1299 | FUP: 1000 GB | Post-cap: Rs. 0/GB (Speed Throttled)
// ============================================================================
class UnlimitedPlan : public Plan {
public:
    UnlimitedPlan() : Plan("Unlimited Plan", 1299.0, 1000.0, 0.0, 0.18) {}

    double getOverage(double dataUsedGB) const override {
        (void)dataUsedGB;
        return 0.0; // No monetary charge beyond FUP
    }

    double bill(double dataUsedGB) const override {
        (void)dataUsedGB;
        double subtotal = monthlyRent;
        return subtotal + getGST(subtotal);
    }

    string getFupStatus(double dataUsedGB) const override {
        if (dataUsedGB > fupLimitGB) {
            return "FUP Exceeded (No extra fee; speed throttled to 10 Mbps)";
        }
        return "Within High-Speed FUP Limit";
    }
};

// ============================================================================
// SUBSCRIBER CLASS
// Holds a base-class pointer (Plan*) and demonstrates Function Overloading
// ============================================================================
class Subscriber {
private:
    string subscriberId;
    string name;
    double dataUsedGB;
    Plan* plan; // Base-class pointer for runtime polymorphism

public:
    Subscriber() : subscriberId(""), name(""), dataUsedGB(0.0), plan(nullptr) {}

    Subscriber(string id, string subName, double dataUsed, Plan* subscribedPlan)
        : subscriberId(id), name(subName), dataUsedGB(dataUsed), plan(subscribedPlan) {}

    double calculateTotalBill() const {
        return plan->bill(dataUsedGB); // Virtual function call
    }

    // Function Overloading 1: Short Invoice (Table Row)
    void printInvoice() const {
        cout << fixed << setprecision(2);
        cout << "| " << left << setw(8) << subscriberId
             << " | " << setw(16) << name
             << " | " << setw(14) << plan->getPlanName()
             << " | " << right << setw(8) << dataUsedGB << " GB"
             << " | Rs. " << setw(8) << calculateTotalBill() << " |" << endl;
    }

    // Function Overloading 2: Detailed Tax Invoice
    void printInvoice(string billingMonth) const {
        double rent = plan->getMonthlyRent();
        double fup = plan->getFupLimitGB();
        double extraGB = (dataUsedGB > fup) ? (dataUsedGB - fup) : 0.0;
        double overage = plan->getOverage(dataUsedGB);
        double subtotal = rent + overage;
        double gst = plan->getGST(subtotal);
        double total = calculateTotalBill();

        cout << fixed << setprecision(2);
        cout << "\n============================================================" << endl;
        cout << "                BROADBAND TAX INVOICE (DETAILED)            " << endl;
        cout << "============================================================" << endl;
        cout << "Billing Month   : " << billingMonth << endl;
        cout << "Subscriber ID   : " << subscriberId << endl;
        cout << "Subscriber Name : " << name << endl;
        cout << "Subscribed Plan : " << plan->getPlanName() << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << left << setw(35) << "Data Consumed:" << right << setw(12) << dataUsedGB << " GB" << endl;
        cout << left << setw(35) << "Fair-Usage Limit (FUP):" << right << setw(12) << fup << " GB" << endl;
        cout << left << setw(35) << "Extra Data Used:" << right << setw(12) << extraGB << " GB" << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << left << setw(35) << "Monthly Plan Rent:" << "Rs. " << right << setw(10) << rent << endl;
        cout << left << setw(35) << "Post-Cap Overage Charges:" << "Rs. " << right << setw(10) << overage << endl;
        cout << left << setw(35) << "Subtotal:" << "Rs. " << right << setw(10) << subtotal << endl;
        cout << left << setw(35) << "GST (18%):" << "Rs. " << right << setw(10) << gst << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << left << setw(35) << "TOTAL PAYABLE AMOUNT:" << "Rs. " << right << setw(10) << total << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << "FUP Status : " << plan->getFupStatus(dataUsedGB) << endl;
        cout << "============================================================" << endl;
    }

    string getId() const { return subscriberId; }
    Plan* getPlanPtr() const { return plan; }
};

// ============================================================================
// HELPER FUNCTION: Display Short Summary Table
// ============================================================================
void showShortInvoices(Subscriber subs[], int count) {
    cout << "\n==================== SHORT BILLING SUMMARY ====================" << endl;
    cout << "+----------+------------------+----------------+-------------+--------------+" << endl;
    cout << "| Sub ID   | Subscriber Name  | Plan           | Data Used   | Total Bill   |" << endl;
    cout << "+----------+------------------+----------------+-------------+--------------+" << endl;

    double totalRevenue = 0.0;
    for (int i = 0; i < count; i++) {
        subs[i].printInvoice(); // Calls short form
        totalRevenue += subs[i].calculateTotalBill();
    }

    cout << "+----------+------------------+----------------+-------------+--------------+" << endl;
    cout << fixed << setprecision(2);
    cout << "Total Revenue Collected: Rs. " << totalRevenue << endl;
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================
int main() {
    const int MAX_SUBSCRIBERS = 20;
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count = 0;

    // Pre-loading 4 default subscribers using base-class Plan* pointers
    subscribers[count++] = Subscriber("SUB101", "Aarav Sharma", 85.0, new BasicPlan());
    subscribers[count++] = Subscriber("SUB102", "Priya Nair", 135.5, new BasicPlan());
    subscribers[count++] = Subscriber("SUB103", "Rohan Verma", 350.0, new StandardPlan());
    subscribers[count++] = Subscriber("SUB104", "Meera Iyer", 1250.0, new UnlimitedPlan());

    int choice;
    string billingMonth = "December 2026";

    do {
        cout << "\n==============================================" << endl;
        cout << "   BROADBAND PLAN BILLING SYSTEM (P198)       " << endl;
        cout << "==============================================" << endl;
        cout << "1. Print Short Invoices (All Subscribers)" << endl;
        cout << "2. Print Detailed Invoices (All Subscribers)" << endl;
        cout << "3. Search & Print Detailed Invoice by ID" << endl;
        cout << "4. Add New Subscriber" << endl;
        cout << "5. Exit" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                showShortInvoices(subscribers, count);
                break;

            case 2:
                for (int i = 0; i < count; i++) {
                    subscribers[i].printInvoice(billingMonth); // Calls detailed form
                }
                break;

            case 3: {
                string searchId;
                cout << "Enter Subscriber ID (e.g., SUB101): ";
                cin >> searchId;
                bool found = false;
                for (int i = 0; i < count; i++) {
                    if (subscribers[i].getId() == searchId) {
                        subscribers[i].printInvoice(billingMonth);
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cout << "Subscriber ID '" << searchId << "' not found!" << endl;
                }
                break;
            }

            case 4: {
                if (count >= MAX_SUBSCRIBERS) {
                    cout << "Subscriber limit reached!" << endl;
                    break;
                }
                string id, name;
                double dataUsed;
                int planChoice;

                cout << "Enter Subscriber ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Subscriber Name: ";
                getline(cin, name);
                cout << "Enter Data Used (in GB): ";
                cin >> dataUsed;

                cout << "Select Plan:\n";
                cout << "  1. Basic Plan (Rs. 499, 100 GB FUP, Rs. 10/GB extra)\n";
                cout << "  2. Standard Plan (Rs. 799, 300 GB FUP, Rs. 6/GB extra)\n";
                cout << "  3. Unlimited Plan (Rs. 1299, 1000 GB FUP, No extra fee)\n";
                cout << "Enter plan choice (1-3): ";
                cin >> planChoice;

                Plan* newPlan = nullptr;
                if (planChoice == 1) newPlan = new BasicPlan();
                else if (planChoice == 2) newPlan = new StandardPlan();
                else if (planChoice == 3) newPlan = new UnlimitedPlan();
                else {
                    cout << "Invalid plan choice. Subscriber not added." << endl;
                    break;
                }

                subscribers[count++] = Subscriber(id, name, dataUsed, newPlan);
                cout << "Subscriber added successfully!" << endl;
                break;
            }

            case 5:
                cout << "Exiting Broadband Billing System. Thank you!" << endl;
                break;

            default:
                cout << "Invalid choice! Please select between 1 and 5." << endl;
        }
    } while (choice != 5);

    // Free dynamically allocated Plan objects via virtual destructor
    for (int i = 0; i < count; i++) {
        delete subscribers[i].getPlanPtr();
    }

    return 0;
}
