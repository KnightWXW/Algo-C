#include "../Mybasic/mybasic.h"

//      LeetCode 189. 轮转数组

//      链接：https://leetcode.cn/problems/rotate-array/

//      给你一个数组，将数组中的元素向右轮转 k 个位置，其中 k 是非负数。
//      示例 1:
//          输入: nums = [1,2,3,4,5,6,7], k = 3
//          输出: [5,6,7,1,2,3,4]
//          解释:
//              向右轮转 1 步: [7,1,2,3,4,5,6]
//              向右轮转 2 步: [6,7,1,2,3,4,5]
//              向右轮转 3 步: [5,6,7,1,2,3,4]
//      示例 2:
//          输入：nums = [-1,-100,3,99], k = 2
//          输出：[3,99,-1,-100]
//          解释:
//              向右轮转 1 步: [99,-1,-100,3]
//              向右轮转 2 步: [3,99,-1,-100]
//      提示：
//          1 <= nums.length <= 105
//          -231 <= nums[i] <= 231 - 1
//          0 <= k <= 105
//      进阶：
//          尽可能想出更多的解决方案，至少有 三种 不同的方法可以解决这个问题。
//          你可以使用空间复杂度为 O(1) 的 原地 算法解决这个问题吗？

void Rotate_A(int *nums, int numsSize, int k);

int main()
{
    int n = GenerateRandomNum(0, 10);
    int *vec = GenerateRandomVec(0, 10, n);
    PrintVecElement(vec, n);
    int k = GenerateRandomNum(0, 10);
    Rotate_A(vec, n, k);
    printf("数组中的元素向右轮转 %d 个位置为\n", k);
    PrintVecElement(vec, n);
    FreeVec(vec);
}

void Reverse(int* nums, int i, int j)
{
    
    while(i <= j)
    {
        int tem = nums[i];
        nums[i] = nums[j];
        nums[j] = tem;
        i++;
        j--;
    }
    return ;
}

// 反转数组: 三次反转数组
// Time: O(n)
// Space: O(1)
void Rotate_A(int* nums, int numsSize, int k)
{
    k = k % numsSize;
    if(k == 0)
    {
        return;
    }
    Reverse(nums, 0, numsSize - 1);
    Reverse(nums, 0, k - 1);
    Reverse(nums, k, numsSize - 1);
}
