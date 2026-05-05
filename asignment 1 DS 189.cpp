#include <iostream>
#include <string>
#include <stdexcept> 
using namespace std;
class SongNode {
public:
    string title;      
    SongNode* next;     
    SongNode* prev;     
    SongNode(const string& songTitle) : title(songTitle), next(nullptr), prev(nullptr) {}
};
class Playlist {
private:
    SongNode* head; 
    SongNode* tail; 
    int size;       // Current number of songs in the playlist.
    SongNode* getNodeAtPosition(int position) const {
        if (position < 1 || position > size) {
            return nullptr;
        }
        SongNode* current = head;
        for (int i = 1; i < position; ++i) {
            current = current->next;
        }
        return current;
    }
public:
    Playlist() : head(nullptr), tail(nullptr), size(0) {}
    // Destructor to clean up memory
    ~Playlist() {
        SongNode* current = head;
        while (current != nullptr) {
            SongNode* next = current->next;
            delete current;
            current = next;
        }
    }
    // --- Requirement 2: Operations (Insertion) ---
    void add_at_beginning(const string& title) {
        SongNode* newNode = new SongNode(title);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
        cout << "? Song '" << title << "' added successfully at the beginning." << endl;
    }
    void add_at_end(const string& title) {
        SongNode* newNode = new SongNode(title);
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        size++;
        cout << "? Song '" << title << "' added successfully at the end." << endl;
    }
    void add_at_position(const string& title, int position) {
        if (position < 1 || position > size + 1) {
            cout << "? Error: Invalid position. Position must be between 1 and " << size + 1 << "." << endl;
            return;
        }
        if (position == 1) {
            add_at_beginning(title);
            return;
        }
        if (position == size + 1) {
            add_at_end(title);
            return;
        }
        SongNode* current = getNodeAtPosition(position);
        if (current == nullptr) {
             cout << "? Error: Failed to find insertion point." << endl;
             return;
        }
        SongNode* newNode = new SongNode(title);
        SongNode* prevNode = current->prev;
        newNode->next = current;
        newNode->prev = prevNode;
        prevNode->next = newNode;
        current->prev = newNode;

        size++;
        cout << "? Song '" << title << "' added successfully at position " << position << "." << endl;
    }

    // Requirement 2: Operations (Deletion) ---
    void delete_by_position(int position) {
        if (size == 0) {
            cout << "? Error: The playlist is empty. Nothing to delete." << endl;
            return;
        }
        if (position < 1 || position > size) {
            cout << "? Error: Invalid position. Position must be between 1 and " << size << "." << endl;
            return;
        }
        SongNode* toDelete = getNodeAtPosition(position);
        string deletedTitle = toDelete->title;

        if (toDelete == head) {
            head = head->next;
            if (head != nullptr) {
                head->prev = nullptr;
            } else {
                tail = nullptr;
            }
        } else if (toDelete == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        } else {
            toDelete->prev->next = toDelete->next;
            toDelete->next->prev = toDelete->prev;
        }
        delete toDelete;
        size--;
        cout << "??? Song '" << deletedTitle << "' deleted successfully from position " << position << "." << endl;
    }

    // --- Requirement 3: Operations (Display) ---
    void display_playlist() const {
        if (head == nullptr) {
            cout << "\n?? The playlist is currently EMPTY. Add some tracks! ??" << endl;
            return;
        }

        cout << "---------------------------------------------" << endl;
        cout << " SoundTrack Player - Current Playlist (Total: " << size << " songs) " << endl;
        cout << "---------------------------------------------" << endl;

        SongNode* current = head;
        int count = 1;
        while (current != nullptr) {
            cout << count << ". " << current->title << endl;
            current = current->next;
            count++;
        }
        cout << "" << endl;
    }
    int getSize() const {
        return size;
    }
};

// --- Requirement 4: Interface (Menu-Driven CLI) ---
void display_menu() {
    cout << "\n=============================================" << endl;
    cout << "          ?? SoundTrack Player Menu ??         " << endl;
    cout << "=============================================" << endl;
    cout << "1. Add Song at Beginning" << endl;
    cout << "2. Add Song at End" << endl;
    cout << "3. Add Song at Specific Position" << endl;
    cout << "4. Delete Song by Position" << endl;
    cout << "5. Display Playlist" << endl;
    cout << "6. Exit Program" << endl;
    cout << "=============================================" << endl;
    cout << "Enter your choice (1-6): ";
}

int main() {
    Playlist playerList;
    int choice;
    string title;
    int position;

    cout << "Welcome to the SoundTrack Player Playlist Manager!" << endl;

    // Main program loop (Requirement 3: loop continuously)
    while (true) {
        display_menu();

        // Input validation for choice
        if (!(cin >> choice)) {
            cout << "\n? Invalid input. Please enter a number." << endl;
            cin.clear(); // Clear error flags
            cin.ignore(10000, '\n'); // Discard bad input
            continue;
        }

        // Consume the newline character left after reading 'choice'
        cin.ignore();

        switch (choice) {
            case 1: { 
                cout << "Enter song title to add to the beginning: ";
                getline(cin, title);
                playerList.add_at_beginning(title);
                break;
            }
            case 2: { 
                cout << "Enter song title to add to the end: ";
                getline(cin, title);
                playerList.add_at_end(title);
                break;
            }
            case 3: { 
                cout << "Enter song title to add: ";
                getline(cin, title);
                cout << "Enter position (1 to " << playerList.getSize() + 1 << ") to insert: ";
                if (!(cin >> position)) {
                    cout << "? Invalid position input. Operation cancelled." << endl;
                    cin.clear(); cin.ignore(10000, '\n');
                    break;
                }
                cin.ignore(); 
                playerList.add_at_position(title, position);
                break;
            }
            case 4: { 
                playerList.display_playlist(); 
                if (playerList.getSize() == 0) break;

                cout << "Enter position (1 to " << playerList.getSize() << ") of the song to delete: ";
                if (!(cin >> position)) {
                    cout << "? Invalid position input. Operation cancelled." << endl;
                    cin.clear(); cin.ignore(10000, '\n');
                    break;
                }
                cin.ignore(); 
                playerList.delete_by_position(position);
                break;
            }
            case 5: { 
                playerList.display_playlist();
                break;
            }
            case 6: { 
                cout << "\n?? Thank you for using SoundTrack Player. Goodbye!" << endl;
                return 0; 
            }
            default: {
                cout << "\n? Invalid choice. Please select an option between 1 and 6." << endl;
                break;
            }
        }
    }

    return 0;
}