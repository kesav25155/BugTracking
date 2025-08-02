#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <unordered_map>
#include <cstdlib> 


using namespace std;
using namespace std::chrono;

void delay(int seconds) {
    clock_t start_time = clock();
    cout<<endl<<"LOADING ........."<<endl;
    while ((clock() - start_time) / CLOCKS_PER_SEC < seconds) {
        
    }
}

void clearScreen() {
    #ifdef _WIN32
        system("cls"); // For Windows
    #else
        system("clear"); // For Linux/Unix
    #endif
}

class Comment {
private:
    string text;
    string author;

public:
    Comment(const string& _text, const string& _author) : text(_text), author(_author) {}
    string getText() const { return text; }
    string getAuthor() const { return author; }
};


class Bug {
private:
    int id;
    string description;
    string status;
    string severity;
    string assignedDeveloper;
    vector<string> sharedWith;
    vector<Comment> comments;
    vector<string> commentedBy; 
    vector<string> attachments;
    chrono::steady_clock::time_point startTime; 
    chrono::steady_clock::time_point time_track;
    chrono::steady_clock::time_point dropTime;

public:
    Bug(int _id, const string& _description, const string& _severity)
        : id(_id), description(_description), severity(_severity), status("Open") {}


    void setStatus(const string& _status) { status = _status; }
    void setAssignedDeveloper(const string& developer) { assignedDeveloper = developer; }
    void addSharedWith(const string& user) { sharedWith.push_back(user); } 
    void addCommentedBy(const string& user) { commentedBy.push_back(user); } 
    void addComment(const string& text, const string& author) { comments.emplace_back(text, author); }
    void addAttachment(const string& filePath) { attachments.push_back(filePath); }
    void startTimer() { startTime = chrono::steady_clock::now(); }
    void setDropTime() { dropTime = chrono::steady_clock::now(); }
    

    int getId() const { return id; }
    string getDescription() const { return description; }
    string getStatus() const { return status; }
    string getSeverity() const { return severity; }
    string getAssignedDeveloper() const { return assignedDeveloper; }
    vector<string> getSharedWith() const { return sharedWith; }
    vector<string> getCommenttedBy() const { return commentedBy; }
    vector<Comment> getComments() const { return comments; }
    vector<string> getAttachments() const { return attachments; }
    chrono::steady_clock::time_point getStartTime() const { return startTime; }
    chrono::steady_clock::time_point getDropTime() const { return dropTime; }
};


class Node {
public:
    Bug bug;
    Node* left;
    Node* right;
    int height;
    Node(const Bug& _bug) : bug(_bug), left(nullptr), right(nullptr), height(1) {}
};

class User {
private:
    string username;
    string password;
    string role;

public:
    User(const string& _username, const string& _password, const string& _role)
        : username(_username), password(_password), role(_role) {}

    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getRole() const { return role; }
};

class BugTrackingSystem {
private:
    Node* root;
    unordered_map<string, User> users;

    Bug* findLatestAssignedBugHelper(Node* node, const string& username) {
        if (node == nullptr) {
            return nullptr;
        }

        Bug* leftLatest = findLatestAssignedBugHelper(node->left, username);
        Bug* rightLatest = findLatestAssignedBugHelper(node->right, username);

        Bug* currentBug = nullptr;
        if (node->bug.getAssignedDeveloper() == username) {
            currentBug = &(node->bug);
        }

        if (leftLatest == nullptr && rightLatest == nullptr) {
            return currentBug;
        }

        if (leftLatest != nullptr && rightLatest == nullptr) {
            return (currentBug == nullptr || leftLatest->getId() > currentBug->getId()) ? leftLatest : currentBug;
        }

        if (rightLatest != nullptr && leftLatest == nullptr) {
            return (currentBug == nullptr || rightLatest->getId() > currentBug->getId()) ? rightLatest : currentBug;
        }

        Bug* latestBetweenChildren = (leftLatest->getId() > rightLatest->getId()) ? leftLatest : rightLatest;
        return (currentBug == nullptr || latestBetweenChildren->getId() > currentBug->getId()) ? latestBetweenChildren : currentBug;
    }

public:
    BugTrackingSystem() : root(nullptr) {}

    void addUser(const string& username, const string& password, const string& role) {
        if (users.find(username) != users.end()) {
            cout << "Error: Username already exists. Please choose a different username." << endl;
            return;
        }
        users.emplace(username, User(username, password, role));
    }

    bool login(const string& username, const string& password) {
        auto it = users.find(username);
        if (it != users.end() && it->second.getPassword() == password) {
            cout << "Login successful. Welcome, " << username << "!" << endl;

            Bug* latestBug = findLatestAssignedBug(username);
            if (latestBug != nullptr) {
                cout<<"\033[1;34m";
                cout << "Latest bug assigned to you: " << endl;
                cout << "Bug ID: " << latestBug->getId() << ", Description: " << latestBug->getDescription() << endl;
                cout<<"\033[0m";
                if (latestBug->getSeverity() == "high") {
                    cout << "\033[1;31m";
                } else if (latestBug->getSeverity() == "medium") {
                    cout << "\033[1;33m";
                } else {
                    cout << "\033[1;32m";
                }
                cout << "Severity: " << latestBug->getSeverity() << endl;
                cout << "\033[0m";
            } else {
                cout<<"\033[1;34m";
                cout << "No bugs currently assigned to you." << endl;
                cout<<"\033[0m";
            }

            return true;
        } else {
            cout << "Invalid username or password. Please try again." << endl;
            return false;
        }
    }

    Bug* findLatestAssignedBug(const string& username) {
        return findLatestAssignedBugHelper(root, username);
    }

void showAssignedWork(const string& username) {
    cout << "Assigned work for user " << username << ":" << endl;
    displayAssignedWork(root, username);
}

void displayAssignedWork(Node* node, const string& username) {
    if (node != nullptr) {
        displayAssignedWork(node->left, username);
        if (node->bug.getAssignedDeveloper() == username) {
            cout << "Bug ID: " << node->bug.getId() << ", Description: " << node->bug.getDescription() << ", severity:"<<node->bug.getSeverity()<< endl;
        }
        displayAssignedWork(node->right, username);
    }
}

void showSharedBugs(const string& username) {
    cout << "Shared bugs for user " << username << ":" << endl;
    displaySharedBugs(root, username);
}
void showCommentedBy(const string& username) {
    cout << "Commented bugs by the user " << username << ":" << endl;
    displayCommentedBy(root, username);
}
void displaySharedBugs(Node* node, const string& username) {
    if (node != nullptr) {
        displaySharedBugs(node->left, username);
        for (const auto& sharedWith : node->bug.getSharedWith()) {
            if (sharedWith == username) {
                cout << "Bug ID: " << node->bug.getId() << ", Description: " << node->bug.getDescription()<< ", severity:"<<node->bug.getSeverity() << endl;
                break;
            }
        }
        displaySharedBugs(node->right, username);
    }
}

void displayCommentedBy(Node* node, const string& username) {
    if (node != nullptr) {
        displaySharedBugs(node->left, username);
        for (const auto& commentedBy : node->bug.getCommenttedBy()) {
            if (commentedBy == username) {
                cout << "Bug ID: " << node->bug.getId() << ", Description: " << node->bug.getDescription() <<",severity: "<<node->bug.getSeverity()<<endl;
            }
        }
        displayCommentedBy(node->right, username);
    }
}
Node* minValueNode(Node* node) {
    Node* current = node;

    while (current && current->left != nullptr)
        current = current->left;

    return current;
}
Node* findBug(Node* node, int bugId) {
    if (node == nullptr || node->bug.getId() == bugId) return node;

    if (bugId < node->bug.getId())
        return findBug(node->left, bugId);
    else
        return findBug(node->right, bugId);
}

    void addBug(const Bug& bug) {
    if (findBug(root, bug.getId()) != nullptr) {
        cout << "Bug with ID " << bug.getId() << " already exists." << endl;
        return;
    }
    root = insertNode(root, bug);
}

Node* deleteNode(Node* root, int key, bool& found) {
    if (root == nullptr) {
        found = false;
        return root;
    }

    if (key < root->bug.getId())
        root->left = deleteNode(root->left, key, found);
    else if (key > root->bug.getId())
        root->right = deleteNode(root->right, key, found);
    else {
        found = true;
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = minValueNode(root->right);

        root->bug = temp->bug;

        root->right = deleteNode(root->right, temp->bug.getId(), found);
    }

    if (!found)
        return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int balance = balanceFactor(root);

    if (balance > 1 && balanceFactor(root->left) >= 0)
        return rotateRight(root);
    if (balance > 1 && balanceFactor(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (balance < -1 && balanceFactor(root->right) <= 0)
        return rotateLeft(root);
    if (balance < -1 && balanceFactor(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}


void dropBug(int bugId) {
    bool found = false;
    root = deleteNode(root, bugId, found);
    if (!found) {
        cout << "Bug with ID " << bugId << " not found." << endl;
    } else {
        cout << "Bug with ID " << bugId << " dropped." << endl;
    }
}



    void assignDeveloper(int bugId, const string& developer) {
        Node* current = root;
        while (current != nullptr) {
            if (bugId < current->bug.getId())
                current = current->left;
            else if (bugId > current->bug.getId())
                current = current->right;
            else {
                current->bug.setAssignedDeveloper(developer);
                return;
            }
        }
        cout << "Bug with ID " << bugId << " not found." << endl;
    }

void shareBug(int bugId, const string& coworker) {
    Node* current = root;
    while (current != nullptr) {
        if (bugId < current->bug.getId())
            current = current->left;
        else if (bugId > current->bug.getId())
            current = current->right;
        else {
            current->bug.addSharedWith(coworker); 
            cout << "Bug with ID " << bugId << " shared with " << coworker << "." << endl;
            return;
        }
    }
    cout << "Bug with ID " << bugId << " not found." << endl;
}



    void addCommentToBug(int bugId, const string& text, const string& author) {
        Node* current = root;
        while (current != nullptr) {
            if (bugId < current->bug.getId())
                current = current->left;
            else if (bugId > current->bug.getId())
                current = current->right;
            else {
                current->bug.addCommentedBy(author);
                current->bug.addComment(text, author);
                return;
            }
        }
        cout << "Bug with ID " << bugId << " not found." << endl;
    }

    void attachFileToBug(int bugId, const string& filePath) {
        Node* current = root;
        while (current != nullptr) {
            if (bugId < current->bug.getId())
                current = current->left;
            else if (bugId > current->bug.getId())
                current = current->right;
            else {
                current->bug.addAttachment(filePath);
                return;
            }
        }
        cout << "Bug with ID " << bugId << " not found." << endl;
    }

    void startTimerForBug(int bugId) {
        Node* current = root;
        while (current != nullptr) {
            if (bugId < current->bug.getId())
                current = current->left;
            else if (bugId > current->bug.getId())
                current = current->right;
            else {
                current->bug.startTimer();
                
                return;
            }
        }
        cout << "Bug with ID " << bugId << " not found." << endl;
    }
    void showElapsedTimeForBug(int bugId) {
        Node* current = root;
        while (current != nullptr) {
            if (bugId < current->bug.getId())
                current = current->left;
            else if (bugId > current->bug.getId())
                current = current->right;
            else {
                auto startTime = current->bug.getStartTime();
                auto currentTime = steady_clock::now(); 
                auto elapsedTime = duration_cast<seconds>(currentTime - startTime).count(); 
                cout << "Elapsed time since start for bug with ID " << bugId << ": " << elapsedTime << " seconds." << endl;
                return;
            }
        }
        cout << "Bug with ID " << bugId << " not found." << endl;
    }

    Node* insertNode(Node* node, const Bug& bug) {
        if (node == nullptr) return new Node(bug);

        if (bug.getId() < node->bug.getId())
            node->left = insertNode(node->left, bug);
        else if (bug.getId() > node->bug.getId())
            node->right = insertNode(node->right, bug);
        else
            return node; 


        node->height = 1 + max(height(node->left), height(node->right));

        int balance = balanceFactor(node);

        if (balance > 1 && bug.getId() < node->left->bug.getId())
            return rotateRight(node);

        if (balance < -1 && bug.getId() > node->right->bug.getId())
            return rotateLeft(node);

        if (balance > 1 && bug.getId() > node->left->bug.getId()) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && bug.getId() < node->right->bug.getId()) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }


    int height(Node* node) {
        if (node == nullptr) return 0;
        return node->height;
    }

    int balanceFactor(Node* node) {
        if (node == nullptr) return 0;
        return height(node->left) - height(node->right);
    }

    void deleteTree(Node* node) {
        if (node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

    void displayInOrder(Node* node) const {
        if (node != nullptr) {
            displayInOrder(node->left);
            cout << "Bug ID: " << node->bug.getId() << ", Description: " << node->bug.getDescription() << endl;
            displayInOrder(node->right);
        }
    }

    void displayBugs() const {
        displayInOrder(root);
    }
};

int main() {
    BugTrackingSystem bugTracker;

    string currentUser;
    clearScreen();
    int choice;
    do {
        
        if (currentUser.empty()) {
            cout << "Bug Tracking System Menu" << endl;
            cout << "1. Signup" << endl;
            cout << "2. Login" << endl;
            cout << "3. Add Bug" << endl;
            cout << "4. Assign Developer to Bug" << endl;
            cout << "5. Share Bug" << endl;
            cout << "6. Add Comment to Bug" << endl;
            cout << "7. Drop a Bug" << endl;
            cout << "8. Show Elapsed Time for Bug" << endl; 
            cout << "9. Display Bugs" << endl;
            cout << "10. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string username, password, role;
                    cout << "Enter username: ";
                    cin >> username;
                    cout << "Enter password: ";
                    cin >> password;
                    cout << "Enter role: ";
                    cin >> role;
                    bugTracker.addUser(username, password, role);
                    delay(5);
                    clearScreen();
                    break;
                }
                case 2: {
                    if (currentUser.empty()) {
                        string username, password;
                        cout << "Enter username: ";
                        cin >> username;
                        cout << "Enter password: ";
                        cin >> password;
                        if (bugTracker.login(username, password)) {
                            currentUser = username;
                        }
                    }
                    delay(5);
                    clearScreen();
                    break;
                }
                case 3: {
                    int id;
                    string description, severity;
                    cout << "Enter bug ID: ";
                    cin >> id;
                    cout << "Enter bug description: ";
                    cin.ignore();
                    getline(cin, description);
                    cout << "Enter bug severity: ";
                    cin >> severity;
                    bugTracker.addBug(Bug(id, description, severity));
                    bugTracker.startTimerForBug(id); 
                    delay(5);
                    clearScreen();
                    break;
                }
                case 4: {
                    int bugId;
                    string developer;
                    cout << "Enter bug ID: ";
                    cin >> bugId;
                    cout << "Enter developer name: ";
                    cin >> developer;
                    bugTracker.assignDeveloper(bugId, developer);
                    delay(5);
                    clearScreen();
                    break;
                }
                case 5: {
                    int bugId;
                    string coworker;
                    cout << "Enter bug ID: ";
                    cin >> bugId;
                    cout << "Enter coworker name: ";
                    cin >> coworker;
                    bugTracker.shareBug(bugId, coworker);
                    delay(5);
                    clearScreen();
                    break;
                }
                case 6: {
                    int bugId;
                    string comment, author;
                    cout << "Enter bug ID: ";
                    cin >> bugId;
                    cout << "Enter comment: ";
                    cin.ignore();
                    getline(cin, comment);
                    cout << "Enter your name: ";
                    cin >> author;
                    bugTracker.addCommentToBug(bugId, comment, author);
                    delay(5);
                    clearScreen();
                    break;
                }
                case 7: {
                    int bugId;
                    cout << "Enter bug ID: ";
                    cin >> bugId;
                    bugTracker.dropBug(bugId);
                    delay(5);
                    clearScreen();
                    break;
                }
                
                case 8: {
                    int bugId;
                    cout << "Enter bug ID: ";
                    cin >> bugId;
                    bugTracker.showElapsedTimeForBug(bugId);
                    delay(5);
                    clearScreen();
                    break;
                }

                case 9: {
                    cout << "Displaying bugs:" << endl;
                    bugTracker.displayBugs();
                    delay(5);
                    clearScreen();
                    break;
                }
                case 10: {
                    cout << "Exiting..." << endl;
                    break;
                }
                default: {
                    cout << "Invalid choice. Please try again." << endl;
                    delay(5);
                    clearScreen();
                    break;
                }
            }
        } else {
            bool stayLoggedInMenu = true; 
                while (stayLoggedInMenu) {
                    
                    cout << "Logged-in Menu" << endl;
                    cout << "1. List of works assigned" << endl;
                    cout << "2. List of works as coworkers" << endl;
                    cout << "3. List of works commented " << endl;
                    cout << "4. Logout" << endl;
                    cout << "Enter your choice: ";
                    cin >> choice;

                    switch (choice) {
                        case 1: {
                            bugTracker.showAssignedWork(currentUser);
                            delay(5);
                            clearScreen();
                            break;
                        }
                        case 2: {
                            bugTracker.showSharedBugs(currentUser);
                            delay(5);
                            clearScreen();
                            break;
                        }

                        case 3: {
                            bugTracker.showCommentedBy(currentUser);
                            delay(5);
                            clearScreen();
                            break;
                        }
                        case 4: {
                            currentUser = "";
                            cout << "Logged out successfully." << endl;
                            stayLoggedInMenu = false;
                            delay(5);
                            clearScreen();
                            break;
                        }
                        default: {
                            cout << "Invalid choice. Please try again." << endl;
                            break;
                        }
                    }
                }
         continue;
        }
    
    } while (choice != 10);

    return 0;
}