#include <vector>
#include <fstream>
#include <sstream>
# include<iostream>
#include <limits> 

using namespace std;

class KnowledgeResource {
protected:
    static int nextResourceID;
    int resourceID;
    string title;
    string department;

public:
    KnowledgeResource(const string& title, const string& department)
        : title(title), department(department) {
        this->resourceID = ++nextResourceID;
    }

    virtual ~KnowledgeResource() {}

    virtual string getDetails() const {
        stringstream ss;
        ss << "Resource ID: " << resourceID
           << ", Title: " << title
           << ", Department: " << department;
        return ss.str();
    }

    void saveToFile() const {
        ofstream outFile("resources.txt", ios::app);
        if (outFile.is_open()) {
            outFile << getDetails() << endl;
            outFile.close();
            cout << "Resource saved to resources.txt." << endl;
        } else {
            cout << "Error: Unable to open resources.txt for writing." << endl;
        }
    }

    static void readFromFile() {
        ifstream inFile("resources.txt");
        if (inFile.is_open()) {
            cout << "\n--- All Saved Resources ---\n";
            string line;
            while (getline(inFile, line)) {
                cout << line << endl;
            }
            inFile.close();
            cout << "---------------------------\n";
        } else {
            cerr << "Error: Unable to open resources.txt for reading. File might not exist yet." << endl;
        }
    }

    static void resetResourceIDCounter() {
        nextResourceID = 0;
    }

    friend ostream& operator<<(ostream& os, const KnowledgeResource& resource);
};

int KnowledgeResource::nextResourceID = 0;

ostream& operator<<(ostream& os, const KnowledgeResource& resource) {
    os << resource.getDetails();
    return os;
}


class EBook : public KnowledgeResource {
private:
    string author;
    double fileSizeMB;

public:
    EBook(const string& title, const string& department,
          const string& author, double fileSizeMB)
        : KnowledgeResource(title, department), author(author), fileSizeMB(fileSizeMB) {}

    string getDetails() const override {
        stringstream ss;
        ss << KnowledgeResource::getDetails()
           << ", Author: " << author
           << ", File Size: " << fileSizeMB << "MB";
        return ss.str();
    }
};


class PrintedJournal : public KnowledgeResource {
private:
    int volume;
    string publisher;

public:
    PrintedJournal(const string& title, const string& department,
                   int volume, const string& publisher)
        : KnowledgeResource(title, department), volume(volume), publisher(publisher) {}

    string getDetails() const override {
        stringstream ss;
        ss << KnowledgeResource::getDetails()
           << ", Volume: " << volume
           << ", Publisher: " << publisher;
        return ss.str();
    }
};


template <typename T>
class ResourceCollection {
private:
    vector<T*> resources;

public:
    // Destructor to manually deallocate memory for objects stored via raw pointers.
    ~ResourceCollection() {
        for (T* resource : resources) {
            delete resource; // Delete each object pointed to.
        }
        resources.clear(); // Clear the vector after deleting all elements.
    }

    void addResource(T* resource) {
        if (resource) {
            resources.push_back(resource);
            cout << "Resource added to collection." << endl;
        } else {
            cerr << "Error: Attempted to add a null resource." << endl;
        }
    }

    void displayAllResources() const {
        if (resources.empty()) {
            cout << "No resources in the collection to display." << endl;
            return;
        }
        cout << "\n--- Resources in Collection ---\n";
        for (const auto& res : resources) {
            if (res) {
                cout << *res << endl;
            }
        }
        cout << "-------------------------------" << endl;
    }

    void saveAllResourcesToFile() const {
        if (resources.empty()) {
            cout << "No resources in the collection to save." << endl;
            return;
        }
        cout << "Saving all resources from collection to resources.txt..." << endl;
        for (const auto& res : resources) {
            if (res) {
                res->saveToFile();
            }
        }
        cout << "All resources saved." << endl;
    }
};


int main() {
    KnowledgeResource::resetResourceIDCounter();

    // Use raw pointers for the ResourceCollection.
    ResourceCollection<KnowledgeResource> myResources;

    int choice;
    do {
        cout << "\n--- Knowledge Resource Management System Menu ---\n";
        cout << "1. Add EBook\n";
        cout << "2. Add Printed Journal\n";
        cout << "3. Display All Resources in Collection\n";
        cout << "4. Save All Resources to File (resources.txt)\n";
        cout << "5. Load and Display All Resources from File (resources.txt)\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string title, department;

        switch (choice) {
            case 1: {
                string author;
                double fileSize;

                cout << "Enter EBook Title: ";
                getline(cin, title);
                cout << "Enter Department: ";
                getline(cin, department);
                cout << "Enter Author: ";
                getline(cin, author);
                cout << "Enter File Size (MB): ";
                while (!(cin >> fileSize)) {
                    cout << "Invalid input. Please enter a numeric value for File Size (MB): ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                // Create a new EBook object using raw pointer and add it to the collection.
                myResources.addResource(new EBook(title, department, author, fileSize));
                break;
            }
            case 2: {
                int volume;
                string publisher;

                cout << "Enter Journal Title: ";
                getline(cin, title);
                cout << "Enter Department: ";
                getline(cin, department);
                cout << "Enter Volume Number: ";
                while (!(cin >> volume)) {
                    cout << "Invalid input. Please enter a numeric value for Volume Number: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter Publisher: ";
                getline(cin, publisher);

                // Create a new PrintedJournal object using raw pointer and add it to the collection.
                myResources.addResource(new PrintedJournal(title, department, volume, publisher));
                break;
            }
            case 3: {
                myResources.displayAllResources();
                break;
            }
            case 4: {
                myResources.saveAllResourcesToFile();
                break;
            }
            case 5: {
                KnowledgeResource::readFromFile();
                break;
            }
            case 0: {
                cout << "Exiting program. Goodbye!" << endl;
                break;
            }
            default: {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }
    } while (choice != 0);

    return 0;
}