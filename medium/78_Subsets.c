// simple O(2^n) branch solution
// 0ms

void recurse(int* nums, int numsSize, int numsIndex, int* current, int currentSize, int** result, int* resultIndex, int* returnColumnSizes) {
    // base case
    if(numsIndex == numsSize) {
        int* column = (int*)malloc(sizeof(int) * currentSize);
        memcpy(column, current, currentSize * sizeof(int));
        returnColumnSizes[*resultIndex] = currentSize;
        result[(*resultIndex)++] = column;
        return;
    }

    // branch 1: use the element
    current[currentSize] = nums[numsIndex];
    recurse(nums, numsSize, numsIndex + 1, current, currentSize + 1, result, resultIndex, returnColumnSizes);

    // branch 2: do not use the element
    recurse(nums, numsSize, numsIndex + 1, current, currentSize, result, resultIndex, returnColumnSizes);
}


/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = (1 << numsSize);
    int** result = (int**)malloc(sizeof(int*) * *returnSize);
    *returnColumnSizes = (int*)malloc(sizeof(int) * *returnSize);
    int current[10];
    int resultIndex = 0;
    recurse(nums, numsSize, 0, (int*)current, 0, result, &resultIndex, *returnColumnSizes);
    return result;
}