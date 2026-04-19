//============================================================================
// ProjectTwo.cpp
// ABCU Advising Assistance Program
//
// Author: Eric Shadwick
// Course: CS 300 - Data Structures and Algorithms
// Institution: Southern New Hampshire University
//
// Description:
//   Reads course data from a CSV file into a Binary Search Tree (BST).
//   Supports printing all courses in alphanumeric order (in-order traversal)
//   and looking up individual courses with their prerequisites.
//
// Menu Options:
//   1. Load Data Structure  - prompts for file name, loads courses into BST
//   2. Print Course List    - prints all courses alphanumerically
//   3. Print Course         - searches for and prints one course + prereqs
//   9. Exit
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

//============================================================================
// Data Structures
//============================================================================

// Course struct: holds all data parsed from one line of the input file
struct Course {
    string courseNumber;              // e.g. CSCI300
    string title;                     // e.g. Introduction to Algorithms
    vector<string> prerequisites;     // list of prerequisite course numbers (may be empty)
};

// BST Node: wraps one Course and holds left/right child pointers
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Constructor
    Node(Course c) {
        course = c;
        left = nullptr;
        right = nullptr;
    }
};

//============================================================================
// Helper: trim whitespace and carriage returns from both ends of a string
//============================================================================
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

//============================================================================
// Helper: convert string to uppercase for case-insensitive comparison
//============================================================================
string toUpper(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

//============================================================================
// BST: insertCourse
//   Iteratively traverses the BST to find the correct insertion point.
//   Courses are ordered lexicographically by courseNumber.
//   Duplicate course numbers are skipped with a warning.
//============================================================================
void insertCourse(Node*& root, Course course) {
    Node* newNode = new Node(course);

    // Empty tree - new node becomes root
    if (root == nullptr) {
        root = newNode;
        return;
    }

    Node* current = root;
    while (true) {
        if (course.courseNumber < current->course.courseNumber) {
            // Go left
            if (current->left == nullptr) {
                current->left = newNode;
                return;
            }
            current = current->left;

        } else if (course.courseNumber > current->course.courseNumber) {
            // Go right
            if (current->right == nullptr) {
                current->right = newNode;
                return;
            }
            current = current->right;

        } else {
            // Duplicate course number - skip
            cout << "Warning: Duplicate course '" << course.courseNumber << "', skipping." << endl;
            delete newNode;
            return;
        }
    }
}

//============================================================================
// loadCourses
//   Two-pass strategy:
//     Pass 1: collect all valid course numbers into a set for prereq validation
//     Pass 2: parse each line, validate prereqs, build Course objects, insert into BST
//
//   Handles:
//     - File not found
//     - Lines with fewer than 2 fields (missing course number or title)
//     - Prerequisite listed that does not exist as a course in the file
//     - Trailing commas and empty tokens
//     - Windows-style \r\n line endings
//============================================================================
void loadCourses(const string& fileName, Node*& root) {

    ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        cout << "Error: Could not open file '" << fileName << "'. Please check the file name and try again." << endl;
        return;
    }

    // ── Pass 1: collect all course numbers ──────────────────────────────
    set<string> allCourseNumbers;
    string line;

    while (getline(inputFile, line)) {
        line = trim(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        getline(ss, token, ',');
        token = trim(toUpper(token));

        if (!token.empty()) {
            allCourseNumbers.insert(token);
        }
    }

    // ── Pass 2: parse, validate, build, and insert ───────────────────────
    inputFile.clear();
    inputFile.seekg(0, ios::beg);

    int loadedCount = 0;
    int skippedCount = 0;

    while (getline(inputFile, line)) {
        line = trim(line);
        if (line.empty()) continue;

        // Tokenize the line by comma
        vector<string> tokens;
        stringstream ss(line);
        string token;
        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // Validate minimum field count (course number + title required)
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Error: Line missing required fields, skipping: " << line << endl;
            skippedCount++;
            continue;
        }

        // Build the Course object
        Course course;
        course.courseNumber = toUpper(tokens[0]);
        course.title = tokens[1];

        // Validate and store prerequisites (tokens[2] onward)
        bool prereqError = false;
        for (size_t i = 2; i < tokens.size(); i++) {
            string prereq = toUpper(tokens[i]);

            // Skip empty tokens (e.g. from trailing commas)
            if (prereq.empty()) continue;

            // Check that the prerequisite actually exists as a course
            if (allCourseNumbers.find(prereq) == allCourseNumbers.end()) {
                cout << "Error: Prerequisite '" << prereq
                     << "' not found in file, skipping course: " << course.courseNumber << endl;
                prereqError = true;
                break;
            }

            course.prerequisites.push_back(prereq);
        }

        if (!prereqError) {
            insertCourse(root, course);
            loadedCount++;
        } else {
            skippedCount++;
        }
    }

    inputFile.close();

    cout << loadedCount << " courses loaded successfully.";
    if (skippedCount > 0) {
        cout << " (" << skippedCount << " skipped due to errors)";
    }
    cout << endl;
}

//============================================================================
// printCourses
//   In-order traversal (left -> root -> right) visits nodes in ascending
//   lexicographic order by courseNumber. No separate sort step is needed.
//============================================================================
void printCourses(Node* node) {
    if (node == nullptr) {
        return; // base case
    }
    printCourses(node->left);                                          // recurse left
    cout << node->course.courseNumber << ", " << node->course.title << endl;
    printCourses(node->right);                                         // recurse right
}

//============================================================================
// searchCourse
//   Binary search through the BST by courseNumber.
//   Input is converted to uppercase so the search is case-insensitive.
//   Prints course title and all prerequisites if found.
//   Prints a not-found message if the course does not exist in the tree.
//============================================================================
void searchCourse(Node* root, const string& courseNumber) {
    string target = toUpper(trim(courseNumber));
    Node* current = root;

    while (current != nullptr) {
        if (target == current->course.courseNumber) {
            // Found - print course info
            cout << current->course.courseNumber << ", " << current->course.title << endl;

            if (!current->course.prerequisites.empty()) {
                cout << "Prerequisites: ";
                for (size_t i = 0; i < current->course.prerequisites.size(); i++) {
                    if (i > 0) cout << ", ";
                    cout << current->course.prerequisites[i];
                }
                cout << endl;
            } else {
                cout << "Prerequisites: None" << endl;
            }
            return;

        } else if (target < current->course.courseNumber) {
            current = current->left;   // search left subtree
        } else {
            current = current->right;  // search right subtree
        }
    }

    // Loop ended without finding the course
    cout << "Course '" << courseNumber << "' not found." << endl;
}

//============================================================================
// destroyTree
//   Post-order traversal to free all dynamically allocated BST nodes.
//   Called at program exit to prevent memory leaks.
//============================================================================
void destroyTree(Node* node) {
    if (node == nullptr) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

//============================================================================
// main
//   Displays the menu and routes user input to the appropriate function.
//   Validates input and displays an error for unrecognized menu choices.
//============================================================================
int main() {
    Node* root = nullptr;   // BST root - null until courses are loaded
    bool dataLoaded = false;
    int choice = 0;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    // Main menu loop
    while (true) {
        cout << endl;
        cout << "   1. Load Data Structure." << endl;
        cout << "   2. Print Course List." << endl;
        cout << "   3. Print Course." << endl;
        cout << "   9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        // Read and validate menu input
        if (!(cin >> choice)) {
            // Non-integer input
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        cin.ignore(1000, '\n'); // clear remainder of input line

        if (choice == 1) {
            // ── Option 1: Load Data Structure ───────────────────────────
            cout << "Enter the file name: ";
            getline(cin, fileName);
            fileName = trim(fileName);

            // Free any previously loaded tree before reloading
            if (root != nullptr) {
                destroyTree(root);
                root = nullptr;
                dataLoaded = false;
            }

            loadCourses(fileName, root);

            if (root != nullptr) {
                dataLoaded = true;
            }

        } else if (choice == 2) {
            // ── Option 2: Print Course List ──────────────────────────────
            if (!dataLoaded) {
                cout << "Please load course data first (Option 1)." << endl;
            } else {
                cout << "Here is a sample schedule:" << endl;
                cout << endl;
                printCourses(root);
            }

        } else if (choice == 3) {
            // ── Option 3: Print Course ───────────────────────────────────
            if (!dataLoaded) {
                cout << "Please load course data first (Option 1)." << endl;
            } else {
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);
                searchCourse(root, courseNumber);
            }

        } else if (choice == 9) {
            // ── Option 9: Exit ───────────────────────────────────────────
            cout << "Thank you for using the course planner!" << endl;
            destroyTree(root);
            return 0;

        } else {
            // ── Invalid option ───────────────────────────────────────────
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}
