# Kitty's Calculations on a Tree

## Overview

This repository contains an optimized **C++17** solution for the HackerRank problem **Kitty's Calculations on a Tree**.

The problem requires answering multiple queries on a tree. Each query provides a subset of vertices, and for every unordered pair of selected vertices, we must compute:

[
u \times v \times \text{distance}(u,v)
]

The final answer for each query is printed modulo **10⁹ + 7**.

A brute-force approach computes the distance for every pair of selected vertices, resulting in **O(K²)** complexity per query, which is far too slow for the given constraints.

This implementation uses several advanced tree algorithms to reduce the complexity to approximately **O(K log N)** per query.

---

## Problem Link

**HackerRank:** Kitty's Calculations on a Tree

---

## Problem Statement

Given:

* An undirected tree containing **N** vertices.
* **Q** independent queries.
* Each query contains a subset of vertices.

For every query, calculate:

[
\sum_{i<j} u_i \times u_j \times distance(u_i,u_j)
]

where only vertices belonging to the current query are considered.

Since the result can be very large, output the answer modulo:

```
1,000,000,007
```

---

# Approach

Instead of considering every possible pair of queried nodes, the solution transforms the original tree into a much smaller **Virtual Tree** containing only the nodes that actually affect the answer.

This dramatically reduces the amount of work performed for each query.

The overall workflow is divided into two stages:

1. Preprocessing (performed once)
2. Query Processing (performed for every query)

---

# Preprocessing

## 1. Breadth First Search (BFS)

A BFS is performed from node **1** to compute:

* Parent of every node
* Depth of every node

These values are required for Binary Lifting and distance calculations.

Time Complexity:

```
O(N)
```

---

## 2. Euler Tour

An Euler Tour assigns every node:

* Entry time (tin)
* Exit time (tout)

These timestamps allow ancestor checks in constant time.

Instead of recursion, this implementation performs the Euler Tour iteratively using a stack, avoiding recursion depth limitations.

Time Complexity:

```
O(N)
```

---

## 3. Binary Lifting

Binary Lifting preprocesses every node's 2^k-th ancestor.

This allows Lowest Common Ancestor (LCA) queries in logarithmic time.

Time Complexity:

```
O(N log N)
```

LCA Query:

```
O(log N)
```

---

# Query Processing

Each query is processed independently.

---

## Step 1: Read Query Nodes

Store all queried nodes.

Also compute:

* Total sum of node values
* Mark queried nodes

---

## Step 2: Sort by Euler Order

The queried vertices are sorted using their Euler Tour entry times.

Sorting ensures that consecutive nodes have useful LCA relationships.

Complexity:

```
O(K log K)
```

where **K** is the number of queried nodes.

---

## Step 3: Insert Required LCAs

The Lowest Common Ancestor of every consecutive pair is inserted.

This guarantees that the resulting Virtual Tree preserves the connectivity required for computing distances.

---

## Step 4: Remove Duplicates

After inserting LCAs:

* Sort again
* Remove duplicate vertices

The Virtual Tree now contains only the essential vertices.

---

## Step 5: Build the Virtual Tree

Using a stack and ancestor relationships, construct the Virtual Tree.

The Virtual Tree contains only:

* Queried vertices
* Required LCAs

instead of all **N** vertices.

This is the main optimization of the solution.

Construction Complexity:

```
O(K)
```

---

## Step 6: Iterative DFS

Instead of recursive DFS, an iterative traversal is performed.

The traversal records nodes in visitation order.

Later, this order is processed in reverse to simulate post-order traversal.

Benefits:

* No recursion limit
* Lower stack usage
* Faster execution

---

## Step 7: Compute Contributions

Every Virtual Tree edge contributes independently.

For each edge:

* Compute subtree sum
* Compute remaining sum
* Multiply by edge length

Contribution:

```
edgeLength × subtreeSum × remainingSum
```

Each edge is processed exactly once.

Complexity:

```
O(K)
```

---

# Why Virtual Tree?

Suppose:

```
Original Tree

1
├──2
│  ├──4
│  └──5
└──3
   ├──6
   └──7
```

Query:

```
{4,5,7}
```

Instead of traversing all seven vertices, the algorithm builds:

```
      1
     / \
    2   7
   / \
  4   5
```

Only the vertices relevant to the query remain.

The Virtual Tree is significantly smaller than the original tree, making query processing much faster.

---

# Data Structures Used

* Adjacency List
* Queue
* Stack
* Binary Lifting Table
* Euler Tour Arrays
* Parent Array
* Depth Array
* Virtual Tree
* Subtree Sum Array
* Boolean Marker Arrays
* Auxiliary Buffers

---

# Optimizations

This implementation includes several performance optimizations:

* Fast I/O (`ios::sync_with_stdio(false)`)
* Iterative DFS instead of recursion
* Reused global buffers to minimize memory allocations
* Query-specific cleanup instead of clearing entire arrays
* Stack-based Virtual Tree construction
* Efficient ancestor checking using Euler Tour timestamps
* Binary Lifting for logarithmic LCA computation

These optimizations make the solution suitable for the largest HackerRank test cases.

---

# Complexity Analysis

## Preprocessing

| Operation      | Time Complexity |
| -------------- | --------------- |
| BFS            | O(N)            |
| Euler Tour     | O(N)            |
| Binary Lifting | O(N log N)      |

---

## Per Query

| Operation                | Time Complexity |
| ------------------------ | --------------- |
| Sort Query Nodes         | O(K log K)      |
| Insert LCAs              | O(K log N)      |
| Remove Duplicates        | O(K log K)      |
| Build Virtual Tree       | O(K)            |
| DFS on Virtual Tree      | O(K)            |
| Contribution Calculation | O(K)            |

Overall:

```
O(K log N)
```

---

# Memory Complexity

| Structure            | Complexity |
| -------------------- | ---------- |
| Original Tree        | O(N)       |
| Binary Lifting Table | O(N log N) |
| Euler Tour Arrays    | O(N)       |
| Virtual Tree         | O(K)       |
| Auxiliary Arrays     | O(N)       |

---

# Algorithms Used

* Breadth-First Search (BFS)
* Euler Tour Technique
* Binary Lifting
* Lowest Common Ancestor (LCA)
* Virtual Tree Construction
* Stack-based DFS
* Dynamic Programming on Trees
* Graph Traversal
* Efficient Query Processing

---

# Language

* **C++17**

---

# Key Learning Outcomes

This project demonstrates practical implementation of:

* Binary Lifting for fast ancestor queries.
* Euler Tour for ancestor checking.
* Virtual Trees for query optimization.
* Efficient Lowest Common Ancestor computation.
* Iterative graph traversal techniques.
* Memory optimization for competitive programming.
* Processing complex tree queries within strict time limits.

---

# Repository Structure

```
.
├── solution.cpp
└── README.md
```

---

## Result

This solution successfully solves **Kitty's Calculations on a Tree** by combining **Euler Tour**, **Binary Lifting**, **Lowest Common Ancestor**, and **Virtual Tree Construction**, reducing the query complexity from **O(K²)** to approximately **O(K log N)** while remaining efficient enough for competitive programming constraints.
