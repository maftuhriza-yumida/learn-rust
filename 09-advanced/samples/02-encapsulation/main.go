package main

import "fmt"

type Account struct {
    owner   string
    balance int64
}

func NewAccount(owner string, balance int64) (Account, error) {
    if balance < 0 {
        return Account{}, fmt.Errorf("saldo awal tidak boleh negatif")
    }
    return Account{owner: owner, balance: balance}, nil
}

func (a *Account) Audit() string { return a.owner + "|" + fmt.Sprint(a.balance) }
func (a *Account) Deposit(amount int64) error {
    if amount <= 0 {
        return fmt.Errorf("jumlah harus positif")
    }
    a.balance += amount
    return nil
}
func (a *Account) Withdraw(amount int64) error {
    if amount > a.balance {
        return fmt.Errorf("saldo tidak cukup")
    }
    a.balance -= amount
    return nil
}
func (a *Account) Balance() int64 { return a.balance }

type Secret struct{ value string }

func newSecret(value string) Secret { return Secret{value: value} }
func (s Secret) Reveal() string { return s.value }
func secretDemo() string { return newSecret("rahasia").Reveal() }

func main() {
    account, _ := NewAccount("Budi", 100)
    fmt.Println(account.Audit())
    _ = account.Deposit(50)
    _ = account.Withdraw(30)
    fmt.Println("saldo =", account.Balance())
    fmt.Println("secret =", secretDemo())
}
