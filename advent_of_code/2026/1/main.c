#include <stdio.h>
#include <stdlib.h>

int search(int* arr, int len, int item) {
    for (int i = 0; i < len; ++i) {
        if (arr[i] == item){
            return i;
        }
    }
    
    return -1;
}

// pass the lenngth then filename
// wc -l filename | xargs main
int main(int argc, char** argv) {
    if (argc != 3) {
        for (int i = 0; i < argc; ++i) {
            printf("%s\n", argv[i]);
        }
        printf("Invalid arguments\n");
        return EXIT_FAILURE;
    }

    FILE* f = fopen(argv[2], "r");
    if (!f) {
        printf("invalid files\n");
    }
    
    // if every line was unique that would be max
    int maxIdsCount          = strtol(argv[1], NULL, 10);
    int ids [maxIdsCount]    = {};
    int freqs [maxIdsCount]  = {};
    
    int id;
    int counter = 0;
    while ((fscanf(f, "%d", &id)) == 1) {
        int idx = search(ids, counter + 1, id);
        if (idx == -1) {
            ids[counter] = id;
            freqs[counter]++;
            counter++;
        }
        else
        {
            freqs[idx]++;
        }
    }
    
    for (int i = 0; i < counter; ++i) {
        printf("Id: %d Freq: %d\n", ids[i], freqs[i]);
    }
    
    // part 1
    int m1, m2, m3;
    int idx1, idx2, idx3;
    m1 = m2 = m3 = idx1 = idx2 = idx3 =  0;
    for (int i = 0; i < counter; ++i) {
        if (freqs[i] > m1) {
            m3 = m2;
            idx3 = idx2;
            m2 = m1;
            idx2 = idx1;
            m1 = freqs[i];
            idx1 = i;
        }
        else if (freqs[i] > m2)
        {
            m3 = m2;
            idx3 = idx2;
            m2 = freqs[i];
            idx2 = i;
        }
        else if (freqs[i] > m3)
        {
            m3 = freqs[i];
            idx3 = i;
        }
    }
    
    printf ("Part 1: %d\n", ids[idx1]*ids[idx2]*ids[idx3]);
    
    // part 2
    m1 = m2 = m3 = freqs[0];
    idx1 = idx2 = idx3 = 0;
    for (int i = 1; i < counter; ++i) {
        if (freqs[i] < m1) {
            m3 = m2;
            idx3 = idx2;
            m2 = m1;
            idx2 = idx1;
            m1 = freqs[i];
            idx1 = i;
        }
        else if (freqs[i] < m2)
        {
            m3 = m2;
            idx3 = idx2;
            m2 = freqs[i];
            idx2 = i;
        }
        else if (freqs[i] < m3)
        {
            m3 = freqs[i];
            idx3 = i;
        }
    }
    
    printf ("Part 2: %d\n", ids[idx1]*ids[idx2]*ids[idx3]);
}