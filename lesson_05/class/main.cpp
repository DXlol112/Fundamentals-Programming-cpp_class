#include <iostream>

void task1(){
    int energy, delta;
    std::cin >> energy >> delta;

    int& service = energy;
    const int& display = energy;

    service += delta;

    std::cout << energy << " " << display << "\n";
}

// task 2
void increase(int x){
    std::cout << x + 10;
}

//task3
void exchange(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

//task4
void split(int boxes, int capacity,
            int& full, int & rest){
            full = boxes / capacity;
            rest = boxes % capacity;
            }

//task5
void task5() {
    int readings[5] {};
    for (auto & x : readings) {
        std::cin >> x;
    }
    
    int delta;
    std::cin >> delta;

    for (auto& x : readings) {
        x += delta;
    }
    
    int sum = 0;
    for (const auto& x : readings){
        sum =+ x;
    }
    std::cout << sum << "\n";
}
//task6
void adjust(double& x) {
    x += 0.5;
}

int main() {
    task1();
    
    int a;
    std::cin >> a;
    int& alias = a;
    increase(alias);
    std::cout << a << "\n";


    int left, right;
    std::cin >> left, right;
    exchange(left, right);
    std::cout << left << " " << right << "\n";

    int boxes, capcity;
    std::cin >> boxes, capcity;
    int full = 0;
    int rest = 0;
    split(boxes, capcity, full, rest);
    std::cout << full << " " << rest << "\n";

    task5();

    double value = 2.5;
    adjust(value);
    std::cout << value << '\n';

}