
#include <iostream>

using namespace std;

// Base Class
class BankAccount
{
private:
    int accountNumber;
    char accountHolderName[50];
    double balance;

public:

    BankAccount(int a, char n[], double b)
    {
        accountNumber = a;
        strcpy(accountHolderName, n);
        balance = b;
    }

    void deposit(double amount)
    {
        if(amount > 0)
        {
            balance = balance + amount;
            cout << "Amount Deposited Successfully\n";
        }
        else
        {
            cout << "Invalid Amount\n";
        }
    }

    virtual void withdraw(double amount)
    {
        if(amount > 0 && amount <= balance)
        {
            balance = balance - amount;
            cout << "Amount Withdrawn Successfully\n";
        }
        else
        {
            cout << "Insufficient Balance\n";
        }
    }

    double getBalance()
    {
        return balance;
    }

    virtual void displayAccountInfo()
    {
        cout << "\nAccount Number: " << accountNumber << "\n";
        cout << "Account Holder: " << accountHolderName << "\n";
        cout << "Balance: " << balance << "\n";
    }

    virtual double calculateInterest()
    {
        return 0;
    }

    int getAccountNumber()
    {
        return accountNumber;
    }

    void deductBalance(double amount)
    {
        balance = balance - amount;
    }

    virtual ~BankAccount() {}
};

// Savings Account
class SavingsAccount : public BankAccount
{
private:
    double interestRate;

public:

    SavingsAccount(int a, char n[], double b, double r)
        : BankAccount(a, n, b)
    {
        interestRate = r;
    }

    double calculateInterest()
    {
        return getBalance() * interestRate / 100;
    }
};

// Checking Account
class CheckingAccount : public BankAccount
{
private:
    double overdraftLimit;

public:

    CheckingAccount(int a, char n[], double b, double l)
        : BankAccount(a, n, b)
    {
        overdraftLimit = l;
    }

    bool checkOverdraft(double amount)
    {
        if(amount > getBalance() &&
           amount <= getBalance() + overdraftLimit)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    void withdraw(double amount)
    {
        if(amount > 0 &&
           (amount <= getBalance() || checkOverdraft(amount)))
        {
            deductBalance(amount);
            cout << "Amount Withdrawn Successfully\n";
        }
        else
        {
            cout << "Overdraft Limit Exceeded\n";
        }
    }
};

// Fixed Deposit Account
class FixedDepositAccount : public BankAccount
{
private:
    int term;
    double interestRate;

public:

    FixedDepositAccount(int a, char n[], double b, int t, double r)
        : BankAccount(a, n, b)
    {
        term = t;
        interestRate = r;
    }

    double calculateInterest()
    {
        return getBalance() * interestRate * term / 1200;
    }
};

// Main Function

int main()
{
    BankAccount *account[100];

    int choice, type;
    int accNo = 1001;
    int count = 0;
    int number, months;

    char name[50];

    double balance, amount, rate, limit;

    do
    {
        cout << "\n* BANKING SYSTEM *\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit Money\n";
        cout << "5. Withdraw Money\n";
        cout << "6. Display Account Information\n";
        cout << "7. Calculate Interest\n";
        cout << "8. Exit\n";

        cout << "Enter Choice: \n";
        cin >> choice;

        switch(choice)
        {
            case 1:
            case 2:
            case 3:

                if(count >= 100)
                {
                    cout << "Account Limit Full\n";
                    break;
                }

                cout << "Enter Account Holder Name: \n";
                cin >> name;

                cout << "Enter Initial Balance: \n";
                cin >> balance;

                if(balance < 0)
                {
                    cout << "Invalid Balance\n";
                    break;
                }

                if(choice == 1)
                {
                    cout << "Enter Interest Rate: \n";
                    cin >> rate;

                    if(rate < 0)
                    {
                        cout << "Invalid Interest Rate\n";
                        break;
                    }

                    account[count] = new SavingsAccount(
                        accNo, name, balance, rate);
                }

                else if(choice == 2)
                {
                    cout << "Enter Overdraft Limit: \n";
                    cin >> limit;

                    if(limit < 0)
                    {
                        cout << "Invalid Overdraft Limit\n";
                        break;
                    }

                    account[count] = new CheckingAccount(
                        accNo, name, balance, limit);
                }

                else
                {
                    cout << "Enter Duration in Months: \n";
                    cin >> months;

                    cout << "Enter Interest Rate: \n";
                    cin >> rate;

                    if(months <= 0 || rate < 0)
                    {
                        cout << "Invalid Details\n";
                        break;
                    }

                    account[count] = new FixedDepositAccount(
                        accNo, name, balance, months, rate);
                }

                cout << "Account Created Successfully\n";
                cout << "Account Number: " << accNo << "\n";

                count++;
                accNo++;

                break;

            case 4:
            case 5:

                cout << "Enter Account Number: \n";
                cin >> number;

                {
                    int found = 0;

                    for(int i = 0; i < count; i++)
                    {
                        if(account[i]->getAccountNumber() == number)
                        {
                            cout << "Enter Amount: \n";
                            cin >> amount;

                            if(choice == 4)
                            {
                                account[i]->deposit(amount);
                            }
                            else
                            {
                                account[i]->withdraw(amount);
                            }

                            found = 1;
                            break;
                        }
                    }

                    if(found == 0)
                    {
                        cout << "Account Not Found\n";
                    }
                }

                break;

            case 6:

                cout << "Enter Account Number: \n";
                cin >> number;

                {
                    int found = 0;

                    for(int i = 0; i < count; i++)
                    {
                        if(account[i]->getAccountNumber() == number)
                        {
                            account[i]->displayAccountInfo();
                            found = 1;
                            break;
                        }
                    }

                    if(found == 0)
                    {
                        cout << "Account Not Found\n";
                    }
                }

                break;

            case 7:

                cout << "Enter Account Number: \n";
                cin >> number;

                {
                    int found = 0;

                    for(int i = 0; i < count; i++)
                    {
                        if(account[i]->getAccountNumber() == number)
                        {
                            cout << "Interest: "
                                 << account[i]->calculateInterest() << "\n";

                            found = 1;
                            break;
                        }
                    }

                    if(found == 0)
                    {
                        cout << "Account Not Found\n";
                    }
                }

                break;

            case 8:

                cout << "Thank You For Using Banking System\n";
                break;

            default:

                cout << "Invalid Choice\n";
        }

    } while(choice != 8);

    for(int i = 0; i < count; i++)
    {
        delete account[i];
    }

    return 0;
}
