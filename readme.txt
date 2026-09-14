# C++ MAX Priority Queue
Implementation of a MAX Priority Queue utilizing a Binary Heap and an alternative underlying structure.

## Core Operations
* `insert(e, p)`: Adds element with specific priority.
* `extract-max()`, `peek()`: Retrieves highest priority element.
* `modify-key(e, p)`: Handles dynamic priority updates (increase/decrease key).

## Analysis
Includes performance testing for elements with randomly generated priorities, evaluating FIFO fallback strategies for equal priorities.

##Build
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
./projekt
