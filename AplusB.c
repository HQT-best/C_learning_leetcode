#include <stdio.h>
#include <stdlib.h>

/**
 * @brief 两数之和 暴力解法
 * @param nums 数组首地址
 * @param numsSize 数组元素个数
 * @param target 目标和
 * @param returnSize 输出：结果数组长度
 * @return 存放两个下标的数组（堆分配）
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize)
{
    // 结果一定是两个下标，所以返回长度设为 2
    *returnSize = 2;
    // 在堆上开辟 2 个 int 的空间，保存答案下标
    int* ans = (int*)malloc(sizeof(int) * 2);

    // i 取第一个数
    for (int i = 0; i < numsSize; i++)
    {
        // j 从 i+1 开始，保证不和 i 是同一个元素
        for (int j = i + 1; j < numsSize; j++)
        {
            if (nums[i] + nums[j] == target)
            {
                ans[0] = i;
                ans[1] = j;
                return ans;
            }
        }
    }

    // 题目保证一定有解，这一行只是兜底
    *returnSize = 0;
    free(ans);
    return NULL;
}

int main(void)
{
    // 测试样例，可以自己改
    int nums[] = {2, 7, 11, 15};
    int target = 9;
    int size = sizeof(nums) / sizeof(nums[0]);
    int ret_len;

    // 调用函数
    int* res = twoSum(nums, size, target, &ret_len);

    if (res != NULL)
    {
        printf("下标：%d , %d\n", res[0], res[1]);
        // malloc 出来的内存，用完一定要释放
        free(res);
    }

    return 0;
}
