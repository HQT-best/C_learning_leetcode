#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 字符比较函数，给 qsort 排字符串内部字符
int cmp_char(const void *a, const void *b)
{
    return *(char *)a - *(char *)b;
}

// 根据原字符串，得到它排序后的副本，作为分组标识
void getSortedStr(const char *src, char *buf)
{
    strcpy(buf, src);
    int len = strlen(buf);
    qsort(buf, len, sizeof(char), cmp_char);
}

char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes)
{
    // 最多 strsSize 个分组
    char ***result = (char ***)malloc(strsSize * sizeof(char **));
    *returnColumnSizes = (int *)malloc(strsSize * sizeof(int));

    // 保存每一组对应的排序后的标识串
    char **groupKey = (char **)malloc(strsSize * sizeof(char *));

    int groupCount = 0; // 当前已经有多少组

    for (int i = 0; i < strsSize; i++)
    {
        char keyBuf[101];
        getSortedStr(strs[i], keyBuf);

        int found = 0;
        // 遍历已经建好的组，看标识是否一样
        for (int g = 0; g < groupCount; g++)
        {
            if (strcmp(groupKey[g], keyBuf) == 0)
            {
                // 找到匹配的组，放进去
                result[g][(*returnColumnSizes)[g]] = strs[i];
                (*returnColumnSizes)[g]++;
                found = 1;
                break;
            }
        }
        if (!found)
        {
            // 新建一组
            result[groupCount] = (char **)malloc(strsSize * sizeof(char *));
            result[groupCount][0] = strs[i];
            (*returnColumnSizes)[groupCount] = 1;

            // 保存这个组的标识
            groupKey[groupCount] = (char *)malloc(strlen(keyBuf) + 1);
            strcpy(groupKey[groupCount], keyBuf);

            groupCount++;
        }
    }

    *returnSize = groupCount;

    // 释放 groupKey 里存的标识字符串
    for (int g = 0; g < groupCount; g++)
    {
        free(groupKey[g]);
    }
    free(groupKey);

    return result;
}

// 打印结果，方便看
void printAns(char ***ans, int groupCnt, int *colSize)
{
    printf("[\n");
    for (int g = 0; g < groupCnt; g++)
    {
        printf("  [");
        for (int j = 0; j < colSize[g]; j++)
        {
            if (j > 0) printf(", ");
            printf("\"%s\"", ans[g][j]);
        }
        printf("]\n");
    }
    printf("]\n");
}

// 释放结果里 malloc 出来的数组（原字符串不用释放）
void freeAns(char ***ans, int groupCnt, int *colSize)
{
    for (int g = 0; g < groupCnt; g++)
    {
        free(ans[g]);
    }
    free(ans);
    free(colSize);
}

int main(void)
{
    // 测试样例
    char *strs[] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    int n = sizeof(strs) / sizeof(strs[0]);
    int retSize;
    int *colSizes;

    char ***res = groupAnagrams(strs, n, &retSize, &colSizes);

    printAns(res, retSize, colSizes);
    freeAns(res, retSize, colSizes);

    return 0;
}
