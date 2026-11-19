#include "../Mybasic/mybasic.h"

//      LeetCode 3105. 最长的严格递增或递减子数组

//      链接: https://leetcode.cn/problems/longest-strictly-increasing-or-decreasing-subarray/

//      给你一个整数数组 nums 。
//      返回数组 nums 中 严格递增 或 严格递减 的最长非空子数组的长度。
//      示例 1：
//          输入：nums = [1,4,3,3,2]
//          输出：2
//          解释：
//              nums 中严格递增的子数组有[1]、[2]、[3]、[3]、[4] 以及 [1,4] 。
//              nums 中严格递减的子数组有[1]、[2]、[3]、[3]、[4]、[3,2] 以及
//              [4,3] 。 因此，返回 2 。
//      示例 2：
//          输入：nums = [3,3,3,3]
//          输出：1
//          解释：
//              nums 中严格递增的子数组有 [3]、[3]、[3] 以及 [3] 。
//              nums 中严格递减的子数组有 [3]、[3]、[3] 以及 [3] 。
//              因此，返回 1 。
//      示例 3：
//          输入：nums = [3,2,1]
//          输出：3
//          解释：
//              nums 中严格递增的子数组有 [3]、[2] 以及 [1] 。
//              nums 中严格递减的子数组有 [3]、[2]、[1]、[3,2]、[2,1] 以及
//              [3,2,1] 。 因此，返回 3 。
//      提示：
//          1 <= nums.length <= 50
//          1 <= nums[i] <= 50

int LongestMonotonicSubarray_A(int *nums, int numsSize);
int LongestMonotonicSubarray_B(int *nums, int numsSize);

int main()
{
    int n = GenerateRandomNum(1, 20);
    int *arr = GenerateRandomVec(0, 10, n);
    int ansA = LongestMonotonicSubarray_A(arr, n);
    int ansB = LongestMonotonicSubarray_B(arr, n);
    PrintVecElement(arr, n);
    printf("最长的严格递增或递减子数组的长度为: %d\n", ansA);
    printf("最长的严格递增或递减子数组的长度为: %d\n", ansB);
    FreeVec(arr);
}

// 模拟
// Time: O(n)
// Space: O(1)
int LongestMonotonicSubarray_A(int *nums, int numsSize)
{
    int ans = 1;
    int cnt = 1;
    int pre = nums[0];
    for (int i = 1; i < numsSize; i++)
    {
        if (pre < nums[i])
        {
            cnt++;
        }
        else
        {
            cnt = 1;
        }
        ans = max(ans, cnt);
        pre = nums[i];
    }
    cnt = 1;
    pre = nums[0];
    for (int i = 1; i < numsSize; i++)
    {
        if (pre > nums[i])
        {
            cnt++;
        }
        else
        {
            cnt = 1;
        }
        ans = max(ans, cnt);
        pre = nums[i];
    }
    return ans;
}

// 模拟
// Time: O(n)
// Space: O(1)
int LongestMonotonicSubarray_B(int *nums, int numsSize)
{
    int ans = 1;
    int cnt1 = 1;
    int cnt2 = 1;
    for (int i = 1; i < numsSize; i++)
    {
        if (nums[i] <= nums[i - 1])
        {
            ans = max(ans, cnt1);
            cnt1 = 1;
        }
        else
        {
            cnt1++;
        }
        if (nums[i] >= nums[i - 1])
        {
            ans = max(ans, cnt2);
            cnt2 = 1;
        }
        else
        {
            cnt2++;
        }
    }
    ans = max(ans, max(cnt1, cnt2));
    return ans;
}