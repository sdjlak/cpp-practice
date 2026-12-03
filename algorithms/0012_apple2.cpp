// 0012 · 小明种苹果（续）（CCF CSP 2019.09 第二题，真题）
//
// 题目：N 棵苹果树围成一圈（第 N 棵和第 1 棵相邻）。
//       每棵树：先给初始苹果数，然后若干次操作：
//         负数 = 疏果（去掉 |x| 个）
//         正数 = 重新统计（当前苹果数变成这个数）
//       如果「重新统计的数」小于「按之前操作算出的数」，说明这棵树有苹果掉了。
//
//       求三个数：
//         1) T：最后所有树的苹果总数；
//         2) D：发生过掉落的树的数量；
//         3) E：连续三棵都掉落的组合数（成环！树 N、1、2 也算连续）。
//
// 样例 1 输入：
//   4
//   4 74 -7 -12 -57
//   5 73 -8 -6 59 -4
//   5 76 -5 -10 60 -2
//   5 80 -6 -15 59 0
// 样例 1 输出：
//   222 1 0
//   （树3 在统计 60 时发现比 76-5-10=61 少，掉了 1 个）
//
// 样例 2 输入：
//   5
//   4 10 0 9 0
//   4 10 -2 7 0
//   2 10 0
//   4 10 -3 5 0
//   4 10 -1 8 0
// 样例 2 输出：
//   39 4 2
//   （掉落的树：1、2、4、5；三连组合：4-5-1、5-1-2 共 2 个）
//
// 编译运行（在 D:\c++ 下执行）：
//   g++ -std=c++17 -Wall -Wextra algorithms/0012_apple2.cpp -o algorithms/0012.exe
//   .\algorithms\0012.exe
//
// 提示：
//   - 每棵树：cur 从 a0 开始；负数直接 cur += x；正数时若 cur > x 则掉落，且 cur = x
//   - E 的成环计数：把数组「复制一份接到后面」（长度 2N），
//     扫描 i=0..N-1 检查 drop[i]、drop[i+1]、drop[i+2] 是否都为真

#include <cstdio>
#include <vector>

struct Apple2Result {
    long long total;   // T
    int dropped;       // D：掉落的树数
    int triples;       // E：连续三棵掉落的组数（成环）
};

// rows[i] = {初始苹果数, op1, op2, ...}；正数是重新统计，负数是疏果
Apple2Result apple_continue(const std::vector<std::vector<int>>& rows) {
    int n = (int)rows.size();
    std::vector<int> drop(n, 0);      
    long long total = 0;

    for (int i = 0; i < n; i++) {
        long long cur = rows[i][0];        // 第一个数是「初始苹果数」，不是操作个数！

        for (std::size_t j = 1; j < rows[i].size(); ++j) {
            int v = rows[i][j];
            if (v < 0) {
                cur += v;                  // 疏果
            }
            else if (v > 0) {
                if (cur > v) drop[i] = 1;  // 重新统计的数比当前少 → 掉了
                cur = v;
            }
        }
        total += cur;
    }

    int D = 0;
    for (int i = 0; i < n; i++) D += drop[i];

    int E = 0;
    for (int i = 0; i < n; i++)
        if (drop[i] && drop[(i + 1) % n] && drop[(i + 2) % n]) E++;

    return { total, D, E };
}

// ---------------- 下面是测试，不要改 ----------------

static int failed = 0;

static void expect(const std::vector<std::vector<int>>& rows, long long wantT,
                   int wantD, int wantE, const char* label) {
    Apple2Result r = apple_continue(rows);
    bool ok = (r.total == wantT && r.dropped == wantD && r.triples == wantE);
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", label);
    if (!ok) {
        std::printf("       got T=%lld D=%d E=%d, want T=%lld D=%d E=%d\n",
                    r.total, r.dropped, r.triples, wantT, wantD, wantE);
        ++failed;
    }
}

int main() {
    expect({{74, -7, -12, -5},
            {73, -8, -6, 59, -4},
            {76, -5, -10, 60, -2},
            {80, -6, -15, 59, 0}},
           222, 1, 0, "官方样例 1");

    expect({{10, 0, 9, 0},
            {10, -2, 7, 0},
            {10, 0},
            {10, -3, 5, 0},
            {10, -1, 8, 0}},
           39, 4, 2, "官方样例 2（成环三连）");

    expect({{5, 0, 5, 0}}, 5, 0, 0, "单棵树，没掉");
    expect({{5, 0, 4, 0}, {5, 0, 4, 0}, {5, 0, 4, 0}},
           12, 3, 3, "三棵树全掉，环上 3 个窗口都算");

    std::printf("\n%s  (%d failure%s)\n",
                failed == 0 ? "ALL PASSED" : "SOMETHING FAILED",
                failed, failed == 1 ? "" : "s");
    return failed == 0 ? 0 : 1;
}
