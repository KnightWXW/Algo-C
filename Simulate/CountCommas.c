#include "../Mybasic/mybasic.h"

//      LeetCode 3870. 统计范围内的逗号

//      链接：https://leetcode.cn/problems/count-commas-in-range/

//      给你一个整数 n。
//      返回将所有从 [1, n] (包含两端)范围内的整数以 标准 数字格式书写时所用到的 逗号总数。
//      在 标准 格式中：
//          从右边开始，每 三位 数字后插入一个逗号。
//          位数 少于四位 的数字不包含逗号。
//      示例 1：
//          输入： n = 1002
//          输出： 3
//          解释：
//              数字 "1,000"、"1,001" 和 "1,002" 每个都包含一个逗号，总计 3 个逗号。
//      示例 2：
//          输入： n = 998
//          输出： 0
//          解释：
//              从 1 到 998 的所有数字位数都少于四位，因此没有使用逗号。
//      提示：
//          1 <= n <= 105

int CountCommas(int n);

int main()
{
    int n = GenerateRandomNum(0, 10000);
    int ans_A = CountCommas(n);
    printf("统计[1, %d]范围内的逗号 为 %d \n", n, ans_A);
}

// 模拟
// Time: O(logn)
// Space: O(1)
int CountCommas(int n)
{
    int cnt = 0;
    while (n >= 1000)
    {
        cnt += (n - 999);
        n /= 1000;
    }
    return cnt;
}