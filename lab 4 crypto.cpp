#include <iostream>
#include <string>
#include <bitset>
#include <thread> // For the timer effect
#include <chrono> // For milliseconds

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

// --- Logic Functions ---
string permute(string input, int* table, int n) {
    string output = "";
    for (int i = 0; i < n; i++) output += input[table[i] - 1];
    return output;
}

string shift(string key, int n) {
    return key.substr(n) + key.substr(0, n);
}

string xor_strings(string a, string b) {
    string res = "";
    for (int i = 0; i < (int)a.length(); i++) res += (a[i] == b[i]) ? '0' : '1';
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

void generate_keys(string key, string &k1, string &k2) {
    string p10_key = permute(key, P10, 10);
    string L1 = shift(p10_key.substr(0, 5), 1);
    string R1 = shift(p10_key.substr(5, 5), 1);
    k1 = permute(L1 + R1, P8, 8);
    string L2 = shift(L1, 2);
    string R2 = shift(R1, 2);
    k2 = permute(L2 + R2, P8, 8);
}

string function_fk(string bits, string key) {
    string L = bits.substr(0, 4), R = bits.substr(4, 4);
    string ep_r = permute(R, EP, 8);
    string xored = xor_strings(ep_r, key);
    string s_out = sbox(xored.substr(0, 4), S0) + sbox(xored.substr(4, 4), S1);
    return xor_strings(permute(s_out, P4, 4), L) + R;
}

string process(string bits, string k1, string k2) {
    string ip_out = permute(bits, IP, 8);
    string r1 = function_fk(ip_out, k1);
    string sw = r1.substr(4, 4) + r1.substr(0, 4);
    string r2 = function_fk(sw, k2);
    return permute(r2, IP_INV, 8);
}

// --- Exhaustive Brute Force Search ---
void exhaustive_brute_force(string p, string c) {
    int matches = 0;
    cout << "\n[!] INITIATING EXHAUSTIVE SEARCH (0 to 1023)" << endl;
    
    for (int i = 0; i < 1024; i++) {
        // Generate 10-bit trial key
        string trial_key = bitset<10>(i).to_string();
        
        string tk1, tk2;
        generate_keys(trial_key, tk1, tk2);
        
        // Show the "Timer" flipping bits
        cout << "\rCurrent Search: [" << trial_key << "] " << flush;
        
        // Short delay (adjust to 1 for super fast, 10 for slower)
        this_thread::sleep_for(chrono::milliseconds(2));

        if (process(p, tk1, tk2) == c) {
            matches++;
            // Clear current line and print the match
            cout << "\n   >>> MATCH FOUND: Key " << trial_key << " (Match #" << matches << ")" << endl;
        }
    }
    
    cout << "\n--------------------------------------------------" << endl;
    cout << "[!] SEARCH COMPLETE. Total matches found: " << matches << endl;
}

int main() {
    string key, pt;
    cout << "Enter 10-bit Secret Key: "; cin >> key;
    cout << "Enter 8-bit Plaintext:   "; cin >> pt;

    if (key.length() != 10 || pt.length() != 8) {
        cout << "Invalid input length!" << endl;
        return 1;
    }

    string k1, k2;
    generate_keys(key, k1, k2);
    string ct = process(pt, k1, k2);

    cout << "\nOriginal Ciphertext: " << ct << endl;

    exhaustive_brute_force(pt, ct);

    return 0;
}