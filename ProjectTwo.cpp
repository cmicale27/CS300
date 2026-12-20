//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Celina Micale
// Version     : 1.0
// Description : CS 300 Project Two - ABCU Advising Assistance Program
//               Implements a Binary Search Tree (BST) to load, validate,
//               sort, and search Computer Science course data.
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//============================================================================
// Global Definitions & Helper Functions
//============================================================================

// Structure to hold information for a single course
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;

    Course() : courseNumber(""), title("") {}
};

// Trim leading and trailing whitespace (including '\r' from Windows CSVs)
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Convert a string to uppercase for case-insensitive comparisons
string toUpper(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return result;
}

// Split a line by a delimiter (comma) into tokens
vector<string> splitLine(const string& line, char delimiter) {
    vector<string> tokens;
    stringstream ss(line);
    string item;
    while (getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }
    return tokens;
}

//============================================================================
// Binary Search Tree Class Definition
//============================================================================

// Node structure for each element in the Binary Search Tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    Node* root;

    // Recursive helper to insert a Node into the correct subtree
    void addNode(Node* node, const Course& course) {
        if (toUpper(course.courseNumber) < toUpper(node->course.courseNumber)) {
            if (node->left == nullptr) {
                node->left = new Node(course);
            }
            else {
                addNode(node->left, course);
            }
        }
        else {
            if (node->right == nullptr) {
                node->right = new Node(course);
            }
            else {
                addNode(node->right, course);
            }
        }
    }

    // Recursive in-order traversal to print courses in alphanumeric order
    void inOrder(Node* node) const {
        if (node != nullptr) {
            inOrder(node->left);
            cout << node->course.courseNumber << ", " << node->course.title << endl;
            inOrder(node->right);
        }
    }

    // Recursive helper to free allocated nodes
    void destroyTree(Node* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        clear();
    }

    // Clear all nodes from the tree (useful if reloading a file)
    void clear() {
        destroyTree(root);
        root = nullptr;
    }

    // Check whether the tree is empty
    bool isEmpty() const {
        return root == nullptr;
    }

    // Insert a Course object into the Binary Search Tree
    void insert(const Course& course) {
        if (root == nullptr) {
            root = new Node(course);
        }
        else {
            addNode(root, course);
        }
    }

    // Search the tree iteratively for a matching courseNumber
    Course search(const string& courseNumber) const {
        Node* current = root;
        string targetKey = toUpper(trim(courseNumber));

        while (current != nullptr) {
            string currentKey = toUpper(current->course.courseNumber);
            if (currentKey == targetKey) {
                return current->course;
            }
            else if (targetKey < currentKey) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        // Return empty Course if not found
        return Course();
    }

    // Print all courses in alphanumeric order
    void printInOrder() const {
        inOrder(root);
    }
};

//============================================================================
// Core Application Functions
//============================================================================

/**
 * Load, parse, and validate course data from a CSV file into the BST.
 *
 * @param filePath Path to the CSV file
 * @param courses Reference to the BinarySearchTree storing courses
 * @return true if loaded and validated successfully, false otherwise
 */
bool loadCourses(const string& filePath, BinarySearchTree& courses) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "Error: Could not open file \"" << filePath << "\"." << endl;
        return false;
    }

    // Clear any previously loaded data before loading new data
    courses.clear();

    vector<Course> parsedCourses;
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        lineNumber++;
        string trimmedLine = trim(line);

        // Skip empty lines
        if (trimmedLine.empty()) {
            continue;
        }

        vector<string> tokens = splitLine(trimmedLine, ',');

        // Validate that at least courseNumber and title exist and are non-empty
        if (tokens.size() < 2 || trim(tokens[0]).empty() || trim(tokens[1]).empty()) {
            cout << "Error: Line " << lineNumber << " format invalid (missing course number or title)." << endl;
            file.close();
            courses.clear();
            return false;
        }

        Course newCourse;
        newCourse.courseNumber = trim(tokens[0]);
        newCourse.title = trim(tokens[1]);

        // Extract optional prerequisites (index 2 onwards)
        for (size_t i = 2; i < tokens.size(); ++i) {
            string prereq = trim(tokens[i]);
            if (!prereq.empty()) {
                newCourse.prerequisites.push_back(prereq);
            }
        }

        courses.insert(newCourse);
        parsedCourses.push_back(newCourse);
    }

    file.close();

    if (parsedCourses.empty()) {
        cout << "Error: File contained no valid course records." << endl;
        return false;
    }

    // Referential integrity check: verify every prerequisite exists in the tree
    for (const Course& course : parsedCourses) {
        for (const string& prereq : course.prerequisites) {
            Course targetCourse = courses.search(prereq);
            if (targetCourse.courseNumber.empty()) {
                cout << "Error: Prerequisite '" << prereq << "' for course '"
                    << course.courseNumber << "' does not exist in curriculum." << endl;
                courses.clear();
                return false;
            }
        }
    }

    cout << "Successfully loaded and validated " << parsedCourses.size() << " courses." << endl;
    return true;
}

/**
 * Search for an individual course and display its title and prerequisites.
 *
 * @param courses The BinarySearchTree containing loaded courses
 * @param courseNumber The course ID to look up
 */
void searchCourse(const BinarySearchTree& courses, const string& courseNumber) {
    Course targetCourse = courses.search(courseNumber);

    if (targetCourse.courseNumber.empty()) {
        cout << "Course " << trim(courseNumber) << " not found in the curriculum." << endl;
        return;
    }

    cout << targetCourse.courseNumber << ", " << targetCourse.title << endl;
    cout << "Prerequisites: ";

    if (targetCourse.prerequisites.empty()) {
        cout << "None" << endl;
    }
    else {
        for (size_t i = 0; i < targetCourse.prerequisites.size(); ++i) {
            string prereqId = targetCourse.prerequisites[i];
            Course prereqCourse = courses.search(prereqId);

            if (!prereqCourse.courseNumber.empty()) {
                cout << prereqCourse.courseNumber << " (" << prereqCourse.title << ")";
            }
            else {
                cout << prereqId;
            }

            if (i + 1 < targetCourse.prerequisites.size()) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

/**
 * Print an alphanumeric list of all loaded courses.
 *
 * @param courses The BinarySearchTree containing loaded courses
 */
void printAllCourses(const BinarySearchTree& courses) {
    if (courses.isEmpty()) {
        cout << "No courses loaded in the curriculum." << endl;
        return;
    }

    cout << "Here is a sample schedule:" << endl << endl;
    courses.printInOrder();
}

//============================================================================
// Main Menu Loop
//============================================================================

int main() {
    BinarySearchTree courses;
    bool isLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << endl;
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        // Handle non-integer menu input gracefully
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid menu option (1, 2, 3, or 9)." << endl;
            continue;
        }

        // Clear trailing newline from input buffer before any getline calls
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1: {
            string filePath;
            cout << "Enter the file name containing the course data: ";
            getline(cin, filePath);
            filePath = trim(filePath);
            isLoaded = loadCourses(filePath, courses);
            break;
        }

        case 2: {
            if (!isLoaded) {
                cout << "Error: Please load the course data first (Option 1)." << endl;
            }
            else {
                printAllCourses(courses);
            }
            break;
        }

        case 3: {
            if (!isLoaded) {
                cout << "Error: Please load the course data first (Option 1)." << endl;
            }
            else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);
                searchCourse(courses, courseNumber);
            }
            break;
        }

        case 9: {
            cout << "Thank you for using the course planner!" << endl;
            break;
        }

        default: {
            cout << choice << " is not a valid option." << endl;
            break;
        }
        }
    }

    return 0;
}