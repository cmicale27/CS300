## CS 300: Data Structures and Algorithms Reflection

### What was the problem you were solving?
The goal was to build an advising tool for ABCU's Computer Science program that loads course data from a CSV file, validates prerequisites, prints the catalog in alphanumeric order, and supports fast lookups of course details and prerequisites.

### How did you approach the problem?
In Project One, I drafted pseudocode for a Vector, Hash Table, and Binary Search Tree and compared their Big O runtime and memory trade-offs before coding. For Project Two, I implemented a separate-chaining C++ `HashTable` (`DEFAULT_SIZE = 179`) with modulo hashing, `Insert`, `Search`, `PrintAll`, and a three-case `Remove` method alongside CSV parsing. Understanding these trade-offs helped me match the data structure to the program's exact lookup and storage needs.

### How did you overcome roadblocks?
I ran into pointer edge cases, CSV parsing issues, and a `displayBid` forward-declaration compiler error. Tracing the head, middle, and tail cases of `Remove` (and two-child deletion in the BST lab) on paper, checking function declarations line by line, and testing against valid and missing records helped me resolve each bug systematically.

### How has this expanded your approach to software design?
I now think through scalability and runtime/memory costs before writing code. Instead of just getting a program to work, I identify the most frequent operations first and select the data model that handles them efficiently.

### How has this evolved how you write maintainable, readable, and adaptable code?
Translating pseudocode into a structured C++ class made me more deliberate about modularity. I keep logic in focused helper methods (`loadCourses`, `Insert`, `Search`, `Remove`, `PrintAll`), clean up memory with a destructor, validate file inputs, and write clear comments so the code is easy to read, debug, or update later.
