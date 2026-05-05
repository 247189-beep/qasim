#include <iostream>
#include <iomanip>
#include <string>
#include <vector>


// Function to convert a string to a real SHA-256 Hex Hash
std::string sha256(const std::string str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, str.c_str(), str.size());
    SHA256_Final(hash, &sha256);

    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

int main() {
    // The SHA-256 hash of "password123"
    std::string targetHash = "ef92b778ba7158395a82003810f4c4900dd3556c620453f247c36ca810061265";
    
    // Your "Dictionary" or Wordlist
    std::vector<std::string> wordlist = {"admin", "123456", "coffee", "password123", "root"};

    std::cout << "Target Hash: " << targetHash << "\n\n";

    for (const std::string& guess : wordlist) {
        std::string currentHash = sha256(guess);
        std::cout << "Testing: [" << guess << "] -> " << currentHash << "\n";

        if (currentHash == targetHash) {
            std::cout << "\n>>> SUCCESS! Password is: " << guess << " <<<\n";
            return 0;
        }
    }

    std::cout << "\nPassword not found in wordlist." << std::endl;
    return 0;
}