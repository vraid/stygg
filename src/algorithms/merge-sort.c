#include "merge-sort.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "logic/ordering.h"

#include <string.h>

void merge_sort(def* def, index_t count, object** arr, object** space, index_t* offsets) {
    if (count <= 1) {
        return;
    }
    memcpy(space, arr, count * sizeof(object*));
    offsets[0] = 0;
    index_t bin_start = 0;
    index_t bin_count = 0;
    char dir = 0;
    for (index_t n = 0; n < count; n++) {
        int comp = (n+1 == count) ? -1 : compare(def, arr[n], arr[n+1]) > 0;
        if ((n == bin_start) && (n+1 < count)) {
            dir = comp;
        }
        else if (dir != comp) {
            if (dir == 1) {
                for (index_t k = bin_start; k <= n; k++) {
                    index_t at = bin_start + n - k;
                    space[at] = arr[k];
                }
            }
            bin_start = n+1;
            bin_count++;
            offsets[bin_count] = bin_start;
        }
    }

    object** values[2] = {space, arr};
    int source_index = 0;

    while (bin_count > 1) {
        int target_index = (source_index + 1) % 2;
        object** source = values[source_index];
        object** target = values[target_index];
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
                memcpy(target+at, source+at, count * sizeof(object*));
                offsets[n] = end;
            }
            else if ((bin % 2) == (bin > skip_bin)) {
                index_t next = offsets[bin];
                index_t at[2] = {offsets[bin], offsets[bin+1]};
                index_t end[2] = {offsets[bin+1], offsets[bin+2]};
                while (at[0] < end[0] && at[1] < end[1]) {
                    int comp = compare(def, source[at[0]], source[at[1]]);
                    int idx = comp > 0;
                    target[next] = source[at[idx]];
                    at[idx]++;
                    next++;
                }
                for (int k = 0; k < 2; k++) {
                    index_t count = end[k] - at[k];
                    memcpy(target+next, source+at[k], count * sizeof(object*));
                }
                offsets[n+(bin % 2)] = offsets[bin+2];
            }
        }

        bin_count = merges + odd;
        source_index = target_index;
    }

    if (source_index == 0) {
        memcpy(arr, values[0], count * sizeof(object*));
    }
}
