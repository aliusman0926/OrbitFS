# OrbitFS

A C++ prototype for an IPFS-inspired distributed file system using a Ring Distributed Hash Table (DHT).

## About

This project is a C++ implementation of a system that emulates key functionalities of the InterPlanetary File System (IPFS) and a specialized Ring Distributed Hash Table (DHT). The system is designed to manage geo-distributed data across multiple simulated "machines" on a network. It uses a combination of data structures, including a circular linked list to represent the network of machines, B-trees for file indexing, and routing tables to enable efficient data retrieval. The core challenge addressed is the efficient storage and retrieval of data in a circular identifier space.

## Features

* **Ring DHT:** The system's network topology is a circular singly linked list where each node represents a machine.
* **Machine Management:** Supports the addition and deletion of machines, with automatic redistribution of files and updates to routing tables.
* **File Hashing:** Files are hashed using the SHA-1 algorithm. The system extracts the last N bits of the 160-bit SHA-1 hash to handle compiler limitations and then performs a modulo operation to determine the final hash value.
* **Efficient Searching:** A routing table, implemented as a doubly linked list, is used to search for files with a time complexity of O(log(n))[cite: 15, 55]. The routing table pointers are determined by the formula $FT_p[i] = succ(p + 2^{i-1})$.
* **Data Storage:** Each machine contains a B-tree that stores the location (path) of files and their corresponding hash values. The B-tree is organized based on these hashes.
* **File Operations:** The system provides functionality to add and delete files. When a file is added, it is first hashed, then the routing table is used to find the correct machine to store it. A copy of the file is then created in the machine's folder, and its path and hash are stored in the B-tree. File deletion follows a similar search process.
* **Helper Structures:** A queue, implemented using a doubly linked list, is used as a helper structure for machine addition and deletion to facilitate file redistribution.

## Getting Started

### Prerequisites

* A C++ compiler that supports C++XX.
* The system requires a header file for the SHA-1 algorithm, which was sourced from GitHub.

### How to Run

1.  Clone the repository:
    ```bash
    git clone [https://github.com/](https://github.com/)[Your-Username]/[Your-Repo-Name].git
    ```
2.  Compile the C++ code.
3.  Run the executable.

Upon starting, the program will guide you through the initial setup, including:
* Specifying the number of bits for the Identifier Space.
* Setting the order of the B-trees.
* Adding the initial number of machines.

After the initial setup, you will be presented with the main menu to interact with the system:
* Add a new machine 
* Delete an existing machine
* Print Routing Table of any machine 
* Add a file to system 
* Delete a file from system 
* Print B-Tree of any machine 
* Exit 
