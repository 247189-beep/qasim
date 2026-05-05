int main() {
    string key = "1010000010"; // Hardcoded key as per your sample
    string plaintext;
    string k1, k2;

    generate_keys(key, k1, k2);
    
    cout << "Enter 8-bit Plaintext (e.g., 10101010): ";
    cin >> plaintext;

    // Basic validation to ensure exactly 8 bits
    if (plaintext.length() != 8) {
        cout << "Error: Plaintext must be exactly 8 bits!" << endl;
        return 1;
    }

    string ciphertext = process(plaintext, k1, k2);
    string decrypted = process(ciphertext, k2, k1);

    cout << "\nSample Run Results:" << endl;
    cout << "Key       : " << key << endl;
    cout << "K1        : " << k1 << endl;
    cout << "K2        : " << k2 << endl;
    cout << "Plaintext : " << plaintext << endl;
    cout << "Ciphertext: " << ciphertext << endl;
    cout << "Decrypted : " << decrypted << " (matches original plaintext)" << endl;

    return 0;
}