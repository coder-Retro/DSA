# 🧮 Building a Fenwick Tree (Binary Indexed Tree)

> **"A Fenwick Tree (Binary Indexed Tree) stores partial sums of an array so that both point updates and prefix-sum queries run in O(log n)."**

Imagine an array of numbers that keeps changing, and you keep being asked for the sum of some segment of it. Both obvious solutions are lopsided:

- A **plain array** updates in O(1), but every range sum costs O(n).
- A **prefix-sum array** answers a range sum in O(1), but every update costs O(n).

A Fenwick tree sits between the two. It is not made of nodes and pointers. It is a single array in which every slot stores the sum of a small **chunk** of the original array, and the chunk sizes are chosen so that updates and queries each touch only O(log n) slots.

---

# 📖 Prerequisites

Before studying this implementation, you should understand:

- Arrays / Vectors
- Prefix Sums
- Binary numbers
- Bitwise operators (`&`) and two's complement (`-i`)
- Time Complexity (Big-O)

---

# 🎯 Learning Objectives

After completing this chapter, you should be able to:

- Explain why a Fenwick tree stores chunk sums instead of the original values.
- Find the lowest set bit of a number with `i & -i`.
- Work out by hand which slots a query or an update touches.
- Answer prefix-sum and range-sum queries in O(log n).
- Apply a point update in O(log n).
- Convert an "assign" update into an "add the difference" update.

---

# 📂 Directory Structure

```text
FenwickTree/
├── main.cpp
├── README.md
└── tree.h
```

---

# 🌱 The Core Idea

The tree is a second array, `arr`, numbered from **1**. Slot `i` stores the sum of a chunk of the original array that **ends at position `i`** and has length `lowbit(i)`, the value of the lowest 1-bit of `i`.

```text
i   binary   lowbit   arr[i] covers
1   0001     1        position 1
2   0010     2        positions 1-2
3   0011     1        position 3
4   0100     4        positions 1-4
5   0101     1        position 5
6   0110     2        positions 5-6
7   0111     1        position 7
8   1000     8        positions 1-8
```

Slots whose index is a power of two (1, 2, 4, 8, ...) hold long chunks that start at position 1. Odd slots hold just a single element. This split is what lets the chunks fit together with no gaps and no overlaps.

---

# 🔢 The Lowest Set Bit

Everything in a Fenwick tree runs on one expression:

```cpp
i & -i   // the value of the lowest 1-bit of i
```

In two's complement, `-i` flips every bit of `i` and adds 1, so only the lowest 1-bit survives the `&`.

```text
i = 6 = 110
-i    = ...1010
i & -i = 010 = 2
```

You can then subtract that value from `i` to move **down** to the previous chunk, or add it to move **up** to a bigger chunk that contains `i`.

---

# 🏗️ Internal Representation

```cpp
class Fenwick {
    int n;                       // size of arr (number of elements + 1)
    std::vector<long long> arr;  // arr[0] is unused, arr[i] = sum of the chunk ending at i
};
```

There are no node structs. The tree is **implicit**: the parent of slot `i` is `i + lowbit(i)`. For eight elements it looks like this:

```text
            8
         /  |  \
        4   6   7
       / \  |
      2   3 5
      |
      1
```

An update walks from a slot up to the root along this tree. For example, an update at position 1 touches `1 → 2 → 4 → 8`.

---

# 📚 Example Tree

For the array `{1, 2, 3, 4, 5}`:

| i | covers | arr[i] |
| - | ------ | :----: |
| 1 | 1 | 1 |
| 2 | 1-2 | 3 |
| 3 | 3 | 3 |
| 4 | 1-4 | 10 |
| 5 | 5 | 5 |

```text
index: 0  1  2  3   4   5
arr:   -  1  3  3  10   5
```

---

# 🔍 Query (Prefix Sum)

To get the sum of positions `1..i`: use `arr[i]`, **remove** the lowest 1-bit of `i` to jump to the previous chunk, and repeat until `i` reaches 0.

```text
query(5):  5 = 101 → arr[5] = 5   → 5 - 1 = 4
           4 = 100 → arr[4] = 10  → 4 - 4 = 0   stop
           5 + 10 = 15

query(3):  3 = 011 → arr[3] = 3   → 3 - 1 = 2
           2 = 010 → arr[2] = 3   → 2 - 2 = 0   stop
           3 + 3 = 6
```

A query takes as many steps as `i` has set bits, so at most about log₂ n.

### Range Sum

A sum over `l..r` is the difference of two prefixes:

```text
range(l, r) = query(r) - query(l - 1)

range(2, 4) = query(4) - query(1) = 10 - 1 = 9      (2 + 3 + 4)
```

`query(0)` is safe and returns 0, so `range(1, r)` needs no special case.

---

# ✏️ Add (Point Update)

To change position `i`, every slot whose chunk **contains** `i` must change. Change `arr[i]`, then **add** the lowest 1-bit to jump to the next bigger chunk that contains it, and repeat until you pass `n`.

```text
add(3, 7) on the example tree:

3 = 011 → arr[3] += 7 → 3 + 1 = 4
4 = 100 → arr[4] += 7 → 4 + 4 = 8   past the end, stop
```

```text
before: arr = [-, 1, 3,  3, 10, 5]
after:  arr = [-, 1, 3, 10, 17, 5]
```

### `add` adds, it does not assign

`add(i, delta)` means `a[i] += delta`. A slot like `arr[4]` has no way to know the new value of one position inside its chunk, but it can always apply the same difference. To **assign** a new value, keep a copy of the original array and add the difference:

```cpp
fw.add(i, newVal - nums[i]);
nums[i] = newVal;
```

---

# 🔨 Building the Tree

The constructor creates a zero-filled array of size `n + 1` and calls `add(i, nums[i - 1])` for each element.

```text
Fenwick fw({1, 2, 3, 4, 5});
```

This costs n updates of O(log n) each, so **O(n log n)**. (An O(n) build exists, see the exercises.)

---

# 🧩 Operations

All positions are **1-indexed**.

| Operation          | Meaning                    | Time       |
| ------------------ | -------------------------- | :--------: |
| `Fenwick(nums)`    | Build from a `vector<int>` | O(n log n) |
| `add(i, delta)`    | `a[i] += delta`            | O(log n)   |
| `query(i)`         | Sum of `a[1..i]`           | O(log n)   |
| `range(l, r)`      | Sum of `a[l..r]`           | O(log n)   |

---

# ⚡ Complexity Analysis

| Structure        | Point Update | Range Sum | Space |
| ---------------- | :----------: | :-------: | :---: |
| Plain array      | O(1)         | O(n)      | O(n)  |
| Prefix-sum array | O(n)         | O(1)      | O(n)  |
| **Fenwick tree** | **O(log n)** | **O(log n)** | **O(n)** |

The Fenwick tree needs only one extra array, no pointers, and very little code.

### Fenwick Tree vs Segment Tree

A Fenwick tree is shorter and has a smaller constant factor, but it relies on the operation being **invertible**: subtraction undoes addition, which is why `query(r) - query(l - 1)` works for sums. It cannot answer range minimum or maximum directly. A segment tree handles those and range updates, at the cost of more code and memory.

---

# 🌍 Real-World Applications

Fenwick trees are used in:

- Cumulative frequency tables (the original use, in data compression)
- Leaderboards and rank counting
- Counting inversions in an array
- Order statistics (k-th smallest element) over a frequency table
- Range-sum queries with updates in competitive programming and analytics

---

# ⚠️ Common Implementation Mistakes

When implementing a Fenwick tree, beginners often:

- **Use 0-based indexing.** Index 0 breaks the update loop: `0 & -0` is 0, so `i` never moves and `add(0, x)` never terminates.
- **Size the array as `n` instead of `n + 1`.** Slot 0 is unused, so the last element has nowhere to live.
- **Get the loop bound off by one**, for example looping to `nums.size() - 1` in the constructor and silently skipping the last element.
- **Walk in the wrong direction.** Updates go **up** (`i += i & -i`), queries go **down** (`i -= i & -i`).
- **Confuse `add` with assign.** The second argument is a delta, not the new value.
- **Overflow.** Store sums in `long long`. Note that `add` here takes an `int` delta.
- **Pass an invalid index.** There are no bounds checks: `query(n + 1)` reads past the end, `range(0, r)` calls `query(-1)`, and `range(l, r)` with `l > r` returns a meaningless value.
- **Forget to shift** between 0-based inputs (such as LeetCode's) and the 1-based tree.

Always test:

- A single-element array
- An array whose size is a power of two
- Negative values
- Sums larger than `INT_MAX`
- Every prefix and range compared against a brute-force sum after each update

---

# 🎯 Suggested Exercises

After completing this implementation, try adding:

- An **O(n) build**: copy the values, then push each slot's value into its parent `i + (i & -i)`
- `const` on `query` and `range`, and bounds checks that throw on invalid indices
- `size()` and `empty()`
- A `long long` delta
- Range update with point query (a Fenwick tree over the difference array)
- k-th smallest element by binary descent over a frequency tree
- A 2D Fenwick tree
- A templated version for other invertible operations such as XOR

Practice problems:

- LeetCode 307: Range Sum Query - Mutable
- LeetCode 315: Count of Smaller Numbers After Self
- Counting inversions

---

# 📝 Key Takeaways

- A Fenwick tree is an implicit tree stored in a single array, with index arithmetic instead of pointers.
- Slot `i` stores the sum of the chunk of length `i & -i` that ends at position `i`.
- Queries move down by removing the lowest set bit, and updates move up by adding it.
- Point updates and prefix or range sums both take O(log n).
- `add` applies a delta. Assigning a value means adding the difference.
- Indices are 1-based, and index 0 must never be passed to `add`.

---

# 🔗 Related Implementations

⬅️ **[Binary Tree](../README.md)**: The chapter this structure belongs to.

➡️ **[Binary Search Tree](../BST/)**: A tree built on an ordering property.

➡️ **[AVL Tree](../AVL/)**: A self-balancing binary search tree.

🏠 Back to: **Data Structure Implementations**

🏠 Repository Home
