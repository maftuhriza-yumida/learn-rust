#include <iostream>
#include <string>
#include <stdexcept>

namespace bank {
class Account {
    std::string owner;
    long long balance;
public:
    Account(const std::string& owner, long long balance) : owner(owner), balance(balance) {
        if (balance < 0) throw std::invalid_argument("saldo awal tidak boleh negatif");
    }
    const std::string& ownerName() const { return owner; }
    long long getBalance() const { return balance; }
    void deposit(long long amount) {
        if (amount <= 0) throw std::invalid_argument("jumlah harus positif");
        balance += amount;
    }
    void withdraw(long long amount) {
        if (amount > balance) throw std::runtime_error("saldo tidak cukup");
        balance -= amount;
    }
    std::string audit() const { return owner + "|" + std::to_string(balance); }
};

class Secret {
    std::string value;
public:
    explicit Secret(const std::string& value) : value(value) {}
    const std::string& reveal() const { return value; }
};

std::string secretDemo() { Secret secret("rahasia"); return secret.reveal(); }
}

int main() {
    bank::Account account("Budi", 100);
    std::cout << account.audit() << "\n";
    account.deposit(50);
    account.withdraw(30);
    std::cout << "saldo = " << account.getBalance() << "\n";
    std::cout << "secret = " << bank::secretDemo() << "\n";
    return 0;
}
