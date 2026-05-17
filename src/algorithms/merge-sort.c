#include "merge-sort.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "logic/ordering.h"

#include <string.h>

void merge_sort_multiple(def* def, index_t count, int input_count, merge_sort_input** input, index_t* offsets) {
    if (count <= 1) {
        return;
    }
    object** arr[input_count];
    object** space[input_count];
    for (int p = 0; p < input_count; p++) {
        arr[p] = input[p]->initial;
        space[p] = input[p]->empty_space;
        memcpy(space[p], arr[p], count * sizeof(object*));
    }
    offsets[0] = 0;
    index_t bin_start = 0;
    index_t bin_count = 0;
    char dir = 0;
    for (index_t n = 0; n < count; n++) {
        int comp = (n+1 == count) ? -1 : compare(def, arr[0][n], arr[0][n+1]) > 0;
        if ((n == bin_start) && (n+1 < count)) {
            dir = comp;
        }
        else if (dir != comp) {
            if (dir == 1) {
                for (index_t k = bin_start; k <= n; k++) {
                    index_t at = bin_start + n - k;
                    for (int p = 0; p < input_count; p++) {
                        space[p][at] = arr[p][k];
                    }
                }
            }
            bin_start = n+1;
            bin_count++;
            offsets[bin_count] = bin_start;
        }
    }

    object** values[input_count][2];
    for (int p = 0; p < input_count; p++) {
        values[p][0] = space[p];
        values[p][1] = arr[p];
    }
    int source_index = 0;

    while (bin_count > 1) {
        int target_index = (source_index + 1) % 2;
        object** source[input_count];
        object** target[input_count];
        for (int p = 0; p < input_count; p++) {
            source[p] = values[p][source_index];
            target[p] = values[p][target_index];
        }
        char odd = (bin_count % 2);
        index_t merges = bin_count >> 1;

        index_t skip_bin = bin_count;
        if (odd) {
            index_t largest = 0;
            for (index_t n = 0; n < bin_count; n += 2) {
                index_t count = offsets[n+1] - offsets[n];
                if (count > largest) {
                    largest = count;
                    skip_bin = n;
                }
            }
        }
        
        for (index_t bin = 0; bin < bin_count-1; bin++) {
            index_t n = (bin >> 1) + 1;
            if (bin == skip_bin) {
                index_t at = offsets[bin];
                index_t end = offsets[bin+1];
                index_t count = end - at;
                for (int p = 0; p < input_count; p++) {
                    memcpy(target[p]+at, source[p]+at, count * sizeof(object*));
                }
                offsets[n] = end;
            }
            else if ((bin % 2) == (bin > skip_bin)) {
                index_t next = offsets[bin];
                index_t at[2] = {offsets[bin], offsets[bin+1]};
                index_t end[2] = {offsets[bin+1], offsets[bin+2]};
                while (at[0] < end[0] && at[1] < end[1]) {
                    int comp = compare(def, source[0][at[0]], source[0][at[1]]);
                    int idx = comp > 0;
                    for (int p = 0; p < input_count; p++) {
                        target[p][next] = source[p][at[idx]];
                    }
                    at[idx]++;
                    next++;
                }
                for (int k = 0; k < 2; k++) {
                    index_t count = end[k] - at[k];
                    for (int p = 0; p < input_count; p++) {
                        memcpy(target[p]+next, source[p]+at[k], count * sizeof(object*));
                    }
                }
                offsets[n+(bin % 2)] = offsets[bin+2];
            }
        }

        bin_count = merges + odd;
        source_index = target_index;
    }

    if (source_index == 0) {
        for (int p = 0; p < input_count; p++) {
            memcpy(arr[p], values[p][0], count * sizeof(object*));
        }
    }
}

void merge_sort(def* def, index_t count, merge_sort_input* input, index_t* offsets) {
    merge_sort_multiple(def, count, 1, &input, offsets);
}
