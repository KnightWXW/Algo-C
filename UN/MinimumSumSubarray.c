#include "../Mybasic/mybasic.h"

//      LeetCode 3364. 最小正和子数组

//      链接: https://leetcode.cn/problems/minimum-positive-sum-subarray/

//      给你一个整数数组 nums 和 两个 整数 l 和 r。
//      你的任务是找到一个长度在 l 和 r 之间（包含）且和大于 0 的 子数组 的 最小 和。
//      返回满足条件的子数组的 最小 和。如果不存在这样的子数组，则返回 -1。
//      子数组 是数组中的一个连续 非空 元素序列。
//      示例 1：
//          输入： nums = [3, -2, 1, 4], l = 2, r = 3
//          输出： 1
//          解释：
//              长度在 l = 2 和 r = 3 之间且和大于 0 的子数组有：
//                  [3, -2] 和为 1
//                  [1, 4] 和为 5
//                  [3, -2, 1] 和为 2
//                  [-2, 1, 4] 和为 3
//              其中，子数组 [3, -2] 的和为 1，是所有正和中最小的。因此，答案为 1。
//      示例 2：
//          输入： nums = [-2, 2, -3, 1], l = 2, r = 3
//          输出： -1
//          解释：
//              不存在长度在 l 和 r 之间且和大于 0 的子数组。因此，答案为 -1。
//      示例 3：
//          输入： nums = [1, 2, 3, 4], l = 2, r = 4
//          输出： 3
//          解释：
//              子数组 [1, 2] 的长度为 2，和为 3，是所有正和中最小的。因此，答案为 3。
//      提示：
//          1 <= nums.length <= 100
//          1 <= l <= r <= nums.length
//          -1000 <= nums[i] <= 1000

int MinimumSumSubarray_A(int *nums, int numsSize, int l, int r);
int MinimumSumSubarray_B(int *nums, int numsSize, int l, int r);

int main()
{
    int n = GenerateRandomNum(1, 20);
    int *vec = GenerateRandomVec(-1000, 1000, n);
    PrintVecElement(vec, n);
    int l = GenerateRandomNum(1, n);
    int r = GenerateRandomNum(l, n);
    int ans_A = MinimumSumSubarray_A(vec, n, l, r);
    int ans_B = MinimumSumSubarray_B(vec, n, l, r);
    printf("长度在 %d 和 %d 之间且和大于 0 的子数组的最小和 为: %d\n", l, r, ans_A);
    printf("长度在 %d 和 %d 之间且和大于 0 的子数组的最小和 为: %d\n", l, r, ans_B);
    FreeVec(vec);
}

// 前缀和
// Time: O(n^2)
// Space: O(n)
int MinimumSumSubarray_A(int *nums, int numsSize, int l, int r)
{
    int ans = INT_MAX;
    int *pre = (int *)malloc(sizeof(int) * (numsSize + 1));
    memset(pre, 0, sizeof(int) * (numsSize + 1));
    pre[0] = 0;
    for (int i = 0; i < numsSize; i++)
    {
        pre[i + 1] = pre[i] + nums[i];
    }
    for (int i = l; i <= r; i++)
    {
        for (int j = 0; j + i <= numsSize; j++)
        {
            int tem = pre[j + i] - pre[j];
            if (tem > 0)
            {
                ans = fmin(ans, tem);
            }
        }
    }
    free(pre);
    return ans == INT_MAX ? -1 : ans;
}

// 滑动窗口: 每个长度的 子数组进行 滑动窗口
// Time: O(n)
// Space: O(1)
int MinimumSumSubarray_B(int *nums, int numsSize, int l, int r)
{
    int ans = INT_MAX;
    int tem = 0;
    for (int i = 0; i < l - 1; i++)
    {
        tem += nums[i];
    }
    for (int n = l; n <= r; n++)
    {
        tem += nums[n - 1];
        int sum = tem;
        if (sum > 0 && sum < ans)
        {
            ans = sum;
        }
        for (int j = n; j < numsSize; j++)
        {
            sum += (nums[j] - nums[j - n]);
            if (sum > 0 && sum < ans)
            {
                ans = sum;
            }
        }
    }
    return ans == INT_MAX ? -1 : ans;
}