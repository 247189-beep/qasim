#include <iostream>
#include <string>
#include <bitset>
using namespace std;
// --- S-DES Tables ---
int P10[] = {3, 5, 2, 7, 4, 10, 1, 9, 8, 6};
int P8[] = {6, 3, 7, 4, 8, 5, 10, 9};
int IP[] = {2, 6, 3, 1, 4, 8, 5, 7};
int IP_INV[] = {4, 1, 3, 5, 7, 2, 8, 6};
int EP[] = {4, 1, 2, 3, 2, 3, 4, 1};
int P4[] = {2, 4, 3, 1};
int S0[4][4] = {{1, 0, 3, 2}, {3, 2, 1, 0}, {0, 2, 1, 3}, {3, 1, 3, 2}};
int S1[4][4] = {{0, 1, 2, 3}, {2, 0, 1, 3}, {3, 0, 1, 0}, {2, 1, 0, 3}};
// --- Core Logic Functions ---
string permute(string input, int* table, int n) {
    string output = "";
    for (int i = 0; i < n; i++) {
        output += input[table[i] - 1];
    }
    return output;
}
string shift(string key, int n) {
    return key.substr(n) + key.substr(0, n);
}
string xor_strings(string a, string b) {
    string res = "";
    for (int i = 0; i < (int)a.length(); i++) {
        res += (a[i] == b[i]) ? '0' : '1';
    }
    return res;
}
string sbox(string input, int box[4][4]) {
    int row = ((input[0] - '0') << 1) + (input[3] - '0');
    int col = ((input[1] - '0') << 1) + (input[2] - '0');
    int val = box[row][col];
    if (val == 0) return "00";
    if (val == 1) return "01";
    if (val == 2) return "10";
    return "11";
}
string function_fk(string bits, string key) {
    string L = bits.substr(0, 4);
    string R = bits.substr(4, 4);
    string ep_r = permute(R, EP, 8);
    string xored = xor_strings(ep_r, key);
    string s_out = sbox(xored.substr(0, 4), S0) + sbox(xored.substr(4, 4), S1);
    string p4_out = permute(s_out, P4, 4);
    return xor_strings(p4_out, L) + R;
}
void generate_keys(string key, string &k1, string &k2) {
    string p10_key = permute(key, P10, 10);
    string L1 = shift(p10_key.substr(0, 5), 1);
    string R1 = shift(p10_key.substr(5, 5), 1);
    k1 = permute(L1 + R1, P8, 8); 
    string L2 = shift(L1, 2);
    string R2 = shift(R1, 2);
    k2 = permute(L2 + R2, P8, 8);
}
string process(string bits, string k1, string k2) {
    string ip_out = permute(bits, IP, 8);
    string r1 = function_fk(ip_out, k1);
    string sw = r1.substr(4, 4) + r1.substr(0, 4);
    string r2 = function_fk(sw, k2);
    return permute(r2, IP_INV, 8);
}
void brute_force(string plaintext, string ciphertext) {
    cout << "\n[!] Starting Brute Force Attack..." << endl;
    cout << "Searching " << plaintext << " -> " << ciphertext << endl;
    bool found = false;
    for (int i = 0; i < 1024; i++) {
        string trial_key = bitset<10>(i).to_string();
        
        string t_k1, t_k2;
        generate_keys(trial_key, t_k1, t_k2);
        
        if (process(plaintext, t_k1, t_k2) == ciphertext) {
            cout << "[SUCCESS] Potential Key Found: " << trial_key << endl;
            found = true;
        }
    }
    if (!found) cout << "[FAILED] No key produced that ciphertext." << endl;
}
int main() {
    string user_key, input_text, k1, k2;

    cout << "--- S-DES Encryption & Brute Force Simulation ---" << endl;
    cout << "Enter 10-bit Secret Key: ";
    cin >> user_key;
    
    if (user_key.length() != 10) {
        cout << "Error: Key must be 10 bits." << endl;
        return 1;
    }

    generate_keys(user_key, k1, k2);

    cout << "Enter 8-bit Plaintext: ";
    cin >> input_text;

    if (input_text.length() != 8) {
        cout << "Error: Plaintext must be 8 bits." << endl;
        return 1;
    }

    // 1. Encryption
    string ciphertext = process(input_text, k1, k2);
    cout << "\n--- Results ---" << endl;
    cout << "Ciphertext: " << ciphertext << endl;

    // 2. Brute Force (Simulating an attacker who only knows Plaintext and Ciphertext)
    brute_force(input_text, ciphertext);

    return 0;
}
