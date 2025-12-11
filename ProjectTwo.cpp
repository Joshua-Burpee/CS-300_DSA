// Joshua Burpee
// CS-300
// 7-1 Project 2
// 12/09/2025

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

// CourseInfo structure declaration
struct CourseInfo {
    string courseNumber;  // Stores course numbers; also a unique identifier
    string courseName;  // Stores the name of the course
    vector<string> prerequisites;  // Stores a course's prerequisites
};

// Function that clears the input buffer so that getline() can be used correctly
void clearBuffer() {
    cin.clear();
    cin.ignore(INT_MAX, '\n');
}

// Function that reads data from a vector and loads CourseInfo structures into courses vector
void parseContent(vector<string>& originalFile, vector<CourseInfo> &courses) {
    string courseNumber;  // Proxy for temporarily storing course number
    string courseName;  // Proxy for temporarily storing course name
    vector<string> prereqs;  // Proxy for temporarily storing course prerequisites
    string token;  // Temporarily stores parsed prerequisite data

    // Loop through each line of the csv file; does not skip header
    for (string course : originalFile) {
        stringstream ss(course);  // Prepare a line for streaming
        getline(ss, courseNumber, ',');  // Get the first string of characters before a comma and assign as courseNumber
        getline(ss, courseName, ',');  // Get the next string ... assign as course name

        // Loop through all remaining strings between commas to load prerequisites
        while (getline(ss, token, ',')) {
            // If the string is not empty, then push into proxy vector
            if (!token.empty()) {
                prereqs.push_back(token);
            } 
        }

        // Loop through each character in courseNumber and convert to upper case for standardization
        for (char& c : courseNumber) {
            c = toupper(static_cast<unsigned char>(c));
        }

        // Instantiate courseInfo structure and load members
        CourseInfo course; 
        course.courseNumber = courseNumber;
        course.courseName = courseName;
        course.prerequisites = prereqs;

        // Push courseInfo structure into courses vector
        courses.push_back(course);

        // Clear proxy vector for next iteration
        prereqs.clear();
    }
}

// Function that opens csv file and reads data into a vector
void parseFile(const string &data, vector<CourseInfo> &courses) {
    string line;  // Stores the current line from csv
    vector<string> originalFile;  // Stores each line of data from the csv

    // Attempt to open/read file
    try {
        ifstream ifile(data.c_str());
        // If the input file stream fails to open the path, then throw an error
        if (!ifile) {
            throw runtime_error("Failed to open file." + data);
        }

        // Check if the file opened successfully
        if (ifile.is_open())
        {
            // Loop until error or end of file
            while (ifile.good())
            {
                getline(ifile, line);  // Assign a line from the file
                // If the line is not empty, then push the line into vector
                if (line != "")
                    originalFile.push_back(line);
            }
            // Close the file when all lines have been processed or error occurs
            ifile.close();

            // If the vector contains no data, then throw error
            if (originalFile.size() == 0) {
                throw runtime_error("File contains no data.");
            }

            // Call function to load vector with proper CourseInfo structure
            parseContent(originalFile, courses);
        }
        // Throw error if file could not be opened
        else {
            throw runtime_error("Failed to open file." + data);
        }
    }
    // Catch block to handle exceptions and provide feedback to user
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }
}

// Function that partitions vector for the quicksort function
int partition(vector<CourseInfo>& courses, int begin, int end) {
    //Set low and high equal to begin and end
    size_t low = begin;
    size_t high = end;

    // Calculate the middle element as middlePoint
    size_t middlePoint = low + (high - low) / 2;

    // Set Pivot as middlePoint element title to compare
    string pivot = courses[middlePoint].courseNumber;

    bool done = false;  // Initialize while loop condition

    // While not done 
    while (!done) {
        // keep incrementing low index while courses[low].title < Pivot
        while (courses[low].courseNumber < pivot) {
            low += 1;
        }
        // Keep decrementing high index while Pivot < courses[high].title
        while (courses[high].courseNumber > pivot) {
            high -= 1;
        }
        /* If there are zero or one elements remaining,
        all courses are partitioned. Return high */
        if (low >= high) {
            done = true;
        }
        // Else swap the low and high courses (built in vector method)
        else {
            swap(courses[low], courses[high]);
            low += 1;  // Increment low index
            high -= 1;  // Decrement high index
        }
    }

    return high;  // Return greatest index of the low partition
}

// Function that sorts the courses vector using partitioning 
void quickSort(vector<CourseInfo>& courses, int begin, int end) {

    // If the vector is empty, then provide feedback for the user
    if (courses.empty()) {
        cout << "There are no courses for sorting." << endl;
        return;
    }

    //set mid equal to 0
    size_t mid = 0;

    /* Base case: If there are 1 or zero courses to sort,
        partition is already sorted otherwise if begin is greater
        than or equal to end then return*/
    if (begin >= end) {
        return;
    }

    /* Partition courses into low and high such that
        midpoint is location of last element in low */
    mid = partition(courses, begin, end);

    // recursively sort low partition (begin to mid)
    quickSort(courses, begin, mid);

    // recursively sort high partition (mid+1 to end)
    quickSort(courses, mid + 1, end);
}

// Function that searches a vector using a binary partitioning (upper/lower) method 
void binarySearch(vector<CourseInfo>& courses, string courseNumber, int begin, int end) {

    // Assign the middle position as an offset from the beginning position
    int mid = begin + (end - begin) / 2;

    // If beginning position is greater than the ending position, then we have exhausted the vector and course not found
    if (begin > end) {
        cout << "Could not find course, " << courseNumber << endl;
        return;
    }

    // If the desired course number matches the current course number, then output its details
    if (courseNumber == courses[mid].courseNumber) {
        cout << "Here are the details for the course, " << courseNumber << ":" << endl << endl;
        cout << courseNumber << ", " << courses[mid].courseName << endl;
        cout << "Prerequisites: ";

        // If no prerequisites exist, then output NA (Not Applicable)
        unsigned int size = courses[mid].prerequisites.size();
        if (size == 0) {
            cout << "NA" << endl;
            return;
        }

        // Loop through all elements in prerequisites and output values
        for (int i = 0; i < size; ++i) {
            if (i < size - 1) {
                cout << courses[mid].prerequisites[i] << ", ";
            }
            else {
                cout << courses[mid].prerequisites[i];
            }
        }
        cout << endl;
    }   
    // Recursive call if desired course number is greater than current course number; check upper partition
    else if (courseNumber > courses[mid].courseNumber) {
        binarySearch(courses, courseNumber, mid + 1, end);
    }
    // Recursive call if desired course number is greater than current course number; check lower partition
    else {
        binarySearch(courses, courseNumber, begin, mid - 1);
    }
}

// Function that initiates loading courses from CSV
void loadCourses(vector<CourseInfo> &courses) {
    string csvPath;  // Stores the CSV file path as a string

    // If courses vector already contains data, then remove that data to inhibit overloading
    if (!courses.empty()) {
        courses.clear();
    }

    // Feedback for user
    cout << "Please enter the file path containing the data to be read"
        << " (e.g. C:\\Users\\YourName\\...\\YourData.csv)." << endl;

    // Store the file path as csvPath
    getline(cin, csvPath);

    cout << "Loading/sorting data from CSV file. Please wait ..." << endl;

    // Call function to parse CSV file line-by-line
    parseFile(csvPath, courses);

    // Call function to sort courses vector
    quickSort(courses, 0, courses.size() - 1);

    // Feedback for user
    cout << "Finished loading and sorting data. " << courses.size() << " records available." << endl;
}

// Function that outputs course number/name
void displayCourses(vector<CourseInfo> &courses) {
    // If the courses vector is empty, then output feedback for user and exit function
    if (courses.empty()) {
        cout << "There are no courses to display." << endl;
        return;
    }

    cout << "Here is the list of courses: " << endl << endl;

    // Loop through each course in courses and output course number/name
    for (CourseInfo course : courses) {
        cout << course.courseNumber << ", " << course.courseName << endl;
    }
}

// Function that initiates search for a course by its number
void courseDetails(vector<CourseInfo> &courses) {
    // If the vector is empty, then provide feedback for the user
    if (courses.empty()) {
        cout << "There are no courses to display." << endl;
        return;
    }

    string courseNum;  // Stores user's desired course number

    cout << "Enter a course number to display its details: "; 

    // Get input from user
    cin >> courseNum;

    // Loop through each character in courseNum and convert to upper case for standardization/comparison
    for (char &c : courseNum) { 
        c = toupper(static_cast<unsigned char>(c));
    }

    // Call function to clear input buffer
    clearBuffer(); 

    // Call function to conduct a search for user's course number
    binarySearch(courses, courseNum, 0, courses.size() - 1);
}

int main() {
    vector<CourseInfo> courses; // Declare vector for storing CourseInfo structures

    int selection = 0;  // Initialize loop variable for menu

    // Menu loop: Loop until user exits by entering '9'
    while (selection != 9) {
        cout << endl;
        cout << "MENU:" << endl;
        cout << "Make a selection from the following menu options." << endl;
        cout << "1. Load Data Structure With Course Info. From CSV." << endl;
        cout << "2. Print List of Courses." << endl;
        cout << "3. Print Course Details." << endl;
        cout << "9. Exit Program." << endl;
        cout << "Enter selection: ";

        cin >> selection;  // Get user input for menu choice

        clearBuffer();  // Call function to clear input buffer

        cout << endl;  

        // Switch on slection
        switch (selection) {
        case 1:
            loadCourses(courses);  // Call function to load courses into vector if user enters '1'
            break;
        case 2:
            displayCourses(courses);  // Call function to display all courses if user enters '2'
            break;
        case 3:
            courseDetails(courses);  // Call function to display user-desired course details if user enters '3'
            break;
        case 9:
            continue;  // Continue to next iteration to exit promptly
        default:
            cout << "Menu option " << selection << " does not exist." << endl;  // Feedback for user
        }
    }
    cout << "Goodbye." << endl;

    return 0;
}
