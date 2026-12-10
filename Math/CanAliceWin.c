#include "../Mybasic/mybasic.h"

//      LeetCode 3360. 移除石头游戏

//      链接: https://leetcode.cn/problems/stone-removal-game/

//      Alice 和 Bob 在玩一个游戏，他们俩轮流从一堆石头中移除石头，Alice 先进行操作。
//      Alice 在第一次操作中移除 恰好 10 个石头。
//      接下来的每次操作中，每位玩家移除的石头数 恰好 为另一位玩家上一次操作的石头数减 1 。
//      第一位没法进行操作的玩家输掉这个游戏。
//      给你一个正整数 n 表示一开始石头的数目，
//      如果 Alice 赢下这个游戏，请你返回 true ，否则返回 false 。
//      示例 1：
//          输入：n = 12
//          输出：true
//          解释：
//              Alice 第一次操作中移除 10 个石头，剩下 2 个石头给 Bob 。
//              Bob 无法移除 9 个石头，所以 Alice 赢下游戏。
//      示例 2：
//          输入：n = 1
//          输出：false
//          解释：
//              Alice 无法移除 10 个石头，所以 Alice 输掉游戏。
//      提示：
//          1 <= n <= 50

bool CanAliceWin_A(int n);
bool CanAliceWin_B(int n);

int main()
{
    int n = GenerateRandomNum(1, 50);
    bool ansA = CanAliceWin_A(n);
    bool ansB = CanAliceWin_B(n);
    printf("石头数为 %d, Alice 是否能赢下这个游戏: %s\n", n, ansA ? "true" : "false");
    printf("石头数为 %d, Alice 是否能赢下这个游戏: %s\n", n, ansB ? "true" : "false");
}

// 模拟
// Time: O(n)
// Space: O(1)
bool CanAliceWin_A(int n)
{
    int cnt = 0;
    int k = 10;
    while (n >= 0)
    {
        n -= k;
        k--;
        cnt++;
    }
    return ((k & 1) == 0);
}

// 数学
// Time: O(1)
// Space: O(1)
bool CanAliceWin_B(int n)
{
    int k = (21 - sqrt(441 - 8 * n)) / 2;
    return k % 2 == 1;
}