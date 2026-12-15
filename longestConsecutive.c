#include <stdio.h>
#include <stdlib.h>

// qsort 需要的比较函数
int cmp(const void *a, const void *b)
{
    return *(int *)a - *(int *)b;
}

int longestConsecutive(int* nums, int numsSize)
{
    // 空数组直接返回 0
    if (numsSize == 0)
        return 0;

    // 从小到大排序 
    qsort(nums, numsSize, sizeof(int), cmp);

    int maxLen = 1;   // 最长长度，至少一个数
    int curLen = 1;   // 当前这段连续序列长度

    for (int i = 1; i < numsSize; i++)
    {
        if (nums[i] == nums[i - 1])
        {
            // 重复数字，跳过，不计数
            continue;
        }
        else if (nums[i] == nums[i - 1] + 1)
        {
            // 和前一个连续，当前长度 +1
            curLen++;
        }
        else
        {
            // 断开了，重置当前长度
            curLen = 1;
        }
        // 更新最大值
        if (curLen > maxLen)
            maxLen = curLen;
    }
    return maxLen;
}

int main(void)
{
    int nums[] = {100, 4, 200, 1, 3, 2, 5, 6};
    int n = sizeof(nums) / sizeof(nums[0]);
    int res = longestConsecutive(nums, n);
    printf("最长连续序列长度：%d\n", res);
    return 0;
}
