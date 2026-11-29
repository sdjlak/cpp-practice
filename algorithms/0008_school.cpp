// 0008 · 小明上学（CCF CSP 2018.12 第一题，真题）
//
// 题目：红绿灯循环：红灯 r 秒 → 绿灯 g 秒 → 黄灯 y 秒 → 红灯……
//       小明上学路上经过若干段，每段是一条记录 (k, t)：
//         k=0：一段道路，通过需 t 秒
//         k=1：遇到红灯，此时还剩 t 秒变绿灯
//         k=2：遇到黄灯，此时还剩 t 秒变红灯（注意：黄灯之后是红灯！）
//         k=3：遇到绿灯，此时还剩 t 秒变黄灯（绿灯够用，直接通过）
//       求小明到学校一共花了多少秒。
//
// 官方样例：
//   r=30, y=3, g=30，8 条记录：
//     (0,10) (1,5) (0,11) (2,2) (0,6) (0,3) (3,10) (0,3)
//   输出 70
//   手算一遍：
//     道路 10 秒 → 等红灯 5 秒 → 道路 11 秒 → 等黄灯 2 秒 + 熬完红灯 30 秒
//     → 道路 6 秒 → 道路 3 秒 → 绿灯直接过 → 道路 3 秒 = 70
//
// 编译运行（在 D:\c++ 下执行）：
//   g++ -std=c++17 -Wall -Wextra algorithms/0008_school.cpp -o algorithms/0008.exe
//   .\algorithms\0008.exe
//
// 提示：
//   k=0 → 直接累加 t
//   k=1 → 等 t 秒
//   k=2 → 等 t 秒 + r 秒（黄灯只剩 t 秒，接下来要熬完整个红灯）
//   k=3 → 不用等（绿灯剩余时间够通过）

#include <cstdio>
#include <utility>
#include <vector>

// r/g/y 是红/绿/黄灯的时长；segs 是 (k, t) 记录序列，返回总耗时
long long total_time(int r, int y, int g, const std::vector<std::pair<int, int>>& segs) {

        (void)y;

        (void)g;


        long long total = 0;


        for (const auto& seg : segs) {

            int k = seg.first;

            int t = seg.second;


            switch (k) {

            case 0:  

            case 1:  

                total += t;

                break;

            case 2:  

                total += static_cast<long long>(t) + r;

                break;

            case 3:  

                break;

            }

        }


        return total;

    return 0;
}

// ---------------- 下面是测试，不要改 ----------------

static int failed = 0;

static void expect(int r, int y, int g, const std::vector<std::pair<int, int>>& segs,
                   long long want, const char* label) {
    long long got = total_time(r, y, g, segs);
    std::printf("  [%s] %s\n", got == want ? "PASS" : "FAIL", label);
    if (got != want) {
        std::printf("       got %lld, want %lld\n", got, want);
        ++failed;
    }
}

int main() {
    expect(30, 3, 30, {{0, 10}, {1, 5}, {0, 11}, {2, 2}, {0, 6}, {0, 3}, {3, 10}, {0, 3}},
           70, "官方样例");
    expect(30, 3, 30, {{0, 5}, {0, 3}}, 8, "只有道路");
    expect(30, 3, 30, {{3, 20}}, 0, "绿灯直接过，不用等");
    expect(30, 3, 30, {{2, 3}}, 33, "黄灯剩 3 秒 + 红灯 30 秒");
    expect(30, 3, 30, {{1, 10}}, 10, "红灯剩 10 秒");
    expect(10, 2, 10, {{0, 3}, {1, 4}, {0, 2}}, 9, "道路 + 红灯 + 道路");

    std::printf("\n%s  (%d failure%s)\n",
                failed == 0 ? "ALL PASSED" : "SOMETHING FAILED",
                failed, failed == 1 ? "" : "s");
    return failed == 0 ? 0 : 1;
}
