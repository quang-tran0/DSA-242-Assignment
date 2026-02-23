# DSA1-242 Short Manual

## 1) Build and run
- Quick way:
  - `./run.sh`
- Manual build:
  - `g++ -g -I include -I src -std=c++17 src/main.cpp -o main`
  - `./main`

## 2) How to use the program
After running `./main`, you will see 3 groups:
1. `DLinkedList Tests`
2. `XArrayList Tests`
3. `Inventory Tests`

Choose a group number, then choose a test number.
- Enter `0` to go back (or exit from main menu).

## 3) Test output format
Each test prints:
- `Input:` test data and operations used
- `[PASS]` / `[FAIL]` for each check
- `Output:` expected final result summary

This helps you compare expected behavior with actual behavior quickly.

## 4) Menu map
### DLinkedList
1. List<int> basic operations
2. Point* WITH custom equals
3. Point* WITHOUT custom equals
4. Point value type indexOf
5. Point* custom comparator
6. get(index) returns reference + modify

### XArrayList
1. Basic int operations
2. Point value print
3. Point exact indexOf test
4. Point* WITH equals
5. removeItem(Point*)

### Inventory
1. List1D<int> basic
2. List2D<int> matrix
3. Build full inventory
4. Add product
5. Query simple
6. Remove duplicates
7. Complex query

## 5) Notes
- If an input is invalid in menu, program asks again.
- Pointer-based tests use cleanup functions to avoid memory leaks.
- Rebuild after editing headers or test files.
