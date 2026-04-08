#include <iostream>
#include <string>

int main(){

    int x,y,r;
    char s;

    std::cout << "\t================\n";
    std::cout << "\tSimple Calculator\n";
    std::cout << "\t================\n\n";

    std::cout << "Give your first number: ";
    std::cin >> x;
    std::cout << "Give your expresion (+,-,*,/): ";
    std::cin >> s;
    std::cout << "Give your second number: ";
    std::cin >> y;

    switch (s) {
        case '+':
            std::cout << "El resultado de tu operacion es: " << x + y << "\n";
            break;
        case '-':
            std::cout << "El resultado de tu operacion es: " << x - y << "\n";
            break;
        case '*':
            std::cout << "El resultado de tu operacion es: " << x * y << "\n";
            break;
        case '/':
            std::cout << "El resultado de tu operacion es: " << x / y << "\n";
            break;
        default:
            std::cout << "\n\nOPCION NO VALIDA!!!!!";
    }



    return 0;
}