#include "../Mybasic/mybasic.h"

//      LeetCode 56. 合并区间

//      链接：https://leetcode.cn/problems/merge-intervals/

//      以数组 intervals 表示若干个区间的集合，其中单个区间为 intervals[i] = [starti, endi] 。
//      请你合并所有重叠的区间，并返回 一个不重叠的区间数组，该数组需恰好覆盖输入中的所有区间 。
//      示例 1：
//          输入：intervals = [[1,3],[2,6],[8,10],[15,18]]
//          输出：[[1,6],[8,10],[15,18]]
//          解释：区间 [1,3] 和 [2,6] 重叠, 将它们合并为 [1,6].
//      示例 2：
//          输入：intervals = [[1,4],[4,5]]
//          输出：[[1,5]]
//          解释：区间 [1,4] 和 [4,5] 可被视为重叠区间。
//      示例 3：
//          输入：intervals = [[4,7],[1,4]]
//          输出：[[1,7]]
//          解释：区间 [1,4] 和 [4,7] 可被视为重叠区间。
//      提示：
//          1 <= intervals.length <= 104
//          intervals[i].length == 2
//          0 <= starti <= endi <= 104

int **MergeIntervals(int **intervals, int intervalsSize, int *intervalsColSize, int *returnSize, int **returnColumnSizes);

int main()
{
    int row0 = GenerateRandomNum(1, 10);
    int col0 = 2;
    int **vec0 = GenerateRandomVecSorted2D(0, 100, row0, col0);
    printf("二维数组元素为：\n");
    PrintVecElement2D(vec0, row0, col0);
    int returnRow = 0;
    int *returnCol = (int *)malloc(sizeof(int) * row0);
    memset(returnCol, 0, sizeof(int) * row0);
    int **ansA = MergeIntervals(vec0, row0, &col0, &returnRow, &returnCol);
    printf("合并区间后为:\n");
    PrintVecElement2D(ansA, returnRow, *returnCol);
    FreeVec2D(vec0, row0);
    FreeVec2D(ansA, returnRow);
    FreeVec((int *)returnCol);
}

int Compare2DInt(const void *a, const void *b)
{
    int **tema = (int **)a;
    int **temb = (int **)b;
    if ((*tema)[0] == (*temb)[0])
    {
        return (*tema)[1] - (*temb)[1];
    }
    return (*tema)[0] - (*temb)[0];
}

// 贪心
// Time: O(nlogn)
// Space: O(n)
int **MergeIntervals(int **intervals, int intervalsSize, int *intervalsColSize, int *returnSize, int **returnColumnSizes)
{
    qsort(intervals, intervalsSize, sizeof(intervals[0]), Compare2DInt);
    int **ans = (int **)malloc(sizeof(int *) * intervalsSize);
    memset(ans, 0, sizeof(int *) * intervalsSize);
    for (int i = 0; i < intervalsSize; i++)
    {
        ans[i] = (int *)malloc(sizeof(int) * 2);
        memset(ans[i], 0, sizeof(int) * 2);
    }
    int k = 0;
    ans[k][0] = intervals[0][0];
    ans[k][1] = intervals[0][1];
    for (int i = 1; i < intervalsSize; i++)
    {
        int left = intervals[i][0];
        int right = intervals[i][1];
        if (left <= ans[k][1])
        {
            ans[k][1] = fmax(right, ans[k][1]);
        }
        else
        {
            k++;
            ans[k][0] = left;
            ans[k][1] = right;
        }
    }
    *returnSize = k + 1;
    *returnColumnSizes = (int *)malloc(sizeof(int) * intervalsSize);
    for (int i = 0; i < intervalsSize; i++)
    {
        (*returnColumnSizes)[i] = 2;
    }
    return ans;
}