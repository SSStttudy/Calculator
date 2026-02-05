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

//计算中缀表达式
int evaluateInfix(const string& expr) {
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

//计算后缀表达式
int evaluatePostfix(const vector<string>& postfix) {
    stack<int> numbers;

    for (const string& token : postfix){
        if (isdigit(token[0]) || (token[0] == '-') && token.length() > 1){
            numbers.push(stoi(token));
        }
        else {
            if (numbers.size() < 2){
                cout << "表达式格式错误" << endl;
                return -1;
            }

            int b = numbers.top(); numbers.pop();
            int a = numbers.top(); numbers.pop();
            char op = token[0];

            numbers.push(calculate(a,b,op));

        }
    }

    if (numbers.size() != 1){
        cout << "表达式格式错误" << endl;
        return -1;
    }

    return numbers.top();
    
}

//中缀转后缀
vector<string> infixToPostfix(const string& expr){
    stack<char> operators;  // 运算符栈
    vector<string> output;   // 输出列表（后缀表达式）

    for (int i = 0; i < expr.length(); i++){
        char c = expr[i];
        if (isspace(c)) {
            continue;  // 跳过空格
        }
        else if (isdigit(c)) {
            // 读取完整数字
            string num = "";
            while (i < expr.length() && isdigit(expr[i])) {
                num += expr[i];
                i++;
            }
            i--;  // 回退一格，因为for循环会自增
            output.push_back(num);
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            // 处理运算符
            
            while (!operators.empty() && precedence(operators.top()) >= precedence(c)) {
                output.push_back(string(1,operators.top()));
                operators.pop();
            }

            operators.push(c);

        }
        else if (c == '('){
            operators.push(c);
        }
        else if (c == ')'){
            while(!operators.empty() && operators.top() != '('){
                output.push_back(string(1,operators.top()));
                operators.pop();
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
        if (operators.top() == '(') {
            throw runtime_error("括号不匹配");
        }
        output.push_back(string(1, operators.top()));
        operators.pop();
    }
    
    
    return output;  // 返回结果
}

// 打印后缀表达式
void printPostfix(const vector<string>& postfix) {
    for (int i = 0; i < postfix.size(); i++) {
        cout << postfix[i];
        if (i < postfix.size() - 1) cout << " ";
    }
}

// 主测试函数
int main() {
    cout << "===== 表达式计算器测试 =====" << endl;
    cout << "测试方法1: 中缀表达式直接求值" << endl;
    cout << "测试方法2: 中缀转后缀再求值" << endl;
    cout << "=============================" << endl << endl;
    
    // 测试用例
    vector<string> expressions = {
        "3+5*2",
        "(3+5)*2",
        "3*(4+5)/2",
        "((2+3)*4)+5",
        "10/(2+3)",
        "12+34*56",
        "100-50/5+3"
    };
    
    // 预期结果
    vector<int> expected = {
        3+5*2,              // 13
        (3+5)*2,            // 16
        3*(4+5)/2,          // 13
        ((2+3)*4)+5,        // 25
        10/(2+3),           // 2
        12+34*56,           // 1916
        100-50/5+3          // 93
    };
    
    // 开始测试
    for (int i = 0; i < expressions.size(); i++) {
        string expr = expressions[i];
        int expect = expected[i];
        
        cout << "测试 " << i+1 << ": " << expr << endl;
        cout << "预期结果: " << expect << endl;
        
        // 方法1: 直接求值
        int result1 = evaluateInfix(expr);
        cout << "直接求值: " << result1;
        cout << (result1 == expect ? " ✓" : " ✗") << endl;
        
        // 方法2: 转后缀再求值
        vector<string> postfix = infixToPostfix(expr);
        cout << "后缀表达式: ";
        printPostfix(postfix);
        cout << endl;
        
        int result2 = evaluatePostfix(postfix);
        cout << "后缀求值: " << result2;
        cout << (result2 == expect ? " ✓" : " ✗") << endl;
        
        // 两种方法对比
        cout << "两种方法结果" << (result1 == result2 ? "一致" : "不一致");
        cout << endl << "------------------------" << endl << endl;
    }
    
    // 额外测试：后缀表达式可视化
    cout << "===== 后缀表达式转换示例 =====" << endl;
    vector<string> demoExprs = {
        "1+2*3",
        "(1+2)*3",
        "5*(6+2)-8/4"
    };
    
    for (const string& expr : demoExprs) {
        vector<string> postfix = infixToPostfix(expr);
        cout << expr << " → ";
        printPostfix(postfix);
        cout << endl;
    }
    
    return 0;
}