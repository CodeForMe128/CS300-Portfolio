# CS300-Portfolio

**What was the problem you were solving in the projects for this course?**  
I created a C++ command line based advisor for ABCU Computer Sci Department which uses course information loaded from a CSV file and displays the complete list of courses alphabetically, and finds individual course titles and prerequisites.

**How did you approach the problem? Consider why data structures are important to understand.**  
For Project One, I analyzed a vector, hash table, and binary search tree based on their time and space complexity before starting to write any code. Learning about how each data structure stores and retrieves info allowed me to conclude that BST would be the most appropriate choice since it utilizes O(n) space, has O(log n) lookup operations, and prints the catalog alphabetically.

**How did you overcome any roadblocks you encountered while going through the activities or project?**  
Most roadblocks were faced while dealing with special cases of file and user input – Windows-style newlines, CSV commas at end of line, case sensitivity and invalid choices in menu. Each obstacle was overcome using additional helper methods to deal with special cases, followed by testing in terminal.

**How has your work on this project expanded your approach to designing software and developing programs?**  
Assessment of time and space complexity, as well as writing pseudocode, helped to simplify the process of implementing the code in C++. It was more productive to choose the correct data structure from the beginning rather than fix performance problems afterwards.

**How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?**  
Creating an app on my own without any parser libraries forced me to split the parsing, BST operations, loading files, and menu operations into functions that are specific with their purpose. Also, I employed appropriate function names, short descriptions, and even implemented memory management through clear() and destructor.
