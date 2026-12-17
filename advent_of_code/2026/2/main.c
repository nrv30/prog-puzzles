#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void p1a(char* prog, size_t prog_len);
void p1bAndp2(char* prog, size_t prog_len);

static char pattern[] = {'r', 'o', 'y', 'g', 'b', 'v'};

static char map [sizeof(pattern)][sizeof(pattern)];

int main() {
    #if defined TEST
        char prog[] = { 
            #embed "test.txt" 
        };
    #elif defined INPUT
        char prog[] = {
            #embed "input.txt"
        };
    #else 
        #error "must define mode"
    #endif

    #ifdef PART1
        p1a(prog, sizeof(prog));
    #endif
    p1bAndp2(prog, sizeof(prog));
}

// my initial solution
void p1a(char* prog, size_t prog_len) {    
    int pIdx = 0;
    int totalDistance = 0;
    char last = '\0';
    for (int i = 0; i < prog_len; ++i) {
        char next = prog[i];
        bool isRepeat = (next == last) ? true : false;
        
        int counter = 0;
        while (pattern[pIdx] != next || (pattern[pIdx] == last && isRepeat)) {
            if (isRepeat)
                isRepeat = false;
            pIdx = (pIdx + 1) % sizeof(pattern); 
            ++counter; 
        }
        last = next;

        totalDistance += counter;
    }

    printf("Part 1a: %d\n", totalDistance);
}

extern inline int elemToIdx(char elem) {
    switch (elem) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: assert(false);
    }
}

int compare(const void* a, const void* b) {
    char arg1 = *(const char*)a;
    char arg2 = *(const char*)b;

    int idx1 = elemToIdx(arg1);
    int idx2 = elemToIdx(arg2);

    // get the distance from r, our starting point
    int dist1 = map[0][idx1];
    int dist2 = map[0][idx2];

    // sorts ascending 
    if (dist1 < dist2) return 1;
    if (dist1 > dist2) return -1;
    return 0;

}

// https://advent-of-code.xavd.id/writeups/2026/day/2/
// solution with pre-computing distances
void p1bAndp2(char* prog, size_t prog_len) {
    // for each letter we are making a map of how far each letter is from it
    for (int i = 0; i < sizeof(pattern); ++i) {
        for (int j = 1; j <= sizeof(pattern); ++j) {
            int idx = (i + j) % sizeof(pattern);
            map[i][idx] = j;
        }
    }

    #if defined PART2
        qsort(prog, prog_len, 1, compare);
    #endif

    char last = 'r';
    int sum = 0;
    for (int i = 0; i < prog_len; ++i) {
        char next = prog[i];
        int idx1 = elemToIdx(last);
        int idx2 = elemToIdx(next);
        int count = map[idx1][idx2];
        sum += count;
        last = next;
    }
    
    #ifdef PART1
        printf("part 1b: %d\n", sum);
    #else
        printf("part 2: %d\n", sum);
    #endif
}