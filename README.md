# CS300-Analysis-Design-Week-8-
Week 8 Journal

# CS 300 — Data Structures and Algorithms Portfolio

**Eric Shadwick | SNHU | April 2026**

---

## Portfolio Artifacts

- **Project One:** Runtime and memory analysis comparing Vector, Hash Table, and Binary Search Tree implementations for the ABCU course advising system
- **Project Two:** Working C++ implementation (`ProjectTwo.cpp`) that loads course data into a BST and prints all courses in alphanumeric order via in-order traversal

---

## Reflection

The core problem in both projects was designing a backend for a course advising system that could do two things well: print a complete, sorted list of all CS courses and look up any individual course with its prerequisites quickly. That sounds simple, but the real challenge was choosing the right data structure to satisfy both requirements without forcing trade-offs that would hurt one at the expense of the other.

Understanding data structures was central to solving this correctly. A vector works fine for small datasets but requires an explicit sort before every sorted print, and its search is a linear scan — neither is acceptable as course catalogs scale. A hash table offers excellent average-case lookup but has no concept of order, so producing a sorted list means collecting everything into a temporary structure and sorting it anyway, which defeats the purpose. The Binary Search Tree ended up being the right choice because its in-order traversal inherently produces alphanumeric output in O(n) with no separate sort step, and its average O(log n) search handles individual course lookups efficiently. The runtime analysis in Project One formalized what the pseudocode milestones had already made intuitive — that the BST's architecture naturally aligns with both requirements simultaneously.

The main roadblock I hit was getting the two-pass file loading strategy right. Pass one collects all valid course numbers into a set, and pass two uses that set to validate prerequisites before inserting any course into the tree. The logic itself wasn't complicated, but handling edge cases — trailing commas producing empty tokens, Windows-style `\r\n` line endings, and prerequisites referencing course numbers that don't exist in the file — required careful attention during both the pseudocode and C++ phases. Working through those cases systematically, rather than assuming clean input, is what made the final implementation robust.

This project expanded how I think about design decisions upstream of writing any code. In my professional background in healthcare IT, I've always cared about whether a system performs correctly under operational conditions — whether a clinical system handles a 3 AM edge case the same way it handles a Monday morning workflow. Working through the Big O comparisons here gave me a more formal vocabulary for what I was already doing intuitively: reasoning about how a design choice plays out not at one data point, but across n. That framing translates directly into how I approach schema design, API response structure, and data pipeline architecture in real systems.

For maintainability and readability, this project reinforced the value of writing code that communicates intent clearly. The `insertCourse`, `printCourses`, `searchCourse`, and `destroyTree` functions each do exactly one thing and are named to say what that thing is. The two-pass loading logic is commented to explain *why* two passes are needed, not just *what* each pass does. The result is code that a teammate — or a future version of me reviewing a portfolio — can understand without reverse-engineering it from scratch. That principle applies equally whether the next language is C++, Python, or TypeScript.
