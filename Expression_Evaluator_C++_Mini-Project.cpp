#include <iostream>
#include <stack>
#include <string>
using namespace std;

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RED "\033[31m"
#define RESET "\033[0m"

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int calculate(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') return a / b;
    return 0;
}

int main() {
    string exp;
    cout << YELLOW << "Enter expression: " << RESET;
    getline(cin, exp);

    stack<int> numbers;
    stack<char> operators;

    for (int i = 0; i < exp.length(); i++) {

        if (exp[i] == ' ')
            continue;

        if (isdigit(exp[i])) {
            int num = 0;
            while (i < exp.length() && isdigit(exp[i])) {
                num = num * 10 + (exp[i] - '0');
                i++;
            }
            numbers.push(num);
        }

        else if (exp[i] == '(') {
            operators.push(exp[i]);
        }

        else if (exp[i] == ')') {
            while (operators.top() != '(') {
                int b = numbers.top(); numbers.pop();
                int a = numbers.top(); numbers.pop();
                char op = operators.top(); operators.pop();

                numbers.push(calculate(a, b, op));
            }
            operators.pop();
        }

        else {
            while (!operators.empty() && priority(operators.top()) >= priority(exp[i])) {
                int b = numbers.top(); numbers.pop();
                int a = numbers.top(); numbers.pop();
                char op = operators.top(); operators.pop();

                numbers.push(calculate(a, b, op));
            }
            operators.push(exp[i]);
        }
    }

    while (!operators.empty()) {
        int b = numbers.top(); numbers.pop();
        int a = numbers.top(); numbers.pop();
        char op = operators.top(); operators.pop();

        numbers.push(calculate(a, b, op));
    }

    cout << GREEN << "Result = " << numbers.top() << RESET << endl;

    return 0;
}
