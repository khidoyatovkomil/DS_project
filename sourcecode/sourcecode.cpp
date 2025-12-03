#include <iostream>
#include <string>
using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string dateTime;
    Transaction* next;

    Transaction(string t, double a, string dt) {
        type = t;
        amount = a;
        dateTime = dt;
        next = NULL;
    }
};

class TransactionList {
private:
    Transaction* head;

public:
    TransactionList() {
        head = NULL;
    }

    void insertEnd(string type, double amount, string dateTime) {
        Transaction* temp = new Transaction(type, amount, dateTime);

        if (head == NULL) {
            head = temp;
            return;
        }

        Transaction* cur = head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = temp;
    }

    void display() {
        Transaction* cur = head;
        if (cur == NULL) {
            cout << "  No transactions found.\n";
            return;
        }
        while (cur != NULL) {
            cout << "  [" << cur->dateTime << "] " << cur->type
                << " : " << cur->amount << endl;
            cur = cur->next;
        }
    }

    int count() {
        int c = 0;
        Transaction* cur = head;
        while (cur != NULL) {
            c++;
            cur = cur->next;
        }
        return c;
    }
};

class AccountNode {
public:
    int accountNumber;
    string name;
    double balance;

    TransactionList history;

    AccountNode* left;
    AccountNode* right;

    AccountNode(int acc, string nm, double bal) {
        accountNumber = acc;
        name = nm;
        balance = bal;
        left = NULL;
        right = NULL;
    }
};

class BST {
public:
    AccountNode* root;

    BST() {
        root = NULL;
    }

    AccountNode* insert(AccountNode* node, AccountNode* newNode) {
        if (node == NULL) return newNode;

        if (newNode->accountNumber < node->accountNumber)
            node->left = insert(node->left, newNode);
        else if (newNode->accountNumber > node->accountNumber)
            node->right = insert(node->right, newNode);

        return node;
    }

    AccountNode* search(AccountNode* node, int acc) {
        if (node == NULL) return NULL;
        if (node->accountNumber == acc) return node;

        if (acc < node->accountNumber)
            return search(node->left, acc);
        else
            return search(node->right, acc);
    }
};

class PendingTransaction {
public:
    int accountNumber;
    string type;
    double amount;
    string dateTime;
};

class CircularQueue {
private:
    static const int SIZE = 100;
    PendingTransaction arr[SIZE];
    int front, rear;

public:
    CircularQueue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() {
        return (front == -1);
    }

    bool isFull() {
        return (front == 0 && rear == SIZE - 1) || (front == rear + 1);
    }

    void enqueue(PendingTransaction item) {
        if (isFull()) {
            cout << "Queue Overflow!\n";
            return;
        }

        if (front == -1)
            front = rear = 0;
        else if (rear == SIZE - 1)
            rear = 0;
        else
            rear++;

        arr[rear] = item;
    }

    bool dequeue(PendingTransaction& item) {
        if (isEmpty()) {
            return false;
        }

        item = arr[front];

        if (front == rear)
            front = rear = -1;
        else if (front == SIZE - 1)
            front = 0;
        else
            front++;

        return true;
    }
};

class BankSystem {
private:
    BST accounts;
    CircularQueue queue;

public:
    void createAccount() {
        int accNo;
        string name;
        double balance;

        cout << "Enter account number: ";
        cin >> accNo;
        cin.ignore();

        cout << "Enter name: ";
        getline(cin, name);

        cout << "Enter initial balance: ";
        cin >> balance;

        AccountNode* newAcc = new AccountNode(accNo, name, balance);
        accounts.root = accounts.insert(accounts.root, newAcc);

        cout << "Account created!\n";
    }

    void deposit() {
        int accNo;
        double amount;
        string dt;

        cout << "Enter account number: ";
        cin >> accNo;

        AccountNode* acc = accounts.search(accounts.root, accNo);
        if (acc == NULL) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter amount: ";
        cin >> amount;
        cin.ignore();

        cout << "Enter date/time: ";
        getline(cin, dt);

        acc->balance += amount;
        acc->history.insertEnd("Deposit", amount, dt);

        cout << "Deposit successful!\n";
    }

    void withdrawal() {
        int accNo;
        double amount;
        string dt;

        cout << "Enter account number: ";
        cin >> accNo;

        AccountNode* acc = accounts.search(accounts.root, accNo);
        if (acc == NULL) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter amount: ";
        cin >> amount;
        cin.ignore();

        if (acc->balance < amount) {
            cout << "Insufficient funds!\n";
            return;
        }

        cout << "Enter date/time: ";
        getline(cin, dt);

        acc->balance -= amount;
        acc->history.insertEnd("Withdrawal", amount, dt);

        cout << "Withdrawal successful!\n";
    }

    void addQueue() {
        PendingTransaction p;
        int t;

        cout << "Account number: ";
        cin >> p.accountNumber;

        cout << "Type (1=Deposit, 2=Withdrawal): ";
        cin >> t;

        if (t == 1) p.type = "Deposit";
        else p.type = "Withdrawal";

        cout << "Amount: ";
        cin >> p.amount;
        cin.ignore();

        cout << "Enter date/time: ";
        getline(cin, p.dateTime);

        queue.enqueue(p);

        cout << "Transaction added to queue.\n";
    }

    void processQueue() {
        PendingTransaction p;

        while (queue.dequeue(p)) {
            AccountNode* acc = accounts.search(accounts.root, p.accountNumber);
            if (acc == NULL) {
                cout << "Account not found for queued transaction!\n";
                continue;
            }

            if (p.type == "Deposit") {
                acc->balance += p.amount;
                acc->history.insertEnd("Deposit (queued)", p.amount, p.dateTime);
            }
            else {
                if (acc->balance >= p.amount) {
                    acc->balance -= p.amount;
                    acc->history.insertEnd("Withdrawal (queued)", p.amount, p.dateTime);
                }
                else {
                    cout << "Insufficient funds for queued withdrawal!\n";
                }
            }
        }
        cout << "Queue processed.\n";
    }

    void showHistory() {
        int accNo;
        cout << "Enter account number: ";
        cin >> accNo;

        AccountNode* acc = accounts.search(accounts.root, accNo);
        if (acc == NULL) {
            cout << "Account not found.\n";
            return;
        }

        cout << "\nTransaction history:\n";
        acc->history.display();
    }

    void searchAccount() {
        int accNo;
        cout << "Enter account number: ";
        cin >> accNo;

        AccountNode* acc = accounts.search(accounts.root, accNo);
        if (acc == NULL) {
            cout << "Account not found.\n";
            return;
        }

        cout << "\nAccount Details:\n";
        cout << "Number: " << acc->accountNumber << endl;
        cout << "Name:   " << acc->name << endl;
        cout << "Balance:" << acc->balance << endl;
        cout << "Transactions: " << acc->history.count() << endl;
    }
};

int main() {
    BankSystem bank;
    int ch;

    while (true) {
        cout << endl;
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdrawal\n";
        cout << "4. Add Pending Transaction\n";
        cout << "5. Process Pending Queue\n";
        cout << "6. Show Transaction History\n";
        cout << "7. Search Account\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
        case 1: bank.createAccount(); break;
        case 2: bank.deposit(); break;
        case 3: bank.withdrawal(); break;
        case 4: bank.addQueue(); break;
        case 5: bank.processQueue(); break;
        case 6: bank.showHistory(); break;
        case 7: bank.searchAccount(); break;
        case 0: return 0;
        default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}