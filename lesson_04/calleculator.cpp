#include <iostream>

using std::cin;
using std::cout;

enum class Operation : char {
    Add = '+',
    Subtract = '-',
    Multiply = '*',
    Divide = '/'
};

int main(){
    double num1, num2;
    char opInput;

    std::cout << "Enter the first number, operator and second number: ";
    std::cin >> num1 >>opInput >> num2;

    Operation op = static_cast<Operation>(opInput);

    switch (op)
    {
    case Operation::Add:
        cout << "Result: " << num1 + num2 << "\n";
        break;
    case Operation::Subtract:
        cout << "Result: " << num1 - num2 << "\n";
        break;
    case Operation::Multiply:
        cout << "Result: " << num1 * num2 << "\n";
        break;
    case Operation::Divide:
        if (num2 != 0) {
            cout << "Result: " << num1 / num2 << "\n";
        } else {
            cout << "Error: Zero Division \n";
        }
        break;
    default:
    cout << "Error: Unknown operation!" << "\n";
        break;
    }
}