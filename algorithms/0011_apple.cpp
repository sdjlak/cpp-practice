// 0011 · 小明种苹果（CCF CSP 2019.09 第一题，真题）
//
// 题目：小明有 N 棵苹果树。每棵树先统计初始苹果数，然后进行 M 次疏果
//       （每次疏果给一个负数，表示去掉 |x| 个苹果）。
//       求：
//         1) T：最后所有树上剩下的苹果总数；
//         2) k：疏果最多的那棵树的编号（从 1 开始，相同取编号小的）；
//         3) P：这棵树一共疏掉了多少个苹果（正数）。
//
// 样例输入：
//   3 3
//   73 -8 -6 -4
//   76 -5 -10 -8
//   80 -6 -15 0
// 样例输出：
//   167 2 23
//
// 手算：
//   树1：73-8-6-4 = 55，疏掉 18
//   树2：76-5-10-8 = 53，疏掉 23  ← 最多
//   树3：80-6-15-0 = 59，疏掉 21
//   总 = 167
//
// 编译运行（在 D:\c++ 下执行）：
//   g++ -std=c++17 -Wall -Wextra algorithms/0011_apple.cpp -o algorithms/0011.exe
//   .\algorithms\0011.exe

#include <cstdio>
#include <vector>

struct AppleResult {
    long long total;   // 总苹果数
    int tree_id;       // 疏果最多的树编号（从 1 开始）
    int max_thin;      // 最大疏果量（正数）
};

// rows[i] = {初始苹果数, 第1次疏果, 第2次疏果, ...}，疏果是负数
AppleResult apple_count(const std::vector<std::vector<int>>& rows) {
    // 在这里写你的代码
    int mx = 0;
    int y = 0;
    long long sum = 0;
    for (std::size_t i = 0; i < rows.size(); i++) {
        int thin = 0;
        for (std::size_t j = 1; j < rows[i].size(); j++) {
            thin += rows[i][j];          // 疏果数（负数）累加
        }
        if (thin < mx) {                 // 更负 = 疏得更多；严格小于 → 并列取编号小
            mx = thin;
            y = (int)i + 1;
        }
        sum += rows[i][0] + thin;        // 初始苹果数 + 疏果（负数）
    }
    return {sum, y, -mx};
}

// ---------------- 下面是测试，不要改 ----------------

static int failed = 0;

static void expect(const std::vector<std::vector<int>>& rows, long long wantT,
                   int wantK, int wantP, const char* label) {
    AppleResult r = apple_count(rows);
    bool ok = (r.total == wantT && r.tree_id == wantK && r.max_thin == wantP);
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", label);
    if (!ok) {
        std::printf("       got T=%lld k=%d P=%d, want T=%lld k=%d P=%d\n",
                    r.total, r.tree_id, r.max_thin, wantT, wantK, wantP);
        ++failed;
    }
}

int main() {
    expect({{73, -8, -6, -4}, {76, -5, -10, -8}, {80, -6, -15, 0}},
           167, 2, 23, "官方样例");
    expect({{10, -1, -1}}, 8, 1, 2, "只有一棵树");
    expect({{5, -2}, {7, -2}, {3, -2}}, 9, 1, 2, "疏果量相同，取编号小的");

    std::printf("\n%s  (%d failure%s)\n",
                failed == 0 ? "ALL PASSED" : "SOMETHING FAILED",
                failed, failed == 1 ? "" : "s");
    return failed == 0 ? 0 : 1;
}
