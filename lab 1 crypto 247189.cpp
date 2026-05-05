#include <iostream>
#include <string>
using namespace std;
string encrypt(string text, int key) {
    string result = "";
    for (int i = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            result += (char)((text[i] - base + key) % 26 + base);
        } else {
            result += text[i];
        }
    }
    return result;
}
string decrypt(string text, int key) {
    string result = "";
    for (int i = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            result += (char)((text[i] - base - key + 26) % 26 + base);
        } else {
            result += text[i];
        }
    }
    return result;
}
void bruteForce(string ciphertext) {
    cout << "\n--- Brute Force Attack Results ---" << endl;
    cout << "Key\tPossible Plaintext" << endl;
    for (int k = 1; k <= 25; k++) {
        cout << k << "\t" << decrypt(ciphertext, k) << endl;
    }
}
int main() {
    string name;
    int key;
    cout << "Enter Student Name (Plaintext): ";
    getline(cin, name);
    cout << "Enter Key (1-25): ";
    cin >> key;
    string cipher = encrypt(name, key);
    cout << "\nGenerated Ciphertext: " << cipher << endl;
    string plain = decrypt(cipher, key);
    cout << "Decrypted Text: " << plain << endl;
    bruteForce(cipher);
    return 0;
}