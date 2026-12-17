// ProjectTwo.cpp
// Author: Austin Swisher
// Course: CS 300 - DSA: Analysis and Design
// Advising Assistance Program for ABCU Computer Science Department

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Removes leading and trailing whitespace, including Windows carriage returns
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// Strips surrounding quotes in case user pastes a quoted file path
string cleanFilePath(const string& rawPath) {
    string path = trim(rawPath);
    if (path.size() >= 2 &&
        ((path.front() == '"' && path.back() == '"') ||
         (path.front() == '\'' && path.back() == '\''))) {
        return path.substr(1, path.size() - 2);
    }
    return path;
}

string toUpper(string str) {
    for (char& ch : str) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return str;
}

// Splits a CSV line on commas and trims whitespace from each field
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);

    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

class BinarySearchTree {
private:
    Node* root;
    int courseCount;

    void destroyTree(Node* node) {
        if (node == nullptr) {
            return;
        }
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    // In order traversal visits courses in alphanumeric order
    void inOrder(Node* node) const {
        if (node == nullptr) {
            return;
        }
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }

    // Checks that every listed prerequisite exists in loaded catalog
    void checkPrerequisites(Node* node) const {
        if (node == nullptr) {
            return;
        }
        checkPrerequisites(node->left);

        for (const string& prereq : node->course.prerequisites) {
            if (prereq == node->course.courseNumber) {
                cout << "Warning: " << node->course.courseNumber
                     << " lists itself as a prerequisite." << endl;
            } else if (search(prereq) == nullptr) {
                cout << "Warning: Prerequisite " << prereq << " for "
                     << node->course.courseNumber << " was not found in the file." << endl;
            }
        }

        checkPrerequisites(node->right);
    }

public:
    BinarySearchTree() {
        root = nullptr;
        courseCount = 0;
    }

    ~BinarySearchTree() {
        clear();
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
        courseCount = 0;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    int getCount() const {
        return courseCount;
    }

    // Inserts a course by courseNumber, returns false on duplicates
    bool insert(const Course& course) {
        if (root == nullptr) {
            root = new Node(course);
            courseCount++;
            return true;
        }

        Node* current = root;
        while (current != nullptr) {
            if (course.courseNumber == current->course.courseNumber) {
                return false;
            } else if (course.courseNumber < current->course.courseNumber) {
                if (current->left == nullptr) {
                    current->left = new Node(course);
                    courseCount++;
                    return true;
                }
                current = current->left;
            } else {
                if (current->right == nullptr) {
                    current->right = new Node(course);
                    courseCount++;
                    return true;
                }
                current = current->right;
            }
        }
        return false;
    }

    // Finds a course by courseNumber (case insensitive)
    const Course* search(const string& courseNumber) const {
        string key = toUpper(trim(courseNumber));
        Node* current = root;

        while (current != nullptr) {
            if (key == current->course.courseNumber) {
                return &current->course;
            } else if (key < current->course.courseNumber) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }

    void printAllCourses() const {
        inOrder(root);
    }

    // Prints a course's title along with its prerequisite numbers and titles
    void printCourseInfo(const string& courseNumber) const {
        string key = toUpper(trim(courseNumber));
        const Course* course = search(key);

        if (course == nullptr) {
            cout << "Course " << key << " not found." << endl;
            return;
        }

        cout << course->courseNumber << ", " << course->courseTitle << endl;

        if (course->prerequisites.empty()) {
            cout << "Prerequisites: None" << endl;
            return;
        }

        cout << "Prerequisites: ";
        for (size_t i = 0; i < course->prerequisites.size(); ++i) {
            const string& prereqNum = course->prerequisites[i];
            const Course* prereqCourse = search(prereqNum);

            if (prereqCourse != nullptr) {
                cout << prereqCourse->courseNumber << " (" << prereqCourse->courseTitle << ")";
            } else {
                cout << prereqNum;
            }

            if (i + 1 < course->prerequisites.size()) {
                cout << ", ";
            }
        }
        cout << endl;
    }

    void validatePrerequisites() const {
        checkPrerequisites(root);
    }
};

// Reads course data from a CSV file and loads it into BST
bool loadCourses(const string& rawFilePath, BinarySearchTree& courseTree) {
    string filePath = cleanFilePath(rawFilePath);
    if (filePath.empty()) {
        cout << "Error: File name cannot be empty." << endl;
        return false;
    }

    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "Error: Could not open file \"" << filePath << "\"." << endl;
        return false;
    }

    // Clear existing courses before loading new file
    courseTree.clear();

    string line;
    int lineNum = 0;

    while (getline(file, line)) {
        lineNum++;

        // Remove UTF8 BOM if present on the first line
        if (lineNum == 1 && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }

        if (trim(line).empty()) {
            continue;
        }

        vector<string> tokens = splitLine(line);

        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Warning: Skipping invalid line " << lineNum << "." << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(tokens[0]);
        course.courseTitle = tokens[1];

        // Add any non empty prerequisites (ignores trailing blank comma fields)
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpper(tokens[i]));
            }
        }

        if (!courseTree.insert(course)) {
            cout << "Warning: Skipping duplicate course " << course.courseNumber
                 << " on line " << lineNum << "." << endl;
        }
    }

    file.close();

    if (courseTree.isEmpty()) {
        cout << "Error: No valid courses were found in \"" << filePath << "\"." << endl;
        return false;
    }

    courseTree.validatePrerequisites();
    cout << courseTree.getCount() << " courses loaded successfully." << endl;
    return true;
}

void displayMenu() {
    cout << endl;
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

// Parses a menu entry as a positive integer, returns -1 if invalid
int parseMenuChoice(const string& input) {
    if (input.empty() || input.size() > 9) {
        return -1;
    }
    for (char ch : input) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return -1;
        }
    }
    return stoi(input);
}

int main() {
    BinarySearchTree courseTree;
    bool dataLoaded = false;
    int choice = 0;
    string userInput;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();

        if (!getline(cin, userInput)) {
            break;
        }

        string trimmedInput = trim(userInput);
        if (trimmedInput.empty()) {
            cout << "Please enter a valid menu option." << endl;
            continue;
        }

        choice = parseMenuChoice(trimmedInput);
        if (choice == -1) {
            cout << trimmedInput << " is not a valid option." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "Enter the file name: ";
                string fileName;
                if (!getline(cin, fileName)) {
                    break;
                }
                if (loadCourses(fileName, courseTree)) {
                    dataLoaded = true;
                } else {
                    dataLoaded = !courseTree.isEmpty();
                }
                break;
            }

            case 2: {
                if (!dataLoaded) {
                    cout << "Please load course data first (Option 1)." << endl;
                } else {
                    cout << "Here is a sample schedule:" << endl << endl;
                    courseTree.printAllCourses();
                }
                break;
            }

            case 3: {
                if (!dataLoaded) {
                    cout << "Please load course data first (Option 1)." << endl;
                } else {
                    cout << "What course do you want to know about? ";
                    string courseNumber;
                    if (!getline(cin, courseNumber)) {
                        break;
                    }
                    if (trim(courseNumber).empty()) {
                        cout << "Error: Course number cannot be empty." << endl;
                    } else {
                        courseTree.printCourseInfo(courseNumber);
                    }
                }
                break;
            }

            case 9:
                cout << "Thank you for using the course planner!" << endl;
                break;

            default:
                cout << choice << " is not a valid option." << endl;
                break;
        }
    }

    return 0;
}