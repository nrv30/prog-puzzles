#include <stdio.h>
#include <stdlib.h>

static inline int index(int row, int col, int ncols) { return row * ncols + col; }

int main() {
    #ifdef TEST
        char input[] = {
            #embed "test.txt"
        };
    #elif INPUT 
        char input[] = {
            #embed "input.txt"
        };
    #else
        #error "define a mode"
    #endif

    // remember to add newline to input file
    size_t rows, cols;
    rows = cols = 0;
    printf("size: %zu\n", sizeof(input));
    for (size_t i = 0; i < sizeof(input); ++i) {
        if (input[i] == '\n') rows++;
        else if (rows == 0) cols++;
        // printf("%c", input[i]);
    }

    char* grid = malloc(rows*cols);
    
    // need a grid stripped of newlines
    size_t j = 0;
    for (size_t i = 0; i < sizeof(input); ++i) {
        if (input[i] != '\n') grid[j++] = input[i];
    }

    // printf ("rows: %zu\n", rows);
    // printf ("cols: %zu\n", cols);

    size_t sq_count = 0;
    for (size_t row = 0; row < rows; ++row) {
        for (size_t col = 0; col < cols; ++col) {
            char c = grid[index(row, col, cols)];
            if (c == '#') {
                // repeat until another hash is found or out of bounds of the grid
                for (size_t k = col + 1; k < cols; ++k) {
                    if (grid[index(row, k, cols)] == '#') {
                        // check for the bottom ones
                        size_t y2 = row + (k - col);
                        if (y2 >= rows) break;
                        if (grid[index(y2, col, cols)] == '#' && grid[index(y2, k, cols)] == '#') sq_count++;
                    }
                }
            }
        }
    }

    free(grid);

    printf("there are %zu squares in the input\n", sq_count);
}