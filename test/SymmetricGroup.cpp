/*
    Author: Ryan Patrick
    Timestamp: 25-Dec-2026
    Purpose: Tests for routines for core algorithms dealing with the symmetric group.
 */

#include "Sym_symmetric_group.hpp"
#include <gtest/gtest.h>

TEST(CountDisjointCycles, DoubleSwap)
{
    const Sym::Permutation doubleSwap{ 2, 1, 4, 3 }; // Cycle notation: (1 2)(3 4)
    const Sym::DisjointCycleCounts expectedCounts = { { 2, 2 } };

    const Sym::DisjointCycleCounts counts = Sym::CountDisjointCycles(doubleSwap);

    EXPECT_EQ(expectedCounts, counts);
}