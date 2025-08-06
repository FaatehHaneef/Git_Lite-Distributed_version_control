//SYED MUHAMMAD FAATEH HANEEF (23I-0688)
//MUHAMMAD IBRAHIM MALIK (23I-0694)
//SYED MUHAMMAD ABBAS RAZA (23I-0512)

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

template<typename T>

// Custom String class that mimics std::string functionality
class String {
private:
    char* data;
    size_t size;
    size_t capacity;

    // Utility function to resize the string's internal buffer
    void resize(size_t new_capacity) {
        char* new_data = new char[new_capacity];
        for (size_t i = 0; i < size; i++) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

public:
    // Default constructor
    String() : data(new char[1]), size(0), capacity(1) {
        data[0] = '\0';
    }

    // Constructor from C-string
    String(const char* str) {
        size = 0;
        while (str[size] != '\0') size++;
        capacity = size + 1;
        data = new char[capacity];
        for (size_t i = 0; i < size; i++) {
            data[i] = str[i];
        }
        data[size] = '\0';
    }

    // Copy constructor
    String(const String& other) {
        size = other.size;
        capacity = other.capacity;
        data = new char[capacity];
        for (size_t i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        data[size] = '\0';
    }

    // Destructor
    ~String() {
        delete[] data;
    }

    // Function to return a C-string representation
    const char* C_str() const {
        return data;
    }

    // Function to mimic std::string::find
    size_t Find(const String& str) const {
        for (size_t i = 0; i <= size - str.size; i++) {
            bool found = true;
            for (size_t j = 0; j < str.size; j++) {
                if (data[i + j] != str.data[j]) {
                    found = false;
                    break;
                }
            }
            if (found) {
                return i;
            }
        }
        return size_t(-1);  // Return "not found" as -1
    }

    // Function to mimic std::string::substr
    String Substr(size_t pos, size_t len) const {
        if (pos >= size) return String("");  // If pos is out of bounds, return empty string
        len = std::min(len, size - pos);
        char* new_data = new char[len + 1];
        for (size_t i = 0; i < len; i++) {
            new_data[i] = data[pos + i];
        }
        new_data[len] = '\0';
        String result;
        result.data = new_data;
        result.size = len;
        result.capacity = len + 1;
        return result;
    }

    void custom_snprintf(char* buffer, size_t size, const char* format, int value) {
        int written = 0;

        // Check if the buffer size is sufficient
        if (size < 2) {
            buffer[0] = '\0';  // Ensure an empty string if buffer is too small
            return;
        }

        // Handle the "%d" format specifier (for integers)
        if (format[0] == '%' && format[1] == 'd') {
            int temp_value = value;
            bool negative = false;

            // Handle negative numbers
            if (temp_value < 0) {
                negative = true;
                temp_value = -temp_value;
            }

            // Convert integer to string (reverse order)
            char temp_buffer[32];
            int index = 0;
            do {
                temp_buffer[index++] = '0' + (temp_value % 10);
                temp_value /= 10;
            } while (temp_value > 0);

            // Add negative sign if necessary
            if (negative) {
                temp_buffer[index++] = '-';
            }

            // Reverse the string to get the correct order
            int j = 0;
            for (int i = index - 1; i >= 0; --i) {
                if (written < size - 1) {
                    buffer[written++] = temp_buffer[i];
                }
                else {
                    break;
                }
            }
        }

        // Null-terminate the string
        buffer[written] = '\0';
    }

    // Static function to mimic std::to_string
    static String To_string(int value) {
        char buffer[20];  // Assumes no more than 20 digits (for int)
        custom_snprintf(buffer, 20, "%d", value);
        return String(buffer);
    }

    // Function to mimic std::stoi (convert string to int)
    static int Stoi(const String& str) {
        int result = 0;
        bool negative = false;
        size_t i = 0;

        // Check for negative sign
        if (str.data[i] == '-') {
            negative = true;
            i++;
        }

        for (; i < str.size; i++) {
            result = result * 10 + (str.data[i] - '0');
        }

        return negative ? -result : result;
    }

    // Function to mimic getline (simplified)
    static void Getline(std::istream& in, String& str) {
        char ch;
        str.size = 0;
        str.capacity = 10;
        str.data = new char[str.capacity];

        while (in.get(ch) && ch != '\n') {
            if (str.size >= str.capacity) {
                str.resize(str.capacity * 2);
            }
            str.data[str.size++] = ch;
        }
        str.data[str.size] = '\0';
    }

    // Function to get size
    size_t length() const {
        return size;
    }
};
template<typename T>
class Vector {
private:
    T* data;
    int capacity;
    int size;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];
        for (int i = 0; i < size; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Constructor
    Vector() : data(nullptr), capacity(0), size(0) {}

    // Destructor
    ~Vector() {
        delete[] data;
    }
    T& operator[](size_t index) {
        if (index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    // Overload the [] operator for const access
    const T& operator[](size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
    void pop_back() {
        if (size == 0) {  // Check if the vector is empty
            throw std::underflow_error("Vector is empty. Cannot pop.");
        }
        --size;  // Decrease size by 1
    }
    void removeAt(size_t index) {
        if (index < size) {
            for (size_t i = index; i < size - 1; ++i) {
                data[i] = data[i + 1];
            }
            --size; // Reduce the size of the vector
        }
        else {
            cerr << "Error: Index out of bounds for removeAt." << endl;
        }
    }
    // Add an element
    void push_back(const T& value) {
        if (size == capacity) {
            int newCapacity = (capacity == 0) ? 1 : capacity * 2;
            resize(newCapacity);
        }
        data[size++] = value;
    }

    // Access element by index
    T& operator[](int index) {
        return data[index];
    }

    // Get the number of elements
    int getSize() const {
        return size;
    }

    // Range-based for loop support
    T* begin() {
        return data; // Pointer to the first element
    }

    T* end() {
        return data + size; // Pointer to one past the last element
    }

    bool isEmpty() const {
        return size == 0; // Return true if size is 0, false otherwise
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class Commit {
private:
    string message;        // The commit message provided by the user.
    string timestamp;      // The timestamp when the commit was created.
    string branchName;     // The name of the branch the commit belongs to.
    string commitHash;     // A unique hash identifying this commit.

    // Generates a unique commit hash based on the current time.
    string generateCommitHash() {
        time_t now = time(0);  // Get the current time.
        stringstream ss;
        ss << hex << now;      // Convert the time to a hexadecimal string.
        return ss.str();
    }
public:
    Commit() : message(""), timestamp(""), branchName("") {
        commitHash = generateCommitHash();
    }
    // Parameterized constructor for Commit. Allows initializing message and branch.
    Commit(const string& msg, const string& branch) :
        message(msg),
        branchName(branch) {
        // Get the current time and format it as a human-readable string.
        time_t now = time(0);
        char buffer[26];
        ctime_s(buffer, sizeof(buffer), &now);
        timestamp = string(buffer);  // Store the formatted timestamp.
        commitHash = generateCommitHash();  // Generate a unique hash for the commit.
    }
    void saveCommitInfo(const string& repoFolder) {
        string commitLogFile = repoFolder + "_commits/commit_log.txt";

        // Ensure commits directory exists
        string commitFolder = repoFolder + "_commits";
        if (!fs::exists(commitFolder)) {
            fs::create_directory(commitFolder);
        }

        // Open file in append mode
        ofstream commitFile(commitLogFile, ios::app);
        if (commitFile.is_open()) {
            commitFile << "Commit Hash: " << commitHash << endl;
            commitFile << "Message: " << message << endl;
            commitFile << "Timestamp: " << timestamp;
            commitFile << "Branch: " << branchName << endl;
            commitFile << "---" << endl;
            commitFile.close();
        }
        else {
            cerr << "Unable to create commit log file." << endl;
        }
    }
    void createCommitSnapshot(const string& sourceBranchFolder, const string& repoFolder) {
        // Define the path to the snapshot folder for this commit.
        string commitFolder = repoFolder + "_commits";
        string snapshotFolder = commitFolder + "/" + commitHash + "_snapshot";
        // Create the snapshot folder.
        fs::create_directory(snapshotFolder);
        // Copy all files and directories from the source branch folder to the snapshot folder.
        for (const auto& entry : fs::directory_iterator(sourceBranchFolder)) {
            const auto& srcPath = entry.path();
            auto destPath = snapshotFolder + "/" + srcPath.filename().string();
            try {
                fs::copy(srcPath, destPath, fs::copy_options::recursive);
            }
            catch (const fs::filesystem_error& e) {
                cerr << "Error copying file: " << e.what() << endl;
            }
        }
    }
    // Displays a list of all commits recorded in the commit log file.
    static void listCommits(const string& repoFolder) {

        // Define the path to the commit log file.
        string commitLogFile = repoFolder + "_commits/commit_log.txt";

        // Check if the commit log file exists.
        if (!fs::exists(commitLogFile)) {
            cout << "No commits found." << endl;
            return;
        }
        // Open the commit log file for reading.
        ifstream commitFile(commitLogFile);
        if (commitFile.is_open()) {
            string line;
            cout << "Commit History:" << endl;
            while (getline(commitFile, line)) {
                cout << line << endl;
            }
            commitFile.close();
        }
        else {
            cerr << "Unable to read commit log file." << endl;
        }
    }
    // Getters for commit attributes.
    string getCommitHash() const { return commitHash; }       // Returns the commit hash.
    string getMessage() const { return message; }             // Returns the commit message.
    string getTimestamp() const { return timestamp; }         // Returns the commit timestamp.
    string getBranchName() const { return branchName; }       // Returns the branch name.
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Function to merge the source branch into the target branch
#include <functional>
void mergeBranchesAVL(const string& sourceBranch, const string& targetBranch, const string& repoFolder) {
    string sourceBranchFolder = repoFolder + "_" + sourceBranch;
    string targetBranchFolder = repoFolder + "_" + targetBranch;

    // Check if both branches exist
    if (!fs::exists(sourceBranchFolder)) {
        cerr << "Error: Source branch '" << sourceBranch << "' does not exist." << endl;
        return;
    }
    if (!fs::exists(targetBranchFolder)) {
        cerr << "Error: Target branch '" << targetBranch << "' does not exist." << endl;
        return;
    }

    // Read the content of the source branch and copy it to the target branch
    for (const auto& entry : fs::directory_iterator(sourceBranchFolder)) {
        if (entry.is_regular_file()) {
            string sourceFilePath = entry.path().string();
            string targetFilePath = targetBranchFolder + "/" + entry.path().filename().string();

            // Copy the file content from source to target branch
            ifstream srcFile(sourceFilePath);
            ofstream tgtFile(targetFilePath, ios::app); // Append mode

            if (!srcFile.is_open() || !tgtFile.is_open()) {
                cerr << "Error: Unable to open source or target file for merging." << endl;
                return;
            }

            string line;
            while (getline(srcFile, line)) {
                tgtFile << line << endl;
            }

            srcFile.close();
            tgtFile.close();
        }
    }

    cout << "Branch '" << sourceBranch << "' merged into '" << targetBranch << "' successfully." << endl;
}

// Function to create a folder if it doesn't exist
void createFolderAVL(const string& folderName) {
    if (!fs::exists(folderName)) {
        fs::create_directory(folderName);
    }
}

// Function to delete a file
void deleteFileAVL(const string& filePath) {
    if (fs::exists(filePath)) {
        fs::remove(filePath);
    }
    else {
        cerr << "Error: File " << filePath << " not found for deletion!" << endl;
    }
}

// Function to get node details from a file
void getNodeDetailsAVL(const string& filePath, string& parentNode, string& leftChild, string& rightChild, int& height, string& data) {
    ifstream file(filePath);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        if (line.find("Parent: ") == 0) {
            parentNode = line.substr(8);
        }
        else if (line.find("Left: ") == 0) {
            leftChild = line.substr(6);
        }
        else if (line.find("Right: ") == 0) {
            rightChild = line.substr(7);
        }
        else if (line.find("Height: ") == 0) {
            height = stoi(line.substr(8));
        }
        else if (line.find("Data: ") == 0) {
            data = line.substr(6);
        }
    }
    file.close();
}

// Function to update node details in a file
void updateNodeDetailsAVL(const string& filePath, const string& parentNode, const string& leftChild, const string& rightChild, int height) {
    ofstream file(filePath, ios::trunc);
    if (!file.is_open()) return;

    file << "Parent: " << parentNode << endl;
    file << "Left: " << leftChild << endl;
    file << "Right: " << rightChild << endl;
    file << "Height: " << height << endl;
    file.close();
}

// Function to update the parent and child paths of all other files
void updateFilePathsAVL(const string& folderName, const string& deletedFilePath) {
    for (const auto& entry : fs::directory_iterator(folderName)) {
        if (entry.path().string() == deletedFilePath) continue;

        string parentNode, leftChild, rightChild, data;
        int height;
        getNodeDetailsAVL(entry.path().string(), parentNode, leftChild, rightChild, height, data);

        if (parentNode == deletedFilePath) {
            // Update parent path to "None" if the parent was deleted
            updateNodeDetailsAVL(entry.path().string(), "None", leftChild, rightChild, height);
        }
        else {
            // Update child path references if necessary
            if (leftChild == deletedFilePath) {
                leftChild = "None"; // Remove the reference to the deleted file
            }
            if (rightChild == deletedFilePath) {
                rightChild = "None"; // Remove the reference to the deleted file
            }
            updateNodeDetailsAVL(entry.path().string(), parentNode, leftChild, rightChild, height);
        }
    }
}



// Function to create a node file
void createNodeFileAVL(const string& folder, const string& fileName, const string& data,
    const string& parentPath, const string& leftChildPath,
    const string& rightChildPath, int height) {
    ofstream file(folder + "/" + fileName);
    if (file.is_open()) {
        file << "Data: " << data << endl;
        file << "Parent Node Path: " << parentPath << endl;
        file << "Left Child Path: " << leftChildPath << endl;
        file << "Right Child Path: " << rightChildPath << endl;
        file << "Height: " << height << endl;
        file.close();
    }
    else {
        cerr << "Unable to create file: " << fileName << endl;
    }
}

// Function to read a value from a node file
string getValueFromFileAVL(const string& filePath, const string& key) {
    ifstream file(filePath);
    string line, value;
    while (getline(file, line)) {
        if (line.find(key + ":") != string::npos) {
            value = line.substr(line.find(":") + 2); // Extract value after ": "
            break;
        }
    }
    file.close();
    return value;
}
// Function to update a specific key-value pair in a node file
void updateValueInFileAVL(const string& filePath, const string& key, const string& newValue) {
    ifstream file(filePath);
    stringstream buffer;
    string line;

    while (getline(file, line)) {
        if (line.find(key + ":") != string::npos) {
            line = key + ": " + newValue;
        }
        buffer << line << "\n";
    }
    file.close();

    ofstream outFile(filePath);
    outFile << buffer.str();
    outFile.close();
}
// Function to calculate height of a node
int calculateHeightAVL(const string& folder, const string& leftChildPath, const string& rightChildPath) {
    int leftHeight = (leftChildPath == "None") ? -1 : stoi(getValueFromFileAVL(folder + "/" + leftChildPath, "Height"));
    int rightHeight = (rightChildPath == "None") ? -1 : stoi(getValueFromFileAVL(folder + "/" + rightChildPath, "Height"));
    return max(leftHeight, rightHeight) + 1;
}

// Function to calculate balance factor of a node
int calculateBalanceFactorAVL(const string& folder, const string& leftChildPath, const string& rightChildPath) {
    int leftHeight = (leftChildPath == "None") ? -1 : stoi(getValueFromFileAVL(folder + "/" + leftChildPath, "Height"));
    int rightHeight = (rightChildPath == "None") ? -1 : stoi(getValueFromFileAVL(folder + "/" + rightChildPath, "Height"));
    return leftHeight - rightHeight;
}

#include <regex>

// Perform left rotation
string leftRotateAVL(const string& folder, const string& rootPath) {
    string rightChildPath = getValueFromFileAVL(folder + "/" + rootPath, "Right Child Path");
    string rightLeftChildPath = getValueFromFileAVL(folder + "/" + rightChildPath, "Left Child Path");

    // Update root node's right child to right child's left child
    updateValueInFileAVL(folder + "/" + rootPath, "Right Child Path", rightLeftChildPath);

    // Update right child's left child to root
    updateValueInFileAVL(folder + "/" + rightChildPath, "Left Child Path", rootPath);

    // Update parent pointers
    if (rightLeftChildPath != "None") {
        updateValueInFileAVL(folder + "/" + rightLeftChildPath, "Parent Node Path", rootPath);
    }
    updateValueInFileAVL(folder + "/" + rootPath, "Parent Node Path", rightChildPath);

    // Recalculate heights
    int rootHeight = calculateHeightAVL(folder,
        getValueFromFileAVL(folder + "/" + rootPath, "Left Child Path"),
        getValueFromFileAVL(folder + "/" + rootPath, "Right Child Path"));
    updateValueInFileAVL(folder + "/" + rootPath, "Height", to_string(rootHeight));

    int rightHeight = calculateHeightAVL(folder,
        getValueFromFileAVL(folder + "/" + rightChildPath, "Left Child Path"),
        getValueFromFileAVL(folder + "/" + rightChildPath, "Right Child Path"));
    updateValueInFileAVL(folder + "/" + rightChildPath, "Height", to_string(rightHeight));

    return rightChildPath;
}

// Perform right rotation
string rightRotateAVL(const string& folder, const string& rootPath) {
    string leftChildPath = getValueFromFileAVL(folder + "/" + rootPath, "Left Child Path");
    string leftRightChildPath = getValueFromFileAVL(folder + "/" + leftChildPath, "Right Child Path");

    // Update root node's left child to left child's right child
    updateValueInFileAVL(folder + "/" + rootPath, "Left Child Path", leftRightChildPath);

    // Update left child's right child to root
    updateValueInFileAVL(folder + "/" + leftChildPath, "Right Child Path", rootPath);

    // Update parent pointers
    if (leftRightChildPath != "None") {
        updateValueInFileAVL(folder + "/" + leftRightChildPath, "Parent Node Path", rootPath);
    }
    updateValueInFileAVL(folder + "/" + rootPath, "Parent Node Path", leftChildPath);

    // Recalculate heights
    int rootHeight = calculateHeightAVL(folder,
        getValueFromFileAVL(folder + "/" + rootPath, "Left Child Path"),
        getValueFromFileAVL(folder + "/" + rootPath, "Right Child Path"));
    updateValueInFileAVL(folder + "/" + rootPath, "Height", to_string(rootHeight));

    int leftHeight = calculateHeightAVL(folder,
        getValueFromFileAVL(folder + "/" + leftChildPath, "Left Child Path"),
        getValueFromFileAVL(folder + "/" + leftChildPath, "Right Child Path"));
    updateValueInFileAVL(folder + "/" + leftChildPath, "Height", to_string(leftHeight));

    return leftChildPath;
}
string insertNodeAVL(const string& folder, const string& rootPath, const string& data) {
    // Dynamically count the number of files in the branch folder
    size_t fileCount = 0;
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (fs::is_regular_file(entry)) {
            fileCount++;
        }
    }

    if (rootPath == "None") {
        // Create a new node file when we reach a null position
        string newFileName = "Node" + to_string(fileCount + 1) + ".txt";
        createNodeFileAVL(folder, newFileName, data, "None", "None", "None", 0);
        return newFileName;
    }

    string rootData = getValueFromFileAVL(folder + "/" + rootPath, "Data");
    string leftChildPath = getValueFromFileAVL(folder + "/" + rootPath, "Left Child Path");
    string rightChildPath = getValueFromFileAVL(folder + "/" + rootPath, "Right Child Path");

    if (data < rootData) {
        // Insert into the left subtree if the data is less than the root data
        string newLeftChildPath = insertNodeAVL(folder, leftChildPath, data);
        updateValueInFileAVL(folder + "/" + rootPath, "Left Child Path", newLeftChildPath);
        updateValueInFileAVL(folder + "/" + newLeftChildPath, "Parent Node Path", rootPath);
    }
    else {
        // Insert into the right subtree if the data is greater or equal to the root data (handling duplicates)
        string newRightChildPath = insertNodeAVL(folder, rightChildPath, data);
        updateValueInFileAVL(folder + "/" + rootPath, "Right Child Path", newRightChildPath);
        updateValueInFileAVL(folder + "/" + newRightChildPath, "Parent Node Path", rootPath);
    }

    // Update height and check balance factor after insertion
    int newHeight = calculateHeightAVL(folder,
        getValueFromFileAVL(folder + "/" + rootPath, "Left Child Path"),
        getValueFromFileAVL(folder + "/" + rootPath, "Right Child Path"));
    updateValueInFileAVL(folder + "/" + rootPath, "Height", to_string(newHeight));

    int balanceFactor = calculateBalanceFactorAVL(folder,
        getValueFromFileAVL(folder + "/" + rootPath, "Left Child Path"),
        getValueFromFileAVL(folder + "/" + rootPath, "Right Child Path"));

    // Perform rotations if the balance factor is violated
    if (balanceFactor > 1) {
        if (data < getValueFromFileAVL(folder + "/" + leftChildPath, "Data")) {
            return rightRotateAVL(folder, rootPath);
        }
        else {
            string newLeftChildPath = leftRotateAVL(folder, leftChildPath);
            updateValueInFileAVL(folder + "/" + rootPath, "Left Child Path", newLeftChildPath);
            return rightRotateAVL(folder, rootPath);
        }
    }
    else if (balanceFactor < -1) {
        if (data >= getValueFromFileAVL(folder + "/" + rightChildPath, "Data")) {
            return leftRotateAVL(folder, rootPath);
        }
        else {
            string newRightChildPath = rightRotateAVL(folder, rightChildPath);
            updateValueInFileAVL(folder + "/" + rootPath, "Right Child Path", newRightChildPath);
            return leftRotateAVL(folder, rootPath);
        }
    }

    return rootPath;
}
// Function to read node data from a file
void getNodeDataRBAVL(const string& filePath, string& data) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filePath << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.find("Data: ") == 0) {
            data = line.substr(6);
        }
    }
    file.close();
}

// Function to recreate the AVL tree after a deletion
void recreateAVLTree(const string& folderName) {
    Vector<string> remainingData;

    // Read data from all remaining files
    for (const auto& entry : fs::directory_iterator(folderName)) {
        string data;
        getNodeDataRBAVL(entry.path().string(), data);
        remainingData.push_back(data);

        // Delete the file as we will recreate all nodes
        deleteFileAVL(entry.path().string());
    }

    // Rebuild the AVL tree
    string rootPath = "None";
    int fileCounter = 1;
    for (const string& data : remainingData) {
        rootPath = insertNodeAVL(folderName, rootPath, data);
    }

    cout << "AVL tree rebuilt successfully after deletion." << endl;
}

// Function to delete a node by data
void deleteNodeAVL(const string& folderName, const string& dataToDelete) {
    for (const auto& entry : fs::directory_iterator(folderName)) {
        string data;
        getNodeDataRBAVL(entry.path().string(), data);

        if (data == dataToDelete) {
            // Delete the file
            deleteFileAVL(entry.path().string());

            // Recreate the AVL tree
            recreateAVLTree(folderName);
            return;
        }
    }

    cout << "Data not found in any files." << endl;
}

string currentBranchFolder; // To track the current active branch folder
Vector<string> branches;

void displayAllBranches() {
    if (branches.getSize() == 0) {
        cout << "No branches available." << endl;
        return;
    }

    cout << "All branches:" << endl;
    for (size_t i = 0; i < branches.getSize(); ++i) {
        cout << "- " << branches[i] << endl;
    }
}
// Existing create branch function remains unchanged
void createBranchAVL(const string& branchName, const string& repoFolder) {
    string branchFolder = repoFolder + "_" + branchName;

    if (fs::exists(branchFolder)) {
        cerr << "Error: Branch '" << branchName << "' already exists." << endl;
        return;
    }

    try {
        fs::create_directory(branchFolder);
        for (const auto& entry : fs::directory_iterator(repoFolder)) {
            const auto& srcPath = entry.path();
            auto destPath = branchFolder + "/" + srcPath.filename().string();
            if (fs::is_directory(srcPath)) {
                fs::copy(srcPath, destPath, fs::copy_options::recursive);
            }
            else {
                fs::copy(srcPath, destPath);
            }
        }
        branches.push_back(branchName);
        cout << "Branch '" << branchName << "' created successfully." << endl;
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Error: Unable to create branch. " << e.what() << endl;
    }
}
// Function to check if a branch exists
bool branchExistsAVL(const string& branchName) {
    return fs::exists(branchName) && fs::is_directory(branchName);
}

// Function to delete a branch
void deleteBranchAVL(const string& branchName) {
    if (!branchExistsAVL(branchName)) {
        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
        return;
    }

    // Remove the branch and all its contents
    try {
        fs::remove_all(branchName);
        cout << "Branch '" << branchName << "' and all its contents have been deleted successfully." << endl;
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Error: Unable to delete branch '" << branchName << "'. " << e.what() << endl;
    }
}
// Function to handle commit command
void handleCommitCommand(const string& currentBranchFolder, const string& folderName) {
    string message;
    cout << "Enter commit message: ";
    cin.ignore(); // Clear input buffer
    getline(cin, message);

    // Create a commit object
    Commit newCommit(message, currentBranchFolder);

    // Save commit information
    newCommit.saveCommitInfo(folderName);

    // Create a snapshot of the current branch
    newCommit.createCommitSnapshot(currentBranchFolder, folderName);

    cout << "Commit created successfully. Commit Hash: " << newCommit.getCommitHash() << endl;
}
//void switchBranchAVL(const string& branchName, const string& repoFolder) {
//    string branchFolder = repoFolder + "_" + branchName;
//
//    if (!fs::exists(branchFolder)) {
//        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
//        return;
//    }
//
//    currentBranchFolder = branchFolder;
//    cout << "Switched to branch '" << branchName << "'." << endl;
//
//}
void switchBranchAVL(const string& branchName, const string& repoFolder) {
    if (branchName == "main") {
        currentBranchFolder = repoFolder;
        cout << "Switched to the main branch ('" << repoFolder << "')." << endl;
        return;
    }

    string branchFolder = repoFolder + "_" + branchName;
    if (!fs::exists(branchFolder)) {
        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
        return;
    }

    currentBranchFolder = branchFolder;
    cout << "Switched to branch '" << branchName << "'." << endl;
}

void displayCurrentBranchAVL(const string& currentBranch) {
    if (!currentBranch.empty()) {
        cout << "You are currently on the branch: " << currentBranch << endl;
    }
    else {
        cout << "No branch is currently active." << endl;
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void createFolderRB(const string& folderName) {
    if (!fs::exists(folderName)) {
        fs::create_directory(folderName);
    }
}

void deleteFileRB(const string& filePath) {
    if (fs::exists(filePath)) {
        fs::remove(filePath);
    }
    else {
        cerr << "Error: File " << filePath << " not found for deletion!" << endl;
    }
}

// Function to read node data from a file
void getNodeDataRB(const string& filePath, string& data) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filePath << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.find("Data: ") == 0) {
            data = line.substr(6);
        }
    }
    file.close();
}

void updateValueInFileRB(const string& filePath, const string& key, const string& newValue) {
    ifstream file(filePath);
    stringstream buffer;
    string line;

    while (getline(file, line)) {
        if (line.find(key + ":") != string::npos) {
            line = key + ": " + newValue;
        }
        buffer << line << "\n";
    }
    file.close();

    ofstream outFile(filePath);
    outFile << buffer.str();
    outFile.close();
}

// Function to read a value from a node file
string getValueFromFileRB(const string& filePath, const string& key) {
    ifstream file(filePath);
    string line, value;
    while (getline(file, line)) {
        if (line.find(key + ":") != string::npos) {
            value = line.substr(line.find(":") + 2); // Extract value after ": "
            break;
        }
    }
    file.close();
    return value;
}

int calculateHeightRB(const string& folder, const string& leftChildPath, const string& rightChildPath) {
    int leftHeight = (leftChildPath == "None") ? -1 : stoi(getValueFromFileRB(folder + "/" + leftChildPath, "Height"));
    int rightHeight = (rightChildPath == "None") ? -1 : stoi(getValueFromFileRB(folder + "/" + rightChildPath, "Height"));
    return max(leftHeight, rightHeight) + 1;
}

int calculateBalanceFactorRB(const string& folder, const string& leftChildPath, const string& rightChildPath) {
    int leftHeight = (leftChildPath == "None") ? -1 : stoi(getValueFromFileRB(folder + "/" + leftChildPath, "Height"));
    int rightHeight = (rightChildPath == "None") ? -1 : stoi(getValueFromFileRB(folder + "/" + rightChildPath, "Height"));
    return leftHeight - rightHeight;
}

string leftRotateRB(const string& folder, const string& rootPath) {
    string rightChildPath = getValueFromFileRB(folder + "/" + rootPath, "Right Child Path");
    string rightLeftChildPath = getValueFromFileRB(folder + "/" + rightChildPath, "Left Child Path");

    updateValueInFileRB(folder + "/" + rootPath, "Right Child Path", rightLeftChildPath);
    updateValueInFileRB(folder + "/" + rightChildPath, "Left Child Path", rootPath);

    if (rightLeftChildPath != "None") {
        updateValueInFileRB(folder + "/" + rightLeftChildPath, "Parent Node Path", rootPath);
    }
    updateValueInFileRB(folder + "/" + rootPath, "Parent Node Path", rightChildPath);

    int rootHeight = calculateHeightRB(folder,
        getValueFromFileRB(folder + "/" + rootPath, "Left Child Path"),
        getValueFromFileRB(folder + "/" + rootPath, "Right Child Path"));
    updateValueInFileRB(folder + "/" + rootPath, "Height", to_string(rootHeight));

    int rightHeight = calculateHeightRB(folder,
        getValueFromFileRB(folder + "/" + rightChildPath, "Left Child Path"),
        getValueFromFileRB(folder + "/" + rightChildPath, "Right Child Path"));
    updateValueInFileRB(folder + "/" + rightChildPath, "Height", to_string(rightHeight));

    return rightChildPath;
}

string rightRotateRB(const string& folder, const string& rootPath) {
    string leftChildPath = getValueFromFileRB(folder + "/" + rootPath, "Left Child Path");
    string leftRightChildPath = getValueFromFileRB(folder + "/" + leftChildPath, "Right Child Path");

    updateValueInFileRB(folder + "/" + rootPath, "Left Child Path", leftRightChildPath);
    updateValueInFileRB(folder + "/" + leftChildPath, "Right Child Path", rootPath);

    if (leftRightChildPath != "None") {
        updateValueInFileRB(folder + "/" + leftRightChildPath, "Parent Node Path", rootPath);
    }
    updateValueInFileRB(folder + "/" + rootPath, "Parent Node Path", leftChildPath);

    int rootHeight = calculateHeightRB(folder,
        getValueFromFileRB(folder + "/" + rootPath, "Left Child Path"),
        getValueFromFileRB(folder + "/" + rootPath, "Right Child Path"));
    updateValueInFileRB(folder + "/" + rootPath, "Height", to_string(rootHeight));

    int leftHeight = calculateHeightRB(folder,
        getValueFromFileRB(folder + "/" + leftChildPath, "Left Child Path"),
        getValueFromFileRB(folder + "/" + leftChildPath, "Right Child Path"));
    updateValueInFileRB(folder + "/" + leftChildPath, "Height", to_string(leftHeight));

    return leftChildPath;
}

// Function to create a node file
void createNodeFileRB(const string& folder, const string& fileName, const string& data,
    const string& parentPath, const string& leftChildPath,
    const string& rightChildPath, int height, const string& color) {

    // Open the file for writing
    ofstream file(folder + "/" + fileName);

    if (file.is_open()) {
        // Write all necessary node information to the file
        file << "Data: " << data << endl;
        file << "Parent Node Path: " << parentPath << endl;
        file << "Left Child Path: " << leftChildPath << endl;
        file << "Right Child Path: " << rightChildPath << endl;
        file << "Height: " << height << endl;
        file << "Color: " << color << endl;

        // Close the file after writing
        file.close();
    }
    else {
        cerr << "Unable to create file: " << fileName << endl;
    }
}

string insertNodeRB(const string& folder, const string& rootPath, const string& data) {
    size_t fileCount = 0;
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (fs::is_regular_file(entry)) {
            fileCount++;
        }
    }

    if (rootPath == "None") {
        string newFileName = "Node" + to_string(fileCount + 1) + ".txt";
        createNodeFileRB(folder, newFileName, data, "None", "None", "None", 0, "Red");
        return newFileName;
    }

    string rootData = getValueFromFileRB(folder + "/" + rootPath, "Data");
    string leftChildPath = getValueFromFileRB(folder + "/" + rootPath, "Left Child Path");
    string rightChildPath = getValueFromFileRB(folder + "/" + rootPath, "Right Child Path");

    if (data < rootData) {
        string newLeftChildPath = insertNodeRB(folder, leftChildPath, data);
        updateValueInFileRB(folder + "/" + rootPath, "Left Child Path", newLeftChildPath);
        updateValueInFileRB(folder + "/" + newLeftChildPath, "Parent Node Path", rootPath);
    }
    else {
        string newRightChildPath = insertNodeRB(folder, rightChildPath, data);
        updateValueInFileRB(folder + "/" + rootPath, "Right Child Path", newRightChildPath);
        updateValueInFileRB(folder + "/" + newRightChildPath, "Parent Node Path", rootPath);
    }

    int balanceFactor = calculateBalanceFactorRB(folder, leftChildPath, rightChildPath);
    if (balanceFactor > 1) {
        if (calculateBalanceFactorRB(folder, getValueFromFileRB(folder + "/" + leftChildPath, "Left Child Path"), getValueFromFileRB(folder + "/" + leftChildPath, "Right Child Path")) < 0) {
            leftRotateRB(folder, leftChildPath);
        }
        return rightRotateRB(folder, rootPath);
    }

    if (balanceFactor < -1) {
        if (calculateBalanceFactorRB(folder, getValueFromFileRB(folder + "/" + rightChildPath, "Left Child Path"), getValueFromFileRB(folder + "/" + rightChildPath, "Right Child Path")) > 0) {
            rightRotateRB(folder, rightChildPath);
        }
        return leftRotateRB(folder, rootPath);
    }

    int rootHeight = calculateHeightRB(folder, leftChildPath, rightChildPath);
    updateValueInFileRB(folder + "/" + rootPath, "Height", to_string(rootHeight));

    return rootPath;
}


// Function to recreate the AVL tree after a deletion
void recreateRBTree(const string& folderName) {
    Vector<string> remainingData;

    // Read data from all remaining files
    for (const auto& entry : fs::directory_iterator(folderName)) {
        string data;
        getNodeDataRB(entry.path().string(), data);
        remainingData.push_back(data);

        // Delete the file as we will recreate all nodes
        deleteFileRB(entry.path().string());
    }

    // Rebuild the AVL tree
    string rootPath = "None";
    int fileCounter = 1;
    for (const string& data : remainingData) {
        rootPath = insertNodeRB(folderName, rootPath, data);
    }

    cout << "Red Black tree rebuilt successfully after deletion." << endl;
}
//
//// Function to recreate the Red-Black Tree after deletion
//void recreateRedBlackTree(const string& folderName) {
//    vector<string> remainingData;
//
//    // Read data from all remaining files
//    for (const auto& entry : fs::directory_iterator(folderName)) {
//        ifstream file(entry.path());
//        if (file.is_open()) {
//            string line;
//            while (getline(file, line)) {
//                if (line.find("Data: ") == 0) {
//                    string data = line.substr(6);
//                    remainingData.push_back(data);
//                    // Don't break - read all data entries in the file
//                }
//            }
//        }
//    }
//
//    // Delete all existing files
//    for (const auto& entry : fs::directory_iterator(folderName)) {
//        deleteFileRB(entry.path());
//    }
//
//    // Rebuild the Red-Black Tree
//    string rootPath = "None";
//    for (const string& data : remainingData) {
//        rootPath = insertNodeRB(folderName, rootPath, data);
//    }
//
//    cout << "Red-Black tree rebuilt successfully after deletion." << endl;
//}

// Function to delete a node by data
void deleteNodeRB(const string& folderName, const string& dataToDelete) {
    for (const auto& entry : fs::directory_iterator(folderName)) {
        string data;
        getNodeDataRB(entry.path().string(), data);

        if (data == dataToDelete) {
            // Delete the file
            deleteFileRB(entry.path().string());

            // Recreate the AVL tree
            recreateRBTree(folderName);
            return;
        }
    }

    cout << "Data not found in any files." << endl;
}

string currentBranchFolderRB; // To track the current active branch folder

// Functions for branching remain the same as in the AVL tree implementation
void createBranchRB(const string& branchName, const string& repoFolder) {
    string branchFolder = repoFolder + "_" + branchName;

    if (fs::exists(branchFolder)) {
        cerr << "Error: Branch '" << branchName << "' already exists." << endl;
        return;
    }

    try {
        fs::create_directory(branchFolder);
        for (const auto& entry : fs::directory_iterator(repoFolder)) {
            const auto& srcPath = entry.path();
            auto destPath = branchFolder + "/" + srcPath.filename().string();
            if (fs::is_directory(srcPath)) {
                fs::copy(srcPath, destPath, fs::copy_options::recursive);
            }
            else {
                fs::copy(srcPath, destPath);
            }
        }
        branches.push_back(branchName);
        cout << "Branch '" << branchName << "' created successfully." << endl;
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Error: Unable to create branch. " << e.what() << endl;
    }
}

void switchBranchRB(const string& branchName, const string& repoFolder) {
    if (branchName == "main") {
        currentBranchFolderRB = repoFolder;
        cout << "Switched to the main branch ('" << repoFolder << "')." << endl;
        return;
    }

    string branchFolder = repoFolder + "_" + branchName;
    if (!fs::exists(branchFolder)) {
        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
        return;
    }

    currentBranchFolderRB = branchFolder;
    cout << "Switched to branch '" << branchName << "'." << endl;
}

void displayCurrentBranchRB(const string& currentBranch) {
    if (!currentBranch.empty()) {
        cout << "You are currently on the branch: " << currentBranch << endl;
    }
    else {
        cout << "No branch is currently active." << endl;
    }
}

// Function to check if a branch exists
bool branchExistsRB(const string& branchName) {
    return fs::exists(branchName) && fs::is_directory(branchName);
}

// Function to delete a branch
void deleteBranchRB(const string& branchName) {
    if (!branchExistsRB(branchName)) {
        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
        return;
    }

    // Remove the branch and all its contents
    try {
        fs::remove_all(branchName);
        cout << "Branch '" << branchName << "' and all its contents have been deleted successfully." << endl;
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Error: Unable to delete branch '" << branchName << "'. " << e.what() << endl;
    }
}
// Function to merge the source branch into the target branch
void mergeBranchesRB(const string& sourceBranch, const string& targetBranch, const string& repoFolder) {
    string sourceBranchFolder = repoFolder + "_" + sourceBranch;
    string targetBranchFolder = repoFolder + "_" + targetBranch;

    // Check if both branches exist
    if (!fs::exists(sourceBranchFolder)) {
        cerr << "Error: Source branch '" << sourceBranch << "' does not exist." << endl;
        return;
    }
    if (!fs::exists(targetBranchFolder)) {
        cerr << "Error: Target branch '" << targetBranch << "' does not exist." << endl;
        return;
    }

    // Read the content of the source branch and copy it to the target branch
    for (const auto& entry : fs::directory_iterator(sourceBranchFolder)) {
        if (entry.is_regular_file()) {
            string sourceFilePath = entry.path().string();
            string targetFilePath = targetBranchFolder + "/" + entry.path().filename().string();

            // Copy the file content from source to target branch
            ifstream srcFile(sourceFilePath);
            ofstream tgtFile(targetFilePath, ios::app); // Append mode

            if (!srcFile.is_open() || !tgtFile.is_open()) {
                cerr << "Error: Unable to open source or target file for merging." << endl;
                return;
            }

            string line;
            while (getline(srcFile, line)) {
                tgtFile << line << endl;
            }

            srcFile.close();
            tgtFile.close();
        }
    }

    cout << "Branch '" << sourceBranch << "' merged into '" << targetBranch << "' successfully." << endl;
}

int validateNodeColorsRB(const string& folder, const string& nodePath) {
    // Base case: null node
    if (nodePath == "None") {
        return 1; // Black height of null node is 1
    }

    string parentPath = getValueFromFileRB(folder + "/" + nodePath, "Parent Node Path");
    string leftChildPath = getValueFromFileRB(folder + "/" + nodePath, "Left Child Path");
    string rightChildPath = getValueFromFileRB(folder + "/" + nodePath, "Right Child Path");
    string nodeColor = getValueFromFileRB(folder + "/" + nodePath, "Color");

    // Validate left and right subtrees
    int leftBlackHeight = validateNodeColorsRB(folder, leftChildPath);
    int rightBlackHeight = validateNodeColorsRB(folder, rightChildPath);

    // Ensure black height is consistent
    if (leftBlackHeight != rightBlackHeight) {
        cerr << "Black height mismatch in node: " << nodePath << endl;
    }

    // Check for consecutive red nodes
    if (nodeColor == "Red" && parentPath != "None") {
        string parentColor = getValueFromFileRB(folder + "/" + parentPath, "Color");

        if (parentColor == "Red") {
            // Resolve red-red violation by changing color of one of the nodes
            // Preferably recolor the parent to black
            updateValueInFileRB(folder + "/" + parentPath, "Color", "Black");
            cerr << "Corrected red-red violation: Changed parent " << parentPath << " to black" << endl;
        }
    }

    // Ensure root is always black
    if (parentPath == "None") {
        updateValueInFileRB(folder + "/" + nodePath, "Color", "Black");
        return 2; // Root is a black node
    }

    // Black height calculation
    return (nodeColor == "Black") ? leftBlackHeight + 1 : leftBlackHeight;
}

void checkColorRB(const string& folder) {
    Vector<string> nodeFiles;

    // Collect all node files
    for (const auto& entry : fs::directory_iterator(folder)) {
        if (fs::is_regular_file(entry)) {
            nodeFiles.push_back(entry.path().filename().string());
        }
    }

    // First, find the root node (the one with no parent)
    string rootPath = "None";
    for (const string& fileName : nodeFiles) {
        string parentPath = getValueFromFileRB(folder + "/" + fileName, "Parent Node Path");
        if (parentPath == "None") {
            rootPath = fileName;
            break;
        }
    }

    if (rootPath == "None") {
        cerr << "No root node found!" << endl;
        return;
    }

    // Start color validation from root
    validateNodeColorsRB(folder, rootPath);

    cout << "Color validation and correction complete." << endl;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// B-Tree Order (maximum number of children)
const int B_TREE_ORDER = 4;

// Function to delete a file
void deleteFileBT(const string& filePath) {
    if (fs::exists(filePath)) {
        fs::remove(filePath);
    }
    else {
        cerr << "Error: File " << filePath << " not found for deletion!" << endl;
    }
}

// Function to create a folder if it doesn't exist
void createFolderBT(const string& folderName) {
    if (!fs::exists(folderName)) {
        fs::create_directory(folderName);
    }
}

void createNodeFileBT(const string& folder, const string& fileName,
    const Vector<string>& keys,
    const Vector<string>& childPaths,
    const string& parentPath) {
    ofstream file(folder + "/" + fileName);
    if (file.is_open()) {
        // Write keys
        file << "Keys: ";
        for (int i = 0; i < keys.getSize(); ++i) {
            file << keys[i] << (i < keys.getSize() - 1 ? "," : "");
        }
        file << endl;

        // Write child paths
        file << "Children: ";
        for (int i = 0; i < childPaths.getSize(); ++i) {
            file << childPaths[i] << (i < childPaths.getSize() - 1 ? "," : "");
        }
        file << endl;

        file << "Parent: " << parentPath << endl;
        file.close();
    }
    else {
        cerr << "Unable to create file: " << fileName << endl;
    }
}

// Function to read keys from a node file
Vector<string> readKeysFromFileBT(const string& filePath) {
    Vector<string> keys;
    ifstream file(filePath);
    string line, keyStr;
    while (getline(file, line)) {
        if (line.find("Keys: ") == 0) {
            stringstream ss(line.substr(6));
            while (getline(ss, keyStr, ',')) {
                keys.push_back(keyStr);
            }
            break;
        }
    }
    file.close();
    return keys;
}

// Function to read child paths from a node file
Vector<string> readChildrenFromFileBT(const string& filePath) {
    Vector<string> children;
    ifstream file(filePath);
    string line, childStr;
    while (getline(file, line)) {
        if (line.find("Children: ") == 0) {
            stringstream ss(line.substr(10));
            while (getline(ss, childStr, ',')) {
                children.push_back(childStr);
            }
            break;
        }
    }
    file.close();
    return children;
}

// Split a node when it becomes too large
string splitNodeBT(const string& folder, const string& nodePath, const string& parentPath) {
    Vector<string> keys = readKeysFromFileBT(folder + "/" + nodePath);
    Vector<string> children = readChildrenFromFileBT(folder + "/" + nodePath);
    int midIndex = keys.getSize() / 2;

    // Create left child
    string leftChildName = "Node_" + to_string(keys.getSize()) + "_left.txt";
    Vector<string> leftKeys, leftChildren;
    for (int i = 0; i < midIndex; ++i) {
        leftKeys.push_back(keys[i]);
        if (i < children.getSize()) leftChildren.push_back(children[i]);
    }
    createNodeFileBT(folder, leftChildName, leftKeys, leftChildren, nodePath);

    // Create right child
    string rightChildName = "Node_" + to_string(keys.getSize()) + "_right.txt";
    Vector<string> rightKeys, rightChildren;
    for (int i = midIndex + 1; i < keys.getSize(); ++i) {
        rightKeys.push_back(keys[i]);
        if (i < children.getSize()) rightChildren.push_back(children[i]);
    }
    createNodeFileBT(folder, rightChildName, rightKeys, rightChildren, nodePath);

    // Prepare parent node
    Vector<string> parentKeys, parentChildren;
    parentKeys.push_back(keys[midIndex]);
    parentChildren.push_back(leftChildName);
    parentChildren.push_back(rightChildName);

    // If parent is None, create a new root
    if (parentPath == "None") {
        string newRootName = "Root_" + to_string(keys.getSize()) + ".txt";
        createNodeFileBT(folder, newRootName, parentKeys, parentChildren, "None");
        deleteFileBT(folder + "/" + nodePath);
        return newRootName;
    }
    else {
        // Update parent node
        Vector<string> parentNodeKeys = readKeysFromFileBT(folder + "/" + parentPath);
        Vector<string> parentNodeChildren = readChildrenFromFileBT(folder + "/" + parentPath);

        // Insert the median key into parent
        auto it = std::lower_bound(parentNodeKeys.begin(), parentNodeKeys.end(), keys[midIndex]);
        int index = it - parentNodeKeys.begin();
        parentNodeKeys.push_back(keys[midIndex]);
        parentNodeChildren.push_back(leftChildName);
        parentNodeChildren.push_back(rightChildName);

        // Update the parent node file
        createNodeFileBT(folder, parentPath, parentNodeKeys, parentNodeChildren, "None");
        deleteFileBT(folder + "/" + nodePath);
        return parentPath;
    }
}

// Insert a key into the B-Tree
string insertNodeBT(const string& folder, const string& rootPath, const string& data) {
    // If root is None, create the first node
    if (rootPath == "None") {
        size_t fileCount = 0;
        for (const auto& entry : fs::directory_iterator(folder)) {
            if (fs::is_regular_file(entry)) fileCount++;
        }

        string newFileName = "Node" + to_string(fileCount + 1) + ".txt";
        Vector<string> keys, children;
        keys.push_back(data);
        createNodeFileBT(folder, newFileName, keys, children, "None");
        return newFileName;
    }

    // Find the appropriate leaf node for insertion
    string currentNodePath = rootPath;
    while (true) {
        Vector<string> keys = readKeysFromFileBT(folder + "/" + currentNodePath);
        Vector<string> children = readChildrenFromFileBT(folder + "/" + currentNodePath);

        // If leaf node (no children)
        if (children.getSize() == 0) {
            // Insert key in sorted order
            keys.push_back(data);
            std::sort(keys.begin(), keys.end());

            // If node exceeds B-Tree order, split
            if (keys.getSize() >= B_TREE_ORDER) {
                return splitNodeBT(folder, currentNodePath, "None");
            }

            // Update node file with new keys
            createNodeFileBT(folder, currentNodePath, keys, children, "None");
            return rootPath;
        }
        else {
            // Traverse to appropriate child
            int insertIndex = 0;
            while (insertIndex < keys.getSize() && data > keys[insertIndex]) {
                insertIndex++;
            }
            currentNodePath = children[insertIndex];
        }
    }
}

// Function to traverse the B-Tree and collect all keys
void collectKeysBT(const string& folder, const string& nodePath, Vector<string>& keys) {
    if (nodePath == "None") return;

    Vector<string> nodeKeys = readKeysFromFileBT(folder + "/" + nodePath);
    Vector<string> children = readChildrenFromFileBT(folder + "/" + nodePath);

    for (int i = 0; i < nodeKeys.getSize(); ++i) {
        keys.push_back(nodeKeys[i]);
    }

    for (int i = 0; i < children.getSize(); ++i) {
        collectKeysBT(folder, children[i], keys);
    }
}

// Delete a node by data
void deleteNodeBT(const string& folderName, const string& dataToDelete) {
    for (const auto& entry : fs::directory_iterator(folderName)) {
        Vector<string> keys = readKeysFromFileBT(entry.path().string());
        auto it = std::find(keys.begin(), keys.end(), dataToDelete);

        if (it != keys.end()) {
            keys.removeAt(it - keys.begin());
            Vector<string> children = readChildrenFromFileBT(entry.path().string());

            // Update the node file
            createNodeFileBT(folderName, entry.path().filename().string(), keys, children, "None");

            cout << "Data deleted successfully." << endl;
            return;
        }
    }

    cout << "Data not found in any files." << endl;
}

// Branch and repository management (similar to original implementation)
string currentBranchFolderBT;

void createBranchBT(const string& branchName, const string& repoFolder) {
    string branchFolder = repoFolder + "_" + branchName;

    if (fs::exists(branchFolder)) {
        cerr << "Error: Branch '" << branchName << "' already exists." << endl;
        return;
    }

    try {
        fs::create_directory(branchFolder);
        for (const auto& entry : fs::directory_iterator(repoFolder)) {
            const auto& srcPath = entry.path();
            auto destPath = branchFolder + "/" + srcPath.filename().string();
            if (fs::is_directory(srcPath)) {
                fs::copy(srcPath, destPath, fs::copy_options::recursive);
            }
            else {
                fs::copy(srcPath, destPath);
            }
        }
        branches.push_back(branchName);
        cout << "Branch '" << branchName << "' created successfully." << endl;
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Error: Unable to create branch. " << e.what() << endl;
    }
}

void switchBranchBT(const string& branchName, const string& repoFolder) {
    if (branchName == "main") {
        currentBranchFolderBT = repoFolder;
        cout << "Switched to the main branch ('" << repoFolder << "')." << endl;
        return;
    }

    string branchFolder = repoFolder + "_" + branchName;
    if (!fs::exists(branchFolder)) {
        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
        return;
    }

    currentBranchFolderBT = branchFolder;
    cout << "Switched to branch '" << branchName << "'." << endl;
}

void displayCurrentBranchBT(const string& currentBranch) {
    if (!currentBranch.empty()) {
        cout << "You are currently on the branch: " << currentBranch << endl;
    }
    else {
        cout << "No branch is currently active." << endl;
    }
}

// Function to check if a branch exists
bool branchExistsBT(const string& branchName) {
    return fs::exists(branchName) && fs::is_directory(branchName);
}

// Function to delete a branch
void deleteBranchBT(const string& branchName) {
    if (!branchExistsBT(branchName)) {
        cerr << "Error: Branch '" << branchName << "' does not exist." << endl;
        return;
    }

    // Remove the branch and all its contents
    try {
        fs::remove_all(branchName);
        cout << "Branch '" << branchName << "' and all its contents have been deleted successfully." << endl;
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Error: Unable to delete branch '" << branchName << "'. " << e.what() << endl;
    }
}
// Function to merge the source branch into the target branch
void mergeBranchesBT(const string& sourceBranch, const string& targetBranch, const string& repoFolder) {
    string sourceBranchFolder = repoFolder + "_" + sourceBranch;
    string targetBranchFolder = repoFolder + "_" + targetBranch;

    // Check if both branches exist
    if (!fs::exists(sourceBranchFolder)) {
        cerr << "Error: Source branch '" << sourceBranch << "' does not exist." << endl;
        return;
    }
    if (!fs::exists(targetBranchFolder)) {
        cerr << "Error: Target branch '" << targetBranch << "' does not exist." << endl;
        return;
    }

    // Read the content of the source branch and copy it to the target branch
    for (const auto& entry : fs::directory_iterator(sourceBranchFolder)) {
        if (entry.is_regular_file()) {
            string sourceFilePath = entry.path().string();
            string targetFilePath = targetBranchFolder + "/" + entry.path().filename().string();

            // Copy the file content from source to target branch
            ifstream srcFile(sourceFilePath);
            ofstream tgtFile(targetFilePath, ios::app); // Append mode

            if (!srcFile.is_open() || !tgtFile.is_open()) {
                cerr << "Error: Unable to open source or target file for merging." << endl;
                return;
            }

            string line;
            while (getline(srcFile, line)) {
                tgtFile << line << endl;
            }

            srcFile.close();
            tgtFile.close();
        }
    }

    cout << "Branch '" << sourceBranch << "' merged into '" << targetBranch << "' successfully." << endl;
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class CommitMessageHandler {
public:
    enum class ActionType {
        CHANGE,
        DELETE,
        SELECT,
        RANGE_DELETE,
        RANGE_UPDATE,
        UNKNOWN
    };

    struct CommitAction {
        ActionType type;
        string column;
        string oldValue;
        string newValue;
        string startRange;
        string endRange;
        string pattern;
    };

    static CommitAction parseCommitMessage(const string& message) {
        CommitAction action;
        action.type = ActionType::UNKNOWN;

        // Regex patterns for different commit message types
        vector<pair<regex, function<void(CommitAction&, const smatch&)>>> patterns =
        {

            // Regex to match change patterns like "change all ages which are '73' to '31'"
                {
                    regex(R"(change\s+all\s+(\w+)\s+which\s+are\s+'([^']+)'\s+to\s+'([^']+)')"),
                    [](CommitAction& action, const smatch& matches) {
                        action.type = ActionType::CHANGE;
                        action.newValue = matches[1];
                        action.column = matches[2];
                        action.oldValue = matches[3];
                    }
                },
            // Change all records subject to 'Algo' where student name is 'Owais'
            {
                regex(R"(Update all records subject to\s+'([^']+)'\s+where\s+(\w+)\s+is\s+'([^']+)')"),
                [](CommitAction& action, const smatch& matches) {
                    action.type = ActionType::CHANGE;
                    action.newValue = matches[1];
                    action.column = matches[2];
                    action.oldValue = matches[3];
                }
            },
                        // Delete all records where student name is 'Owais'
                        {
                            regex(R"(Delete all records where\s+(\w+)\s+is\s+'([^']+)')"),
                            [](CommitAction& action, const smatch& matches) {
                                action.type = ActionType::DELETE;
                                action.column = matches[1];
                                action.oldValue = matches[2];
                            }
                        },
                    // Delete only the first record found where student name is 'Owais'
                    {
                        regex(R"(Delete only the first record found where\s+(\w+)\s+is\s+'([^']+)')"),
                        [](CommitAction& action, const smatch& matches) {
                            action.type = ActionType::DELETE;
                            action.column = matches[1];
                            action.oldValue = matches[2];
                            // You can add a flag to limit to first record if needed
                        }
                    },
                                // Select all records where name starts with 'O' and ends with 's'
                                {
                                    regex(R"(Select all records where\s+(\w+)\s+starts with\s+'([^']+)'\s+and\s+ends with\s+'([^']+)')"),
                                    [](CommitAction& action, const smatch& matches) {
                                        action.type = ActionType::SELECT;
                                        action.column = matches[1];
                                        action.pattern = "^" + string(matches[2]) + ".*" + string(matches[3]) + "$";
                                    }
                                },
                            // Select all records within roll numbers '21i-0066' to '21i-0226'
                            {
                                regex(R"(Select all records within\s+(\w+)\s+from\s+'([^']+)'\s+to\s+'([^']+)')"),
                                [](CommitAction& action, const smatch& matches) {
                                    action.type = ActionType::SELECT;
                                    action.column = matches[1];
                                    action.startRange = matches[2];
                                    action.endRange = matches[3];
                                }
                            },
                                        // Update a field for records within a roll number range
                                        {
                                            regex(R"(Update\s+(\w+)\s+to\s+'([^']+)'\s+for records within\s+(\w+)\s+from\s+'([^']+)'\s+to\s+'([^']+)')"),
                                            [](CommitAction& action, const smatch& matches) {
                                                action.type = ActionType::RANGE_UPDATE;
                                                action.column = matches[1];
                                                action.newValue = matches[2];
                                                action.startRange = matches[4];
                                                action.endRange = matches[5];
                                            }
                                        },
                                    // Delete records within a specific roll number range
                                    {
                                        regex(R"(Delete records within\s+(\w+)\s+from\s+'([^']+)'\s+to\s+'([^']+)')"),
                                        [](CommitAction& action, const smatch& matches) {
                                            action.type = ActionType::RANGE_DELETE;
                                            action.column = matches[1];
                                            action.startRange = matches[2];
                                            action.endRange = matches[3];
                                        }
                                    },
                                                // Select all records where roll numbers follow a pattern
                                                {
                                                    regex(R"(Select all records where\s+(\w+)\s+follows pattern\s+'([^']+)')"),
                                                    [](CommitAction& action, const smatch& matches) {
                                                        action.type = ActionType::SELECT;
                                                        action.column = matches[1];
                                                        action.pattern = matches[2];
                                                    }
                                                }
        };

        // Try to match against all patterns
        for (const auto& [pattern, handler] : patterns) {
            smatch matches;
            if (regex_search(message, matches, pattern)) {
                handler(action, matches);
                break;
            }
        }

        return action;
    }

    // Additional method to execute the parsed action
    static void executeCommitAction(const CommitAction& action, const string& csvFileName, const Vector<string>& headers) {
        // Implement logic for each action type
        switch (action.type) {
        case ActionType::CHANGE:
            executeChangeAction(action, csvFileName, headers);
            break;
        case ActionType::DELETE:
            executeDeleteAction(action, csvFileName, headers);
            break;
        case ActionType::SELECT:
            executeSelectAction(action, csvFileName, headers);
            break;
        case ActionType::RANGE_DELETE:
            executeRangeDeleteAction(action, csvFileName, headers);
            break;
        case ActionType::RANGE_UPDATE:
            executeRangeUpdateAction(action, csvFileName, headers);
            break;
        default:
            cout << "Unknown or unsupported commit action." << endl;
        }
    }

private:
    // Helper methods to implement each action type
    static void executeChangeAction(const CommitAction& action, const string& csvFileName, const Vector<string>& headers) {
        // Similar to previous implementation, but update all matching records
        string tempCsvFileName = csvFileName + ".temp";
        ifstream originalCsv(csvFileName);
        ofstream tempCsv(tempCsvFileName);

        if (!originalCsv.is_open() || !tempCsv.is_open()) {
            cerr << "Error opening files for CSV modification." << endl;
            return;
        }

        int columnIndex = findColumnIndex(headers, action.column);
        if (columnIndex == -1) {
            cout << "Column not found: " << action.column << endl;
            return;
        }

        string line;
        bool isFirstLine = true;
        while (getline(originalCsv, line)) {
            if (isFirstLine) {
                tempCsv << line << endl;
                isFirstLine = false;
                continue;
            }

            vector<string> row = splitCSVLine(line);
            if (row[columnIndex] == action.oldValue) {
                row[columnIndex] = action.newValue;
            }

            // Write row back to temp file
            for (size_t i = 0; i < row.size(); ++i) {
                tempCsv << row[i];
                if (i < row.size() - 1) tempCsv << ",";
            }
            tempCsv << endl;
        }

        originalCsv.close();
        tempCsv.close();

        // Replace original CSV with modified CSV
        fs::rename(tempCsvFileName, csvFileName);
        cout << "Change action completed successfully." << endl;
    }

    static void executeDeleteAction(const CommitAction& action, const string& csvFileName, const Vector<string>& headers) {
        string tempCsvFileName = csvFileName + ".temp";
        ifstream originalCsv(csvFileName);
        ofstream tempCsv(tempCsvFileName);

        if (!originalCsv.is_open() || !tempCsv.is_open()) {
            cerr << "Error opening files for CSV modification." << endl;
            return;
        }

        int columnIndex = findColumnIndex(headers, action.column);
        if (columnIndex == -1) {
            cout << "Column not found: " << action.column << endl;
            return;
        }

        string line;
        bool isFirstLine = true;
        bool firstRecordDeleted = false;

        while (getline(originalCsv, line)) {
            if (isFirstLine) {
                tempCsv << line << endl;
                isFirstLine = false;
                continue;
            }

            vector<string> row = splitCSVLine(line);

            // Check if this record matches the deletion criteria
            bool shouldDelete = (row[columnIndex] == action.oldValue);

            // For first record deletion, ensure we only delete the first match
            if (shouldDelete && firstRecordDeleted) {
                shouldDelete = false;
            }

            if (shouldDelete) {
                firstRecordDeleted = true;
                continue; // Skip writing this line
            }

            // Write row back to temp file
            for (size_t i = 0; i < row.size(); ++i) {
                tempCsv << row[i];
                if (i < row.size() - 1) tempCsv << ",";
            }
            tempCsv << endl;
        }

        originalCsv.close();
        tempCsv.close();

        // Replace original CSV with modified CSV
        fs::rename(tempCsvFileName, csvFileName);
        cout << "Delete action completed successfully." << endl;
    }

    static void executeSelectAction(const CommitAction& action, const string& csvFileName, const Vector<string>& headers) {
        int columnIndex = findColumnIndex(headers, action.column);
        if (columnIndex == -1) {
            cout << "Column not found: " << action.column << endl;
            return;
        }

        ifstream csvFile(csvFileName);
        string line;
        bool isFirstLine = true;
        vector<string> selectedRecords;

        while (getline(csvFile, line)) {
            if (isFirstLine) {
                selectedRecords.push_back(line); // Always include header
                isFirstLine = false;
                continue;
            }

            vector<string> row = splitCSVLine(line);
            bool matchesPattern = false;

            // Check different selection criteria
            if (!action.pattern.empty()) {
                // Regex pattern matching
                matchesPattern = regex_match(row[columnIndex], regex(action.pattern));
            }
            else if (!action.startRange.empty() && !action.endRange.empty()) {
                // Range matching
                matchesPattern = (row[columnIndex] >= action.startRange &&
                    row[columnIndex] <= action.endRange);
            }

            if (matchesPattern) {
                selectedRecords.push_back(line);
            }
        }

        // Print selected records
        for (const auto& record : selectedRecords) {
            cout << record << endl;
        }

        csvFile.close();
    }

    static void executeRangeDeleteAction(const CommitAction& action, const string& csvFileName, const Vector<string>& headers) {
        string tempCsvFileName = csvFileName + ".temp";
        ifstream originalCsv(csvFileName);
        ofstream tempCsv(tempCsvFileName);

        if (!originalCsv.is_open() || !tempCsv.is_open()) {
            cerr << "Error opening files for CSV modification." << endl;
            return;
        }

        int columnIndex = findColumnIndex(headers, action.column);
        if (columnIndex == -1) {
            cout << "Column not found: " << action.column << endl;
            return;
        }

        string line;
        bool isFirstLine = true;

        while (getline(originalCsv, line)) {
            if (isFirstLine) {
                tempCsv << line << endl;
                isFirstLine = false;
                continue;
            }

            vector<string> row = splitCSVLine(line);

            // Check if this record is within the range to be deleted
            bool shouldDelete = (row[columnIndex] >= action.startRange &&
                row[columnIndex] <= action.endRange);

            if (!shouldDelete) {
                // Write row back to temp file
                for (size_t i = 0; i < row.size(); ++i) {
                    tempCsv << row[i];
                    if (i < row.size() - 1) tempCsv << ",";
                }
                tempCsv << endl;
            }
        }

        originalCsv.close();
        tempCsv.close();

        // Replace original CSV with modified CSV
        fs::rename(tempCsvFileName, csvFileName);
        cout << "Range delete action completed successfully." << endl;
    }

    static void executeRangeUpdateAction(const CommitAction& action, const string& csvFileName, const Vector<string>& headers) {
        string tempCsvFileName = csvFileName + ".temp";
        ifstream originalCsv(csvFileName);
        ofstream tempCsv(tempCsvFileName);

        if (!originalCsv.is_open() || !tempCsv.is_open()) {
            cerr << "Error opening files for CSV modification." << endl;
            return;
        }

        int columnIndex = findColumnIndex(headers, action.column);
        if (columnIndex == -1) {
            cout << "Column not found: " << action.column << endl;
            return;
        }

        string line;
        bool isFirstLine = true;

        while (getline(originalCsv, line)) {
            if (isFirstLine) {
                tempCsv << line << endl;
                isFirstLine = false;
                continue;
            }

            vector<string> row = splitCSVLine(line);

            // Check if this record is within the range to be updated
            if (row[findColumnIndex(headers, "roll")] >= action.startRange &&
                row[findColumnIndex(headers, "roll")] <= action.endRange) {
                // Update the specified column
                row[columnIndex] = action.newValue;
            }

            // Write row back to temp file
            for (size_t i = 0; i < row.size(); ++i) {
                tempCsv << row[i];
                if (i < row.size() - 1) tempCsv << ",";
            }
            tempCsv << endl;
        }

        originalCsv.close();
        tempCsv.close();

        // Replace original CSV with modified CSV
        fs::rename(tempCsvFileName, csvFileName);
        cout << "Range update action completed successfully." << endl;
    }

    // Utility helper methods
    static int findColumnIndex(const Vector<string>& headers, const string& columnName) {
        for (int i = 0; i < headers.getSize(); ++i) {
            if (headers[i] == columnName) {
                return i;
            }
        }
        return -1;
    }

    static vector<string> splitCSVLine(const string& line) {
        vector<string> row;
        stringstream ss(line);
        string cell;
        while (getline(ss, cell, ',')) {
            row.push_back(cell);
        }
        return row;
    }
};

// Modify the existing handleCommitCommand function to use the new CommitMessageHandler
void handleCommitCommand(const string& currentBranchFolder, const string& folderName, const Vector<string>& headers, const string& csvFileName) {
    string message;
    cout << "Enter commit message: ";
    cin.ignore(); // Clear input buffer
    getline(cin, message);

    // Create a commit object
    Commit newCommit(message, currentBranchFolder);

    // Parse and execute the commit message
    CommitMessageHandler::CommitAction action = CommitMessageHandler::parseCommitMessage(message);
    CommitMessageHandler::executeCommitAction(action, csvFileName, headers);

    // Save commit information
    newCommit.saveCommitInfo(folderName);

    // Create a snapshot of the current branch
    newCommit.createCommitSnapshot(currentBranchFolder, folderName);

    cout << "Commit created successfully. Commit Hash: " << newCommit.getCommitHash() << endl;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int main() {
    string fileName;

    cout << "Enter the name of the CSV file: ";
    cin >> fileName;

    ifstream csvFile(fileName);
    if (!csvFile.is_open()) {
        cerr << "Error: Unable to open file." << endl;
        return 1;
    }

    string command;
    cout << "Enter 'init' to initialize repositories for all columns: ";
    cin >> command;

    if (command != "init") {
        cerr << "Error: Invalid command. Please enter 'init' to proceed." << endl;
        return 1;
    }


    int choicx = 0;
    cout << "Enter which tree you would like to initialise" << endl;
    cout << "1. AVL\n2. Red-Black\n3. B-Tree\nChoice : ";
    cin >> choicx;

    while (choicx < 1 || choicx>3) {
        cerr << "Invalid! Enter again : " << endl;
        cin >> choicx;
    }

    string headerLine;
    getline(csvFile, headerLine);
    stringstream headerStream(headerLine);

    Vector<string> headers;
    string header;
    while (getline(headerStream, header, ',')) {
        headers.push_back(header);
    }

    if (choicx == 1)
    {
        for (size_t i = 0; i < headers.getSize(); ++i) {
            string folderName = "repo" + to_string(i + 1);
            createFolderAVL(folderName);
        }
    }
    if (choicx == 2) {
        for (size_t i = 0; i < headers.getSize(); ++i) {
            string folderName = "repo" + to_string(i + 1);
            createFolderRB(folderName);
        }
    }
    if (choicx == 3) {
        for (size_t i = 0; i < headers.getSize(); ++i) {
            string folderName = "repo" + to_string(i + 1);
            createFolderBT(folderName);
        }
    }

    cout << "Repositories created successfully for all columns." << endl;

    int columnNumber;
    cout << "Enter the column number (starting from 1) for which the tree should be created: ";
    cin >> columnNumber;

    if (columnNumber < 1 || columnNumber > static_cast<int>(headers.getSize())) {
        cerr << "Error: Invalid column number." << endl;
        return 1;
    }

    Vector<string> columnData;
    string line, cell;
    while (getline(csvFile, line)) {
        stringstream ss(line);
        int colIndex = 1;
        while (getline(ss, cell, ',')) {
            if (colIndex == columnNumber) {
                columnData.push_back(cell);
            }
            colIndex++;
        }
    }
    csvFile.close();

    string folderName = "repo" + to_string(columnNumber);
    currentBranchFolder = folderName; // Set the initial active branch
    string rootPath = "None";
    int fileCounter = 1;
    branches.push_back("repo" + to_string(columnNumber));
    if (choicx == 1) {
        for (const string& data : columnData) {
            rootPath = insertNodeAVL(folderName, rootPath, data);
        }

        cout << "AVL tree created successfully in folder: " << folderName << endl;
    }

    if (choicx == 2) {
        for (const string& data : columnData) {
            rootPath = insertNodeRB(folderName, rootPath, data);
        }

        cout << "Red-Black tree created successfully in folder: " << folderName << endl;
        checkColorRB(folderName);
    }

    if (choicx == 3) {
        for (const string& data : columnData) {
            rootPath = insertNodeBT(folderName, rootPath, data);
        }

        cout << "B-Tree created successfully in folder: " << folderName << endl;
    }

    // Main loop for commands
    while (true) {
        cout << "\nAvailable commands: insert, delete, branch, checkout, delete-branch, display-branches, merge, show-branch, commit, list-commits, exit" << endl;
        cout << "Enter your command: ";
        cin >> command;
        //INSERTION OF A NODE IN TREE
        if (command == "insert") {
            string newData;
            cout << "Enter the data for the new node: ";
            cin >> newData;

            if (choicx == 1) {
                //   for (const string& data : columnData) {
                rootPath = insertNodeAVL(folderName, rootPath, newData);
                //   }

                cout << "Node added in AVL in folder: " << folderName << endl;
            }

            if (choicx == 2) {
                // for (const string& data : columnData) {
                rootPath = insertNodeRB(folderName, rootPath, newData);
                // }

                cout << "Node added in Red-Black tree in folder: " << folderName << endl;
                checkColorRB(currentBranchFolderRB);
            }

            if (choicx == 3) {
                //  for (const string& data : columnData) {
                rootPath = insertNodeBT(folderName, rootPath, newData);
                //}

                cout << "node added in B-Tree created folder: " << folderName << endl;
            }

        }
        // DELETING A NODE IN THE TREE
        else if (command == "delete") {
            string dataToDelete;
            cout << "Enter the data to delete: ";
            cin >> dataToDelete;

            /*deleteNodeAVL(currentBranchFolder, dataToDelete);
            cout << "Node deleted successfully." << endl;*/
            if (choicx == 1) {
                // for (const string& data : columnData) {
                deleteNodeAVL(currentBranchFolder, dataToDelete);
                //  }

                cout << "AVL tree created successfully in folder: " << folderName << endl;
            }

            if (choicx == 2) {
                //for (const string& data : columnData) {
                deleteNodeRB(currentBranchFolder, dataToDelete);
                //  }

                cout << "Red-Black tree created successfully in folder: " << folderName << endl;
                checkColorRB(currentBranchFolderRB);
            }

            if (choicx == 3) {
                // for (const string& data : columnData) {
                deleteNodeBT(currentBranchFolder, dataToDelete);
                // }

                cout << "B-Tree created successfully in folder: " << folderName << endl;
            }

        }
        //CREATING BRANCHES
        else if (command == "branch") {
            string branchName;
            cout << "Enter the branch name: ";
            cin >> branchName;
            if (choicx == 1) {
                createBranchAVL(branchName, folderName);
                cout << "Branch '" << branchName << "' created successfully." << endl;//AVL BRANCH
            }
            if (choicx == 2) {
                createBranchRB(branchName, folderName);
                cout << "Branch '" << branchName << "' created successfully." << endl;//RB TREE BRANCH
            }
            if (choicx == 3) {
                createBranchBT(branchName, folderName);
                cout << "Branch '" << branchName << "' created successfully." << endl;//B TREE BRANCH
            }
        }
        //SWITCHING BRANCHES (CHECKOUT)
        else if (command == "checkout") {
            string branchName;
            cout << "Enter the branch name to switch to: ";
            cin >> branchName;
            if (choicx == 1) {
                switchBranchAVL(branchName, folderName);
                cout << "Switched to branch '" << branchName << "'." << endl;//AVL
            }
            if (choicx == 2) {
                switchBranchRB(branchName, folderName);
                cout << "Switched to branch '" << branchName << "'." << endl;//RB TREE
            }
            if (choicx == 3) {
                switchBranchBT(branchName, folderName);
                cout << "Switched to branch '" << branchName << "'." << endl;// B TREE
            }
        }
        //FUNCTION TO DISPLAY ALL THE BRANCHES INCLUDING MAIN BRANCH
        else if (command == "display-branches") {
            displayAllBranches();
        }
        //DELETING A BRANCH
        else if (command == "delete-branch") {
            string branchName;
            cout << "Enter the branch name to delete: ";
            cin >> branchName;
            if (choicx == 1) {
                deleteBranchAVL(branchName);//AVL
            }
            if (choicx == 2) {
                deleteBranchRB(branchName);//RB TREE
            }
            if (choicx == 3) {
                deleteBranchBT(branchName);//B TREE
            }
        }
        //FUNCTION WHICH DISPLAYS NAME OF CURRENT BRANCH
        else if (command == "show-branch") {
            if (choicx == 1)
                displayCurrentBranchAVL(currentBranchFolder);//AVL

            if (choicx == 2)
                displayCurrentBranchRB(currentBranchFolderRB);//RB TREE

            if (choicx == 3)
                displayCurrentBranchBT(currentBranchFolderBT);//B TREE

        }
        //merge call
        else if (command == "merge") {
            string sourceBranch, targetBranch;
            cout << "Enter the source branch name: ";
            cin >> sourceBranch;
            cout << "Enter the target branch name: ";
            cin >> targetBranch;

            if (choicx == 1)
                mergeBranchesAVL(sourceBranch, targetBranch, folderName);//merge for avl

            if (choicx == 2)
                mergeBranchesRB(sourceBranch, targetBranch, folderName);//merge for rb tree

            if (choicx == 3)
                mergeBranchesBT(sourceBranch, targetBranch, folderName);//merge for b tree
        }
        else if (command == "exit") {
            cout << "Exiting the program. Goodbye!" << endl;
            break;

        }
        else if (command == "commit") {
            handleCommitCommand(currentBranchFolder, folderName, headers, fileName);
        }
        else if (command == "list-commits") {
            Commit::listCommits(folderName);
        }
        else {
            cout << "Unknown command. Please try again." << endl;
        }
    }

    return 0;
}

