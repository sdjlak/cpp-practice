// 0010 · 二十四点（CCF CSP 2019.03 第二题，真题）
//
// 题目：二十四点小游戏：四个 1~9 的数字，中间用 +、-、x（小写字母 x 表示乘）、/ 连接，
//       没有括号。按「先乘除后加减」的规则计算，结果恰好等于 24 就输出 Yes，否则 No。
//
// 样例输入：
//   10
//   9+3+4x3
//   5+4x5x5
//   7-9-9+8
//   5x6/5x4
//   3+5+7+9
//   1x1+9-9
//   1x9-5/9
//   8/5+6x9
//   6x7-3x6
//   6x4+4/5
// 样例输出：
//   Yes No No Yes Yes No No No Yes Yes
//
// 编译运行（在 D:\c++ 下执行）：
//   g++ -std=c++17 -Wall -Wextra algorithms/0010_twenty_four.cpp -o algorithms/0010.exe
//   .\algorithms\0010.exe
//
// 提示（简单做法，不需要栈）：
//   表达式形状固定：a op1 b op2 c op3 d
//   1) 第一遍：只处理 x 和 /——遇到乘除就把相邻两个数合并成一个结果；
//   2) 第二遍：剩下的 +、- 从左到右算。
//   可以用两个 vector：一个存数字，一个存运算符。
//
// 注意：
//   - 乘法运算符是小写字母 'x'，不是 '*'；
//   - 除法是整数除法（C++ 里 int/int 自动向下取整，和题目一致）。

#include <cstdio>
#include <string>
#include <vector>
using namespace std;
// 判断一个形如 "a op b op c op d" 的表达式（没有括号）是否恰好等于 24
bool is_twenty_four(const std::string& expr) {
    vector<int>a;
    vector<char>b;
    for (char i : expr) {
        if (i <='9' && i>='1') {
            a.push_back(i-'0');

        }
        else {
            b.push_back(i);
        }
    }
    int x = 3;
    for (int i = 0;i < b.size();i++) {
        if (b[i] == 'x') {
            a[i] = a[i] * a[i + 1];
            a.erase(a.begin()+i + 1);
            b.erase(b.begin()+i);
            x--;
            i--;
        }
        else if (b[i] == '/') {
            a[i] = a[i] / a[i + 1];
            a.erase(a.begin() + i + 1);
            b.erase(b.begin() + i);
            x--;
            i--;
        }

    }
    int sum = a[0];
    for (int i = 0; i < x; i++) {          // 剩余 x 个运算符，要跑满 x 次
        if (b[i] == '+') {
            sum += a[i + 1];
        }
        else {
            sum -= a[i + 1];
        }
    }
    if (sum == 24) {
        return true;
    }
    else {
        return false;
    }
    return false;
}

// ---------------- 下面是测试，不要改 ----------------

static int failed = 0;

static void expect(const std::string& expr, bool want, const char* label) {
    bool got = is_twenty_four(expr);
    std::printf("  [%s] %s\n", got == want ? "PASS" : "FAIL", label);
    if (got != want) {
        std::printf("       %s -> got %s, want %s\n", expr.c_str(),
                    got ? "Yes" : "No", want ? "Yes" : "No");
        ++failed;
    }
}

int main() {
    expect("9+3+4x3", true, "9+3+12 = 24");
    expect("5+4x5x5", false, "5+100 = 105");
    expect("7-9-9+8", false, "7-9-9+8 = -3");
    expect("5x6/5x4", true, "30/5*4 = 24");
    expect("3+5+7+9", true, "3+5+7+9 = 24");
    expect("1x1+9-9", false, "1+9-9 = 1");
    expect("6x7-3x6", true, "42-18 = 24");
    expect("6x4+4/5", true, "24+0 = 24（整数除法 4/5=0）");
    expect("8/5+6x9", false, "1+54 = 55");
    expect("2x2x2x2", false, "16，注意是全乘");

    std::printf("\n%s  (%d failure%s)\n",
                failed == 0 ? "ALL PASSED" : "SOMETHING FAILED",
                failed, failed == 1 ? "" : "s");
    return failed == 0 ? 0 : 1;
}
