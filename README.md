# Project P198: Broadband Plan Billing with Fair-Usage Limits

**Domain:** Telecom  
**Language:** C++ (C++17)  
**Difficulty:** Medium  

## Overview
A C++ console application that models broadband telecom billing with Fair-Usage Policy (FUP) data limits and GST calculation. It demonstrates runtime polymorphism by billing an array of subscribers through base-class `Plan*` pointers and supports both compact and itemized invoice generation via function overloading.

## OOP Concepts Implemented

| Concept | Implementation |
| :--- | :--- |
| **Inheritance** | `BasicPlan`, `StandardPlan`, and `UnlimitedPlan` publicly inherit from the abstract base class `Plan`. |
| **Virtual Functions & Overriding** | `Plan` declares pure virtual functions `bill()`, `calculateOverage()`, and `getFupNote()`, overridden in all three derived classes using `override`. |
| **Constant Members** | `const double gstRate` (18%) is stored as a `const` member in `Plan` and initialized via the constructor initializer list. |
| **Constructors & Virtual Destructor** | Parameterized constructors initialize plan and subscriber state; `virtual ~Plan()` ensures safe polymorphic cleanup. |
| **Function Overloading** | `Subscriber::printInvoice()` is overloaded for a short summary (`printInvoice()`) and an itemized breakdown (`printInvoice(billingCycle, showFupDetails)`). |
| **Polymorphism via Base Pointers** | `Plan* plans[4]` stores derived plan instances and dispatches plan-specific `bill()` logic at runtime. |

## Broadband Plan Tariffs

| Plan | Base Rental | FUP Data Cap | Post-Cap Charge | GST |
| :--- | :---: | :---: | :---: | :---: |
| **Basic Plan** | Rs. 499.00 | 100 GB | Rs. 10.00 / GB | 18% |
| **Standard Plan** | Rs. 799.00 | 300 GB | Rs. 5.00 / GB | 18% |
| **Unlimited Plan** | Rs. 1199.00 | 1000 GB | Rs. 0.00 / GB (Throttled to 10 Mbps) | 18% |

## Class Hierarchy

```text
          Plan (Abstract Base Class)
          ├── BasicPlan
          ├── StandardPlan
          └── UnlimitedPlan

          Subscriber (has-a Plan*)