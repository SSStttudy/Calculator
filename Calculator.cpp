#include <iostream>
#include <string>
#include <stack>
#include <cctype>
#include <vector>

using namespace std;

// 计算两个数的运算结果
int calculate(int a, int b, char op) {
    switch (op)
    {
    case '+':
        return a+b;
    case '-':
        return a-b;
    case '*':
        return a*b;
    case '/':
        if (b == 0){
            cout << "错误：除数不能为0" << endl;
            return 0;
        }
        return a/b;
    default:
        cout << "错误：存在非法运算符" <<endl;
    }
    return -1;
}

// 判断运算符优先级
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '(')return 0;
    return -1;
}

int evaluateExpression(const string& expr) {
    stack<int> numbers;     // 操作数栈
    stack<char> operators;  // 运算符栈
    
    // 遍历表达式
    for (int i = 0; i < expr.length(); i++) {
        char c = expr[i];
        
        if (isspace(c)) {
            continue;  // 跳过空格
        }
        else if (isdigit(c)) {
            // 读取完整数字
            int num = 0;
            while (i < expr.length() && isdigit(expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            i--;  // 回退一格，因为for循环会自增
            numbers.push(num);
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            // 处理运算符
            
            while (!operators.empty() && precedence(operators.top()) >= precedence(c)) {
                int b = numbers.top(); numbers.pop();
                int a = numbers.top(); numbers.pop();
                char op = operators.top(); operators.pop();
                numbers.push(calculate(a, b, op));
            }

            operators.push(c);

        }
        else if (c == '('){
            operators.push(c);
        }
        else if (c == ')'){
            while(!operators.empty() && operators.top() != '('){
                int b = numbers.top(); numbers.pop();
                int a = numbers.top(); numbers.pop();
                char op = operators.top(); operators.pop();
                numbers.push(calculate(a, b, op));
            }
            if (!operators.empty() && operators.top() == '('){
                operators.pop();
            } else {
                cout << "括号不匹配" <<endl; 
            }
        }
        else {
            cout <<"非法字符: " << string(1, c) <<endl;;
        }
    }
    
    // 处理剩余的运算符
    while (!operators.empty()){
        int b = numbers.top();
        numbers.pop();
        int a = numbers.top();
        numbers.pop();
        char opt = operators.top();
        operators.pop();

        numbers.push(calculate(a,b,opt));
    }
    
    
    return numbers.top();  // 返回结果
}

int main() {
    // 测试用例
    vector<pair<string, int>> testCases = {
        {"(3+5)*2", 16},      // 测试括号
        {"3*(4+5)/2", 13},    // 测试嵌套括号
        {"((2+3)*4)+5", 25},  // 测试多层嵌套
        {"10/(2+3)", 2},      // 测试除法
        {"3+5*2", 13},        // 测试优先级
        {"10-6/2+3", 10},     // 测试混合运算
    };
    
    for (const auto& test : testCases) {
        string expr = test.first;
        int expected = test.second;
        int result = evaluateExpression(expr);
        
        cout << expr << " = " << result;
        if (result == expected) {
            cout << " ✓" << endl;
        } else {
            cout << " ✗ (期望: " << expected << ")" << endl;
        }
    }
    
    return 0;
}