#ifndef ATHENA_SEGMENTED_LIST_H
#define ATHENA_SEGMENTED_LIST_H

#include <bit>
#include <memory>

#include "ints.h"

/**
 * Simplified implementation of Zig's SegmentedList container,
 * with a reduced interface. This is similar to a vector but allocates
 * new memory blocks separately to maintain pointer stability.
 *
 * Like a vector or ArrayList, it supports dynamic resizing and constant
 * time lookup by index.
 */
template <typename T>
class SegmentedList {
    constexpr static usize get_echelon(const usize index) {
        return __builtin_ctz(std::bit_floor(index + 1));
    }

    static constexpr size_t num_echelons = 31;
    std::unique_ptr<T>      echelons[num_echelons];
};

#endif /* ATHENA_SEGMENTED_LIST_H */
