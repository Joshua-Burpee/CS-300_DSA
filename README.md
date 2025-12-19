# CS-300_DSA
Data Structures and Algorithms: Analysis and Design

* What was the problem you were solving in the projects for this course?

In this course, the primary focus was learning different data structure (e.g. Vector, Hash Table, Binary Search Tree, etc.) algorithms and their implementation. The pros and cons for each structure were also highlighted with a significant emphasis on efficiency by conducting runtime analysis. In particular, Project 1 focused on pseudocode for a college course-management system, where each data structure was used to facilitate storing the appropriate data. A runtime analysis was also performed for each structure and concluded with a determination of the appropriate data structure to handle the college's end goal. Project 2 was the culmination of the work for Project 1; it combined the pseudocode and choice of data structure from Project 1, to form functional code.

* How did you approach the problem? Consider why data structures are important to understand.

To handle the problem of determining which data structure was most suitable to handle the college's end goal, I thought from the perspective of an administrator working in the registrar's office. Ultimately, I decided that the vector data structure would be more than capable to handle data storage/access for the following reasons: 

   1. It requires less memory overhead, so hardware resources can be allocated to more critical operations. 
   2. The setup and implementation are relatively simple and quick, as the other data structures require prior knowledge about the data contained within the CSV file; hash       tables require a sufficient number of buckets and BSTs require unsorted data for proper distribution within the structures.                         
   3. The worst-case runtime requirement for building the vector data structure is O(n), regardless of the order or size of the incoming data from the CSV.

* How did you overcome any roadblocks you encountered while going through the activities or project?

The most memorable roadblocks encountered with the activities/projects were the setup and implementation of recursive functions such as the one used for binary search and inserting a new node into a binary search tree. I primarily overcame these roadblocks by drawing a diagram and traversing each node or element to visualize the recursive process.
  
* How has your work on this project expanded your approach to designing software and developing programs? 

The projects within this course have changed my perspective on data structures. From this point forward, I will be more critical of my selection for a data structure for a particular use case, with a heavy emphasis being placed on the efficiency of structures in that context.

* How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

For code readability, I ensured appropriate, concise commenting was used to capture the functionality of each line/block of code where necessary. This has evolved slightly, to the extent that comments use less words to convey what is necessary. For adaptability, more emphasis is now placed on scaling efficiency, especially within the context of data structures. A program that is designed for a use case involving minimal insert/remove operations will most likely scale well using only a vector data structure; whereas, a program requiring frequent insert/remove operations would benefit more from using a hash table or binary search tree data structure to adapt to scaling. 
