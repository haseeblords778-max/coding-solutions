/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int origRows = matSize;
    int origCols = (origRows > 0) ? matColSize[0] : 0;

    if (origRows * origCols != r * c) {
        *returnSize = origRows;
        *returnColumnSizes = (int*)malloc(origRows * sizeof(int));
        int** origCopy = (int**)malloc(origRows * sizeof(int*));
        for (int i = 0; i < origRows; i++) {
            (*returnColumnSizes)[i] = origCols;
            origCopy[i] = (int*)malloc(origCols * sizeof(int));
            for (int j = 0; j < origCols; j++) {
                origCopy[i][j] = mat[i][j];
            }
        }
        return origCopy;
    }

    *returnSize = r;
    *returnColumnSizes = (int*)malloc(r * sizeof(int));
    int** reshaped = (int**)malloc(r * sizeof(int*));

    for (int i = 0; i < r; i++) {
        (*returnColumnSizes)[i] = c;
        reshaped[i] = (int*)malloc(c * sizeof(int));
    }

    for (int idx = 0; idx < r * c; idx++) {
        reshaped[idx / c][idx % c] = mat[idx / origCols][idx % origCols];
    }

    return reshaped;
}