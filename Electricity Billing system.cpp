#include <iostream>
#include <string>
using namespace std;

string customerName;
int customerID;
string customerType;
int meterType;

void registerCustomer()
{
    cout << "Enter Customer Name: ";
    cin.ignore();
    getline(cin, customerName);

    cout << "Enter Customer ID: ";
    cin >> customerID;

    cout << "Enter Customer Type (1. Household  2. Commercial): ";
    int choice;
    cin >> choice;

    if (choice == 1)
        customerType = "Household";
    else
        customerType = "Commercial";

    cout << "Meter Status\n";
    cout << "1. First Meter\n";
    cout << "2. Second Meter\n";
    cin >> meterType;
}

int displayMenu()
{
    int choice;

    cout << "\n========== LESCO SYSTEM ==========\n";
    cout << "1. Calculate Monthly Electricity Bill\n";
    cout << "2. Apply for New Electricity Connection\n";
    cout << "3. View Customer Details\n";
    cout << "4. Exit Program\n";
    cout << "Enter Choice: ";
    cin >> choice;

    return choice;
}

double calculateConsumptionCharges(int units)
{
    double rates[8] = {12.21, 14.53, 31.51, 38.41,
                       41.62, 43.04, 44.18, 49.10};

    if (units <= 100)
        return units * rates[0];
    else if (units <= 200)
        return units * rates[1];
    else if (units <= 300)
        return units * rates[2];
    else if (units <= 400)
        return units * rates[3];
    else if (units <= 500)
        return units * rates[4];
    else if (units <= 600)
        return units * rates[5];
    else if (units <= 700)
        return units * rates[6];
    else
        return units * rates[7];
}

double calculateGST(double amount)
{
    return amount * 0.18;
}

double calculateIncomeTax(double amount)
{
    if (customerType == "Household")
        return amount * 0.10;
    else
        return amount * 0.15;
}

double calculateElectricityDuty(double consumption)
{
    return consumption * 0.015;
}

double calculateFixedCharges(int units)
{
    if (units <= 300)
        return 0;
    else if (units <= 400)
        return 200;
    else if (units <= 500)
        return 400;
    else if (units <= 600)
        return 600;
    else if (units <= 700)
        return 800;
    else
        return 1000;
}

double calculateNewConnectionCharges()
{
    double meterCost = 10000;
    double cableCost = 5000;
    double securityCost = 15000;
    double additionalCharges = 0;

    if (customerType == "Household")
    {
        if (meterType == 1)
            additionalCharges = 2500;
        else
            additionalCharges = 5000;
    }
    else
    {
        if (meterType == 1)
            additionalCharges = 35000;
        else
            additionalCharges = 70000;
    }

    double newConnectionCost = 250000;

    return meterCost + cableCost + securityCost +
           additionalCharges + newConnectionCost;
}

void displayBill()
{
    int units;

    cout << "\nEnter Units Consumed: ";
    cin >> units;

    double consumptionCharges = calculateConsumptionCharges(units);
    double duty = calculateElectricityDuty(consumptionCharges);
    double fixedCharges = calculateFixedCharges(units);

    double meterRent = 250;
    double tvFee = 35;

    double subTotal = consumptionCharges + duty +
                      fixedCharges + meterRent + tvFee;

    double gst = calculateGST(subTotal);
    double incomeTax = calculateIncomeTax(subTotal);

    double totalBill = subTotal + gst + incomeTax;

    cout << "\n========== LESCO ELECTRICITY BILL ==========\n";
    cout << "Customer Name: " << customerName << endl;
    cout << "Customer ID: " << customerID << endl;
    cout << "Customer Type: " << customerType << endl;
    cout << "Units Consumed: " << units << endl;

    cout << "\nElectricity Consumption Charges: Rs. "
         << consumptionCharges << endl;

    cout << "Electricity Duty: Rs. "
         << duty << endl;

    cout << "Fixed Charges: Rs. "
         << fixedCharges << endl;

    cout << "Meter Rent: Rs. 250" << endl;
    cout << "TV Fee: Rs. 35" << endl;

    cout << "GST: Rs. "
         << gst << endl;

    cout << "Income Tax: Rs. "
         << incomeTax << endl;

    cout << "\nTotal Payable Bill: Rs. "
         << totalBill << endl;

    cout << "============================================\n";
}

void displayCustomerDetails()
{
    cout << "\nCustomer Name: " << customerName << endl;
    cout << "Customer ID: " << customerID << endl;
    cout << "Customer Type: " << customerType << endl;

    if (meterType == 1)
        cout << "Meter Type: First Meter" << endl;
    else
        cout << "Meter Type: Second Meter" << endl;
}

int main()
{
    registerCustomer();

    int choice;

    do
    {
        choice = displayMenu();

        switch (choice)
        {
        case 1:
            displayBill();
            break;

        case 2:
        {
            double charges = calculateNewConnectionCharges();

            cout << "\nNew Connection Charges: Rs. "
                 << charges << endl;
            break;
        }

        case 3:
            displayCustomerDetails();
            break;

        case 4:
            cout << "\nProgram Closed Successfully.\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}

