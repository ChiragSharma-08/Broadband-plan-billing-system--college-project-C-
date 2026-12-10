# RTU OOPs Mini-Project: Broadband Plan Billing with Fair-Usage Limits

## Student & Project Details
- **Subject:** Object Oriented Programming (C++)
- **Project ID:** P198
- **Project Title:** Broadband Plan Billing with Fair-Usage Limits
- **Domain:** Telecom
- **Submitted By:** [Your Name] ([Your RTU Roll No.])
- **Branch / Semester:** B.Tech CSE / III Semester

---

## 1. Problem Statement
Develop a console-based C++ application to bill broadband subscribers. A base `Plan` class defines a virtual `bill()` function, while derived classes `BasicPlan`, `StandardPlan`, and `UnlimitedPlan` override it with their respective monthly rent, Fair-Usage Policy (FUP) data caps, and post-cap charges. The GST rate (18%) is stored as a constant member. Overloaded `printInvoice()` functions generate either a short summary or a detailed tax invoice.

## 2. Objectives
- Implement hierarchical inheritance with a base `Plan` class and three derived plan classes.
- Achieve runtime polymorphism using virtual functions and base-class pointers (`Plan*`).
- Enforce immutability of tax rates using a `const` data member (`gstRate`).
- Demonstrate compile-time polymorphism using overloaded `printInvoice()` functions.

## 3. OOP Concepts Used

| OOP Concept | Implementation in Project |
| :--- | :--- |
| **Inheritance** | `BasicPlan`, `StandardPlan`, and `UnlimitedPlan` inherit publicly from `Plan`. |
| **Virtual Functions** | `virtual double bill(double dataUsedGB) const = 0;` in `Plan`. |
| **Function Overriding** | Each derived plan overrides `bill()` to compute its specific charges. |
| **Constant Members** | `const double gstRate` initialized via the constructor initializer list. |
| **Constructors** | Used in `Plan`, derived plans, and `Subscriber` to initialize objects. |
| **Function Overloading** | `printInvoice()` (short row) and `printInvoice(string billingMonth)` (detailed bill). |
| **Polymorphism** | `Subscriber` array stores `Plan*` pointers and invokes `plan->bill()` dynamically. |

## 4. Plan Tariff Table

| Plan Name | Monthly Rent | FUP Limit | Post-Cap Charge | GST Rate |
| :--- | :--- | :--- | :--- | :--- |
| **Basic Plan** | Rs. 499 | 100 GB | Rs. 10 / GB | 18% |
| **Standard Plan** | Rs. 799 | 300 GB | Rs. 6 / GB | 18% |
| **Unlimited Plan** | Rs. 1299 | 1000 GB | Rs. 0 / GB (Speed throttled) | 18% |

## 5. How to Compile & Run

### Dev-C++ / Code::Blocks
1. Open `P198_Broadband_Billing.cpp`.
2. Press **F11** (Dev-C++) or **F9** (Code::Blocks) to compile and run.

### Command Line (`g++`)
```bash
g++ P198_Broadband_Billing.cpp -o broadband_billing
./broadband_billing
