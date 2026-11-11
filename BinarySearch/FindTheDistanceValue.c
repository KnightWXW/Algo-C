

//      LeetCode 1385. 两个数组间的距离值

//      链接: https://leetcode.cn/problems/find-the-distance-value-between-two-arrays/

//      给你两个整数数组 arr1 ， arr2 和一个整数 d ，请你返回两个数组之间的 距离值 。
//      「距离值」 定义为符合此距离要求的元素数目：对于元素 arr1[i] ，
//      不存在任何元素 arr2[j] 满足 |arr1[i]-arr2[j]| <= d 。
//      示例 1：
//          输入：arr1 = [4,5,8], arr2 = [10,9,1,8], d = 2
//          输出：2
//          解释：
//          对于 arr1[0]=4 我们有：
//                  |4-10|=6 > d=2
//                  |4-9|=5 > d=2
//                  |4-1|=3 > d=2
//                  |4-8|=4 > d=2
//              所以 arr1[0]=4 符合距离要求
//              对于 arr1[1]=5 我们有：
//                  |5-10|=5 > d=2
//                  |5-9|=4 > d=2
//                  |5-1|=4 > d=2
//                  |5-8|=3 > d=2
//              所以 arr1[1]=5 也符合距离要求
//              对于 arr1[2]=8 我们有：
//                  |8-10|=2 <= d=2
//                  |8-9|=1 <= d=2
//                  |8-1|=7 > d=2
//                  |8-8|=0 <= d=2
//              存在距离小于等于 2 的情况，不符合距离要求
//              故而只有 arr1[0]=4 和 arr1[1]=5 两个符合距离要求，距离值为 2
//      示例 2：
//          输入：arr1 = [1,4,2,3], arr2 = [-4,-3,6,10,20,30], d = 3
//          输出：2
//      示例 3：
//          输入：arr1 = [2,1,100,3], arr2 = [-5,-2,10,-3,7], d = 6
//          输出：1
//      提示：
//          1 <= arr1.length, arr2.length <= 500
//          -10^3 <= arr1[i], arr2[j] <= 10^3
//          0 <= d <= 100

int FindTheDistanceValue_A(int *arr1, int arr1Size, int *arr2, int arr2Size, int d);
int FindTheDistanceValue_B(int *arr1, int arr1Size, int *arr2, int arr2Size, int d);

int main()
{
    int n1 = GenerateRandomNum(1, 10);
    int n2 = GenerateRandomNum(1, 8);
    int *vec1 = GenerateRandomVec(1, 99, n1);
    int *vec2 = GenerateRandomVec(1, 100, n2);
    int d = GenerateRandomNum(1, 20);
    PrintVecElement(vec1, n1);
    PrintVecElement(vec2, n2);
    int ansA = FindTheDistanceValue_A(vec1, n1, vec2, n2, d);
    int ansB = FindTheDistanceValue_B(vec1, n1, vec2, n2, d);
    printf("两个数组间的距离值 为: %d\n", ansA);
    printf("两个数组间的距离值 为: %d\n", ansB);
    FreeVec(vec1);
    FreeVec(vec2);
}

// 模拟：
// Time: O(N)
// Space: O(1)
int FindTheDistanceValue_A(int *arr1, int arr1Size, int *arr2, int arr2Size, int d)
{
    int ans = 0;
    bool f = true;
    for (int i = 0; i < arr1Size; i++)
    {
        f = true;
        for (int j = 0; j < arr2Size; j++)
        {
            if (abs(arr2[j] - arr1[i]) <= d)
            {
                f = false;
                break;
            }
        }
        ans += (f ? 1 : 0);
    }
    return ans;
}

int CompareInt(const void *a, const void *b)
{
    int *tema = (int *)a;
    int *temb = (int *)b;
    return *tema - *temb;
}

bool BinarySearch(int *arr, int l, int target, int d)
{
    int left = 0;
    int right = l - 1;
    int ans = -1;
    while (left <= right)
    {
        int mid = left + ((right - left) >> 1);
        if (arr[mid] >= target)
        {
            ans = mid;
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
    }
    if (ans == -1)
    {
        return abs(arr[l - 1] - target) > d;
    }
    else if (ans == 0)
    {
        return abs(arr[ans] - target) > d;
    }
    return abs(arr[ans] - target) > d && abs(arr[ans - 1] - target) > d;
}

// 二分查找:
// Time: O(nlogn)
// Space: O(logn)
int FindTheDistanceValue_B(int *arr1, int arr1Size, int *arr2, int arr2Size, int d)
{
    int ans = 0;
    qsort(arr2, arr2Size, sizeof(int), CompareInt);

    for (int i = 0; i < arr1Size; i++)
    {
        bool f = BinarySearch(arr2, arr2Size, arr1[i], d);
        ans += (f ? 1 : 0);
    }
    return ans;
}