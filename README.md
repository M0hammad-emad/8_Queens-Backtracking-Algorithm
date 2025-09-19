# Eight Queens Problem - Backtracking (C++)

This project provides a C++ implementation of the classic **8-Queens problem** using **backtracking** with a **custom stack data structure**.  

The **8-Queens problem** is a well-known puzzle in computer science and mathematics:  
> Place 8 queens on an 8×8 chessboard in such a way that no two queens threaten each other.  
This means no two queens can share the same row, column, or diagonal.

---

## 📖 Project Description

Instead of using recursion (the usual way to implement backtracking), this project simulates the backtracking process manually using a stack. Each state of the chessboard is stored as a `Cnode`, and these states are pushed and popped from the stack as the algorithm explores possible queen placements.

This approach helps in:
- Understanding how **backtracking** works step by step.  
- Learning how to implement **stacks and linked nodes** in C++.  
- Practicing **pointer management** and **dynamic memory allocation**.

---

## 🧩 How the Algorithm Works

1. **Initial State**: Start with an empty 8×8 chessboard.  
2. **Placing Queens**: For each row, try placing a queen in every column.  
3. **Validation**: After each placement, check:
   - No queen exists in the same column.  
   - No queen exists on either diagonal.  
4. **Backtracking**:
   - If the placement is valid, save the state (`push` onto the stack).  
   - If invalid, discard that branch and try another column.  
5. **Solution Found**: If 8 queens are placed successfully, display the board.  
6. **Continue**: Pop from the stack and keep exploring until all solutions are found.  