#include <iostream>
#include <vector>
#include <string>

// In a real VM test, you would use a library like <openssl/sha.h>
// This function simulates how a computer "sees" a password.
std::string simulateHash(std::string pass) {
    // Real hashes (SHA-256) are complex, but the logic is the same:
    return "HASH_OF_" + pass; 
}

int main() {
    // 1. The "Stolen" Hash from the VM's database
    std::string targetHash = "HASH_OF_p@ssword123"; 

    // 2. Your Wordlist (In a real attack, this would be a .txt file with millions of words)
    std::vector<std::string> wordlist = {"admin", "123456", "shadow", "p@ssword123", "root"};

    std::cout << "--- Starting Hash Recovery on VM ---" << std::endl;

    for (const std::string& guess : wordlist) {
        std::cout << "Testing: " << guess << " ... ";
        
        if (simulateHash(guess) == targetHash) {
            std::cout << "\n\n[SUCCESS] Password recovered: " << guess << std::endl;
            return 0;
        }
        std::cout << "Failed." << std::endl;
    }

    std::cout << "\n[FAILURE] Password not in wordlist." << std::endl;
    return 0;
}