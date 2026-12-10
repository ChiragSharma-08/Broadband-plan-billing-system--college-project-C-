#include <iostream>
#include <string>

using namespace std;

// Helper function to pad strings for column alignment (replaces setw)
string padRight(const string& text, size_t width) {
    if (text.length() >= width) {
        return text + " ";
    }
    return text + string(width - text.length(), ' ');
}

// ============================================================
// Base Class: Plan
// ============================================================
class Plan {
protected:
    string planName;
    double baseRental;
    double dataCapGB;
    double postCapRatePerGB;
    const double gstRate; // Constant member (18% GST)

public:
    Plan(const string& name, double rental, double cap, double postCapRate, double gst = 0.18)
        : planName(name),
          baseRental(rental),
          dataCapGB(cap),
          postCapRatePerGB(postCapRate),
          gstRate(gst) {}

    virtual ~Plan() = default;

    // Pure virtual functions for polymorphic billing
    virtual double calculateOverage(double usedGB) const = 0;
    virtual double bill(double usedGB) const = 0;
    virtual string getFupNote(double usedGB) const = 0;

    // Getters
    string getPlanName() const { return planName; }
    double getBaseRental() const { return baseRental; }
    double getDataCap() const { return dataCapGB; }
    double getPostCapRate() const { return postCapRatePerGB; }
    double getGstRate() const { return gstRate; }

    double getExcessData(double usedGB) const {
        return (usedGB > dataCapGB) ? (usedGB - dataCapGB) : 0.0;
    }

    double calculateGst(double subtotal) const {
        return subtotal * gstRate;
    }
};

// ============================================================
// Derived Class 1: BasicPlan
// Cap: 100 GB | Base: Rs. 499 | Post-Cap: Rs. 10/GB
// ============================================================
class BasicPlan : public Plan {
public:
    BasicPlan()
        : Plan("Basic Plan", 499.00, 100.0, 10.00) {}

    double calculateOverage(double usedGB) const override {
        return getExcessData(usedGB) * postCapRatePerGB;
    }

    double bill(double usedGB) const override {
        double subtotal = baseRental + calculateOverage(usedGB);
        return subtotal + calculateGst(subtotal);
    }

    string getFupNote(double usedGB) const override {
        if (usedGB > dataCapGB) {
            return "Exceeded 100 GB cap; billed at Rs. 10.00/GB post-cap.";
        }
        return "Within 100 GB fair-usage limit.";
    }
};

// ============================================================
// Derived Class 2: StandardPlan
// Cap: 300 GB | Base: Rs. 799 | Post-Cap: Rs. 5/GB
// ============================================================
class StandardPlan : public Plan {
public:
    StandardPlan()
        : Plan("Standard Plan", 799.00, 300.0, 5.00) {}

    double calculateOverage(double usedGB) const override {
        return getExcessData(usedGB) * postCapRatePerGB;
    }

    double bill(double usedGB) const override {
        double subtotal = baseRental + calculateOverage(usedGB);
        return subtotal + calculateGst(subtotal);
    }

    string getFupNote(double usedGB) const override {
        if (usedGB > dataCapGB) {
            return "Exceeded 300 GB cap; billed at Rs. 5.00/GB post-cap.";
        }
        return "Within 300 GB fair-usage limit.";
    }
};

// ============================================================
// Derived Class 3: UnlimitedPlan
// FUP Cap: 1000 GB | Base: Rs. 1199 | Post-Cap: Rs. 0/GB (Throttled)
// ============================================================
class UnlimitedPlan : public Plan {
public:
    UnlimitedPlan()
        : Plan("Unlimited Plan", 1199.00, 1000.0, 0.00) {}

    double calculateOverage(double usedGB) const override {
        (void)usedGB; // No extra monetary charge post-FUP
        return 0.0;
    }

    double bill(double usedGB) const override {
        double subtotal = baseRental + calculateOverage(usedGB);
        return subtotal + calculateGst(subtotal);
    }

    string getFupNote(double usedGB) const override {
        if (usedGB > dataCapGB) {
            return "Exceeded 1000 GB FUP; speed throttled to 10 Mbps (Rs. 0 extra).";
        }
        return "Within 1000 GB high-speed FUP limit.";
    }
};

// ============================================================
// Class: Subscriber
// Uses base-class pointer (Plan*) and overloaded printInvoice()
// ============================================================
class Subscriber {
private:
    string subscriberId;
    string name;
    double dataUsedGB;
    Plan* plan; // Base-class pointer for runtime polymorphism

public:
    Subscriber(const string& id, const string& subName, double usedGB, Plan* assignedPlan)
        : subscriberId(id), name(subName), dataUsedGB(usedGB), plan(assignedPlan) {}

    double getTotalBill() const {
        return plan->bill(dataUsedGB);
    }

    // Overloaded Method 1: Short Invoice (Compact 1-line summary)
    void printInvoice() const {
        cout << padRight(subscriberId, 10)
             << padRight(name, 18)
             << padRight(plan->getPlanName(), 18);

        cout << fixed;
        cout.precision(1);
        cout << dataUsedGB << " GB\t\t";

        cout.precision(2);
        cout << "Rs. " << plan->bill(dataUsedGB) << "\n";
    }

    // Overloaded Method 2: Detailed Invoice (Itemized breakdown)
    void printInvoice(const string& billingCycle, bool showFupDetails) const {
        double base = plan->getBaseRental();
        double excessGB = plan->getExcessData(dataUsedGB);
        double overage = plan->calculateOverage(dataUsedGB);
        double subtotal = base + overage;
        double gstAmount = plan->calculateGst(subtotal);
        double total = plan->bill(dataUsedGB);

        cout << "============================================================\n";
        cout << "                TELECOM BROADBAND INVOICE                   \n";
        cout << "============================================================\n";
        cout << padRight("Billing Cycle:", 28) << billingCycle << "\n";
        cout << padRight("Subscriber ID:", 28) << subscriberId << "\n";
        cout << padRight("Subscriber Name:", 28) << name << "\n";
        cout << padRight("Active Plan:", 28) << plan->getPlanName() << "\n";
        cout << "------------------------------------------------------------\n";

        cout << fixed;
        cout.precision(1);
        cout << padRight("Plan Data Cap (FUP):", 28) << plan->getDataCap() << " GB\n";
        cout << padRight("Total Data Used:", 28) << dataUsedGB << " GB\n";
        cout << padRight("Excess Data Used:", 28) << excessGB << " GB\n";
        cout << "------------------------------------------------------------\n";

        cout.precision(2);
        cout << padRight("Base Monthly Rental:", 28) << "Rs. " << base << "\n";
        cout << padRight("Post-Cap Overage Charges:", 28) << "Rs. " << overage << "\n";
        cout << padRight("Subtotal:", 28) << "Rs. " << subtotal << "\n";
        cout << padRight("GST (" + to_string(static_cast<int>(plan->getGstRate() * 100)) + "%):", 28)
             << "Rs. " << gstAmount << "\n";
        cout << "------------------------------------------------------------\n";
        cout << padRight("TOTAL PAYABLE:", 28) << "Rs. " << total << "\n";

        if (showFupDetails) {
            cout << "------------------------------------------------------------\n";
            cout << "FUP Status: " << plan->getFupNote(dataUsedGB) << "\n";
        }
        cout << "============================================================\n\n";
    }
};

// ============================================================
// Main Driver
// ============================================================
int main() {
    const int NUM_SUBSCRIBERS = 4;
    const string billingCycle = "December 2026";

    // Array of base-class pointers demonstrating runtime polymorphism
    Plan* plans[NUM_SUBSCRIBERS] = {
        new BasicPlan(),
        new BasicPlan(),
        new StandardPlan(),
        new UnlimitedPlan()
    };

    // Array of 4 subscribers linked to plans via base-class pointers
    Subscriber subscribers[NUM_SUBSCRIBERS] = {
        Subscriber("SUB101", "Aarav Sharma", 85.0, plans[0]),
        Subscriber("SUB102", "Priya Nair", 125.5, plans[1]),
        Subscriber("SUB103", "Rohan Verma", 360.0, plans[2]),
        Subscriber("SUB104", "Meera Iyer", 1150.0, plans[3])
    };

    // 1. Print Short Invoices (Overload 1)
    cout << "======================================================================\n";
    cout << "               SHORT BILLING SUMMARY (" << billingCycle << ")                \n";
    cout << "======================================================================\n";
    cout << padRight("ID", 10)
         << padRight("Subscriber", 18)
         << padRight("Plan", 18)
         << padRight("Data Used", 15)
         << "Total Bill\n";
    cout << "----------------------------------------------------------------------\n";

    double totalRevenue = 0.0;
    for (int i = 0; i < NUM_SUBSCRIBERS; ++i) {
        subscribers[i].printInvoice(); // Calls short invoice overload
        totalRevenue += subscribers[i].getTotalBill();
    }

    cout << "----------------------------------------------------------------------\n";
    cout << fixed;
    cout.precision(2);
    cout << "Total Revenue: Rs. " << totalRevenue << "\n";
    cout << "======================================================================\n\n";

    // 2. Print Detailed Invoices (Overload 2)
    cout << ">>> GENERATING DETAILED INVOICES...\n\n";
    for (int i = 0; i < NUM_SUBSCRIBERS; ++i) {
        subscribers[i].printInvoice(billingCycle, true); // Calls detailed invoice overload
    }

    // Free dynamically allocated Plan objects
    for (int i = 0; i < NUM_SUBSCRIBERS; ++i) {
        delete plans[i];
    }

    return 0;
}