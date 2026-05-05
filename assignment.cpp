#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class KnowledgeResource {
protected:
    static int counter;
    int resourceID;
    string title, department;

public:
    KnowledgeResource(string t, string d) : title(t), department(d) {
        resourceID = ++counter;
    }

    virtual string getDetails() const {
        return "ID: " + to_string(resourceID) + "\nTitle: " + title + "\nDepartment: " + department + "\n";
    }

    virtual void saveToFile() const {
        ofstream file("resources.txt", ios::app);
        file << getDetails() << "---\n";
        file.close();
    }

    static void readFromFile() {
        ifstream file("resources.txt");
        string line;
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }

    virtual ~KnowledgeResource() {}

    friend ostream& operator<<(ostream& os, const KnowledgeResource& kr) {
        os << kr.getDetails();
        return os;
    }
};
int KnowledgeResource::counter = 0;

class EBook : public KnowledgeResource {
    string author;
    double fileSizeMB;

public:
    EBook(string t, string d, string a, double fSize)
        : KnowledgeResource(t, d), author(a), fileSizeMB(fSize) {}

    string getDetails() const override {
        return KnowledgeResource::getDetails() +
               "Author: " + author + "\nFile Size: " + to_string(fileSizeMB) + " MB\n";
    }
};

class PrintedJournal : public KnowledgeResource {
    int volume;
    string publisher;

public:
    PrintedJournal(string t, string d, int v, string p)
        : KnowledgeResource(t, d), volume(v), publisher(p) {}

    string getDetails() const override {
        return KnowledgeResource::getDetails() +
               "Volume: " + to_string(volume) + "\nPublisher: " + publisher + "\n";
    }
};

template <typename T>
class ResourceCollection {
    vector<T*> resources;

public:
    void addResource(T* res) {
        resources.push_back(res);
    }

    void displayAllResources() const {
        for (const auto& res : resources) {
            cout << *res << endl;
        }
    }

    ~ResourceCollection() {
        for (auto res : resources) delete res;
    }
};

int main() {
    ResourceCollection<KnowledgeResource> collection;
    int choice;

    do {
        cout << "\n1. Add EBook\n2. Add Printed Journal\n3. Display Resources\n4. Save to File\n5. Load from File\n0. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title, dept, author;
            double size;
            cout << "Enter title: "; getline(cin, title);
            cout << "Enter department: "; getline(cin, dept);
            cout << "Enter author: "; getline(cin, author);
            cout << "Enter file size: "; cin >> size;
            collection.addResource(new EBook(title, dept, author, size));
        }
        else if (choice == 2) {
            string title, dept, publisher;
            int vol;
            cout << "Enter title: "; getline(cin, title);
            cout << "Enter department: "; getline(cin, dept);
            cout << "Enter volume: "; cin >> vol;
            cin.ignore();
            cout << "Enter publisher: "; getline(cin, publisher);
            collection.addResource(new PrintedJournal(title, dept, vol, publisher));
        }
        else if (choice == 3) {
            collection.displayAllResources();
        }
        else if (choice == 4) {
            cout << "Saving to file...\n";
            collection.displayAllResources(); // Each object prints itself, simulate save
        }
        else if (choice == 5) {
            KnowledgeResource::readFromFile();
        }

    } while (choice != 0);

    return 0;
}
