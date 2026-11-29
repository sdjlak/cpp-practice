// 0009 · 买菜（CCF CSP 2018.09 第二题，真题）
//
// 题目：小 H 和小 W 各有 n 个装菜时间段 [s, t)：
//       从 s 时刻开始装，到 t 时刻结束（t 时刻不再装）。
//       两人只有同时都在装菜时才能聊天。
//       求两人能聊天的总时长，也就是两组区间「交集长度」的总和。
//
// 样例：
//   小 H：[1,3) [5,6) [9,13) [14,15)
//   小 W：[2,4) [6,7) [10,11) [13,14)
//   交集：[1,3)∩[2,4) = [2,3)  长度 1
//        [9,13)∩[10,11) = [10,11) 长度 1
//   其余都不重叠 → 输出 2
//
// 编译运行（在 D:\c++ 下执行）：
//   g++ -std=c++17 -Wall -Wextra algorithms/0009_shopping.cpp -o algorithms/0009.exe
//   .\algorithms\0009.exe
//
// 提示：双指针。
//   两个指针 i、j 分别指向小 H、小 W 的当前区间；
//   两区间的交集长度 = max(0, min(h[i].t, w[j].t) - max(h[i].s, w[j].s))
//   然后「谁先结束，谁往前走一个」（比较 h[i].t 和 w[j].t）。
//   为什么这样不会漏？因为先结束的区间，已经不可能和后面的任何区间再重叠了。

#include <algorithm>
#include <cstdio>
#include <utility>
#include <vector>

// h 和 w 是两组时间段（各自按开始时间排序且互不重叠），返回交集总长度
long long total_overlap(const std::vector<std::pair<int, int>>& h,
                        const std::vector<std::pair<int, int>>& w) {
    using ll = long long;
    using Interval = std::pair<ll, ll>;

    
    auto merge_intervals = [](const std::vector<std::pair<int, int>>& input) {
        std::vector<Interval> intervals;
        intervals.reserve(input.size());

        for (const auto& p : input) {
            if (p.first < p.second) {
                intervals.emplace_back(p.first, p.second);
            }
        }

        std::sort(intervals.begin(), intervals.end());

        std::vector<Interval> merged;
        for (const auto& p : intervals) {
            if (merged.empty() || p.first > merged.back().second) {
                merged.push_back(p);
            }
            else {
                merged.back().second =
                    std::max(merged.back().second, p.second);
            }
        }
        return merged;
        };

    std::vector<Interval> a = merge_intervals(h);
    std::vector<Interval> b = merge_intervals(w);

    ll ans = 0;
    std::size_t i = 0, j = 0;

    while (i < a.size() && j < b.size()) {
        
        ll l = std::max(a[i].first, b[j].first);
        ll r = std::min(a[i].second, b[j].second);

        if (l < r) {
            ans += r - l;
        }
        if (a[i].second < b[j].second) {
            ++i;
        }
        else if (b[j].second < a[i].second) {
            ++j;
        }
        else {
            ++i;
            ++j;
        }
    }

    return ans;
    return 0;
}

// ---------------- 下面是测试，不要改 ----------------

static int failed = 0;

static void expect(const std::vector<std::pair<int, int>>& h,
                   const std::vector<std::pair<int, int>>& w,
                   long long want, const char* label) {
    long long got = total_overlap(h, w);
    std::printf("  [%s] %s\n", got == want ? "PASS" : "FAIL", label);
    if (got != want) {
        std::printf("       got %lld, want %lld\n", got, want);
        ++failed;
    }
}

int main() {
    expect({{1, 3}, {5, 6}, {9, 13}, {14, 15}},
           {{2, 4}, {6, 7}, {10, 11}, {13, 14}},
           2, "样例：两处重叠");
    expect({{1, 10}}, {{1, 10}}, 9, "完全重叠");
    expect({{1, 2}}, {{2, 3}}, 0, "端点相接不算（t 不包含）");
    expect({{1, 2}}, {{5, 6}}, 0, "完全不重叠");
    expect({{1, 5}}, {{2, 3}, {4, 6}}, 2, "一个区间覆盖两个");
    expect({{}}, {{1, 2}}, 0, "空区间");

    std::printf("\n%s  (%d failure%s)\n",
                failed == 0 ? "ALL PASSED" : "SOMETHING FAILED",
                failed, failed == 1 ? "" : "s");
    return failed == 0 ? 0 : 1;
}
