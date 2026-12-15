// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: Tumi & Joyce
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.

string solveStep1(){ // DRIVER: Tumi  
    string s;
    unordered_map <char, int> charFreq;

    ifstream fin("s1_text.txt");
    getline(fin, s);
    fin.close();

    for(char c : s){
        charFreq[c]++;
    }

    vector<pair<char, int>> sorted (charFreq.begin(), charFreq.end());
    sort(sorted.begin(), sorted.end(), [](auto a, auto b){
        if(a.second != b.second) return a.second > b.second;
        else return a.first < b.first;
    });

    string chars = "";
    for(int i = 0; i < sorted.size(); i++){
        chars.push_back(sorted[i].first);
    }

    return chars; 
} 
    
string solveStep2() { // DRIVER: Joyce
    vector<string> parts = partsOf("s2_table.txt");

    unordered_map<string, char> codeToChar;
    istringstream tableStream(parts[0]);
    int ascii;
    string code;
    while (tableStream >> ascii >> code) {
        codeToChar[code] = static_cast<char>(ascii);
    }

    string bits = onlyBits(parts[1]);
    string decoded = "";
    string cur = "";
    for(char b : bits) {
        cur += b;
        auto it = codeToChar.find(cur);
        if (it != codeToChar.end()) {
            decoded += it->second;
            cur.clear();
        }
    }
    return decoded;
} 

string solveStep3() { // DRIVER: Joyce
    vector<string> parts = partsOf("clue1_codebook.txt");

    unordered_map<string, char> codeToChar;
    istringstream tableStream(parts[0]);
    int ascii;
    string code;
    while (tableStream >> ascii >> code) {
        codeToChar[code] = static_cast<char>(ascii);
    }

    string bits = onlyBits(parts[1]);
    string decoded = "";
    string cur = "";
    for(char b : bits) {
        cur += b;
        auto it = codeToChar.find(cur);
        if (it != codeToChar.end()) {
            decoded += it->second;
            cur.clear();
        }
    }
    return decoded;
} 

string solveStep4() { // DRIVER: Tumi 
    priority_queue<pair<int,char>, vector<pair<int,char>>, greater<pair<int,char>>> orderedChars;
    int num;
    char letter;
    string line, result = "";

    ifstream fin("s4_queue.txt");
    getline(fin, line);
    while(fin >> num >> letter){
        orderedChars.push({num,letter});
    }
    fin.close();

    while(!orderedChars.empty()){
        auto x = orderedChars.top();
        result += x.second;
        orderedChars.pop();
    }

    return result; 
}

// For solveStep5() and solveStep6()
struct Node {
    int freq, ascii, order;
    Node *left, *right;

    Node(int f, int a, int o, Node *l = nullptr, Node *r = nullptr)
        : freq(f), ascii(a), order(o), left(l), right(r) {}
};
struct CompareNode {
    bool operator()(Node *a, Node *b) {
        if (a->freq != b->freq) return a->freq > b->freq;
        return a->order > b->order;
    }
};
void getCodes(Node *cur, string path, vector<string> &codes) {
    if (cur->left == nullptr && cur->right == nullptr) {
        codes[cur->ascii] = path;
        return;
    }
    getCodes(cur->left, path + "0", codes);
    getCodes(cur->right, path + "1", codes);
}

string solveStep5()  { // DRIVER: Tumi
    string line;
    int ascii, freq, id = 0, asciiLargest = 0;
    priority_queue<Node*, vector<Node*>, CompareNode> tree;

    ifstream fin("s5_freq.txt");
    getline(fin, line);
    while(fin >> ascii >> freq){;
        tree.push(new Node(freq, ascii, id++));
        if(ascii > asciiLargest) asciiLargest = ascii;
    }
    fin.close();
    
    if(tree.empty()) return "";
    if(tree.size() == 1) {
        Node *only = tree.top(); tree.pop();
        tree.push(new Node(only->freq, -1, id++, only, nullptr));
    }
    while(tree.size() > 1) {
        Node *left = tree.top(); tree.pop();
        Node *right = tree.top(); tree.pop();
        tree.push(new Node(left->freq + right->freq, -1, id++, left, right));
    }

    Node *root = tree.top();
    Node *cur = root;
    vector<string> codetable(asciiLargest + 1);
    string codes = "";
    
    getCodes(root, "", codetable);

    for(int c = 0; c < codetable.size(); c++){
        if(!codetable.empty()) codes += codetable[c];
    }
    return codes;
}

string solveStep6() { // DRIVER: Joyce
    vector<string> parts = partsOf("clue2_frequency_scroll.txt");
    istringstream freqStream(parts[0]);

    priority_queue<Node*, vector<Node*>, CompareNode> pq;
    int ascii, freq;
    int nextOrder = 0;

    while (freqStream >> ascii >> freq) {
        pq.push(new Node(freq, ascii, nextOrder++));
    }
    if (pq.empty()) return "";
    if (pq.size() == 1) {
        Node* only = pq.top(); pq.pop();
        pq.push(new Node(only->freq, -1, nextOrder++, only, nullptr));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        pq.push(new Node(left->freq + right->freq, -1, nextOrder++, left, right));
    }
    Node* root = pq.top();
    string bits = onlyBits(parts[1]);
    string decoded = "";
    Node* cur = root;

    for (char bit : bits) {
        cur = (bit == '0') ? cur->left : cur->right;
        if (cur->ascii != -1) {
            decoded += static_cast<char>(cur->ascii);
            cur = root;
        }
    }

    return decoded;
}

string solveStep7()  { /* s7_freq.txt            */ return ""; }

string solveStep8()  { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }

string solveStep9()  { /* s9_bits.txt            */ return ""; }

string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }

string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }

string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        default: cout << "Steps are 1-12\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}


