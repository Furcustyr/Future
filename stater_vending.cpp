#include <iostream>
#include <string>

using namespace std;

class VendingMachine;

class State {
public:
    virtual ~State() = default;
    virtual void insertCoin(VendingMachine* vm) = 0;
    virtual void dispense(VendingMachine* vm) = 0;
    virtual void ejectCoin(VendingMachine* vm) = 0;
};

class NoCoinState : public State {
public:
    void insertCoin(VendingMachine* vm) override;
    void dispense(VendingMachine* vm) override { cout << "Вставьте монету!" << endl; }
    void ejectCoin(VendingMachine* vm) override { cout << "Нет монеты." << endl; }
};

class HasCoinState : public State {
public:
    void insertCoin(VendingMachine* vm) override { cout << "Уже оплачено." << endl; }
    void dispense(VendingMachine* vm) override;
    void ejectCoin(VendingMachine* vm) override;
};

class SoldOutState : public State {
public:
    void insertCoin(VendingMachine* vm) override { cout << "Нет товара." << endl; }
    void dispense(VendingMachine* vm) override { cout << "Нет товара." << endl; }
    void ejectCoin(VendingMachine* vm) override { cout << "Нет монеты." << endl; }
};

class VendingMachine {
private:
    State* state;
    int stock;
public:
    VendingMachine(int s = 2) : stock(s), state(new NoCoinState()) {}
    ~VendingMachine() { delete state; }
    void setState(State* s) { delete state; state = s; }
    void insertCoin() { state->insertCoin(this); }
    void dispense() {
        if (stock <= 0) setState(new SoldOutState());
        state->dispense(this);
    }
    void ejectCoin() { state->ejectCoin(this); }
    void takeItem() { if (stock > 0) stock--; }
    bool hasItem() { return stock > 0; }
};

void NoCoinState::insertCoin(VendingMachine* vm) {
    cout << "Принято." << endl;
    vm->setState(new HasCoinState());
}

void HasCoinState::dispense(VendingMachine* vm) {
    vm->takeItem();
    cout << "Выдано." << endl;
    vm->setState(vm->hasItem() ? new NoCoinState() : new SoldOutState());
}

void HasCoinState::ejectCoin(VendingMachine* vm) {
    cout << "Возврат." << endl;
    vm->setState(new NoCoinState());
}

int main() {
    VendingMachine vm(1);
    vm.dispense();
    vm.insertCoin();
    vm.dispense();
    vm.insertCoin();
    vm.ejectCoin();
    vm.dispense();
}