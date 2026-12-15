// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______CALEB________________  &  __________OVIE____________
//
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
using umci = unordered_map<char,int>;
using umisc = unordered_map<int,unordered_set<char>>;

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
//Driver: Caleb
string solveStep1()  { 
    umci charcounts;
    umisc countsofchars;
    string ans;
    vector<pair<char,int>> answerstring;
    for(const auto& character : readFile("s1_text.txt")){
        countsofchars[charcounts[character]].erase(character);
        charcounts[character]++;
        countsofchars[charcounts[character]].emplace(character);
    }
    for(const auto& [ch,chcount]: charcounts){
        answerstring.push_back({ch,chcount});
    }
    sort(answerstring.begin(), answerstring.end(), [](const auto& a, const auto& b) {
        if(a.second == b.second){
            return a.first < b.first;
        }
        return a.second > b.second;
    });    
    for(int i =0;i <  answerstring.size();i++){
        ans.push_back(answerstring[i].first);
    }
     return ans; 
    }
//Driver: Ovie
string solveStep2()  {
       string answerstring;
        vector<string> partsofstep2 = partsOf("s2_table.txt");
        unordered_map<string,char> charcodechar;
    stringstream ss(partsofstep2[0]);
    string line;

    while (getline(ss, line)) {


        stringstream linestream(line);
        int asciiVal;
        string bitcode;

        // Read the integer ASCII code and the bit string
        if (linestream >> asciiVal >> bitcode) {
            charcodechar[bitcode] = static_cast<char>(asciiVal);
        }
    }
        string workingstring;
        for(int i = 0; i < partsofstep2[1].size();i++){
           workingstring += partsofstep2[1][i];
           if(charcodechar[workingstring]){
                answerstring+=charcodechar[workingstring];
                workingstring.erase(0,workingstring.size());
           }
        }

    return answerstring;
     }

//Driver : Ovie
string solveStep3()  { 
    string answerstring;
    vector<string> partsofstep2 = partsOf("clue1_codebook.txt");
    unordered_map<string,char> charcodechar;
    stringstream ss(partsofstep2[0]);
    string line;

    while (getline(ss, line)) {


        stringstream linestream(line);
        int asciiVal;
        string bitcode;

        // Read the integer ASCII code and the bit string
        if (linestream >> asciiVal >> bitcode) {
            charcodechar[bitcode] = static_cast<char>(asciiVal);
        }
    }
        string workingstring;
        for(int i = 0; i < partsofstep2[1].size();i++){
            if(partsofstep2[1][i] == '0' || partsofstep2[1][i] == '1'){
                workingstring += partsofstep2[1][i];
           if(charcodechar[workingstring]){
                answerstring+=charcodechar[workingstring];
                workingstring.erase(0,workingstring.size());
           }
            }

        }

    return answerstring;
    }
    //Driver: Caleb
string solveStep4()  {
    string answerstring;
      priority_queue<pair<int, char>,
       vector<pair<int, char>>,
        greater<>> minqueue;
    vector<string> partsofstep4 = partsOf("s4_queue.txt");
    istringstream ss(partsofstep4[0]);
    string line;
    while(getline(ss,line)){
        if(line.empty()){ continue; }
        istringstream linestream(line);
        int a;
        char b;
        if(linestream >> a >> b)
        { minqueue.push({a,b}); 
        }else{
             //Nothing
        }}
    while(minqueue.size()){
    answerstring += minqueue.top().second;
    minqueue.pop();
    } 
    return answerstring;
     }

     //Driver: Caleb
string solveStep5() { 
    string answerstring;
    struct Node { 
        char ch; 
        string idstring = "";
        int value; 
        Node* left; 
        Node* right; 
        Node(char c, int val) : ch(c), value(val), left(nullptr), right(nullptr) {} 
    };
    struct CompareNode {
        bool operator()(Node* a, Node* b) {
            if(a->value == b->value){
                return a->ch > b->ch;
            }
            return a->value > b->value; 
        }
    };

    vector<string> partsofstep5 = partsOf("s5_freq.txt"); 
    istringstream ss(partsofstep5[0]); 
    string line; 
    priority_queue<Node*, vector<Node*>, CompareNode> minqueue; 

    while (getline(ss, line)) { 
        if (line.empty()) { 
            continue; 
        } 
        istringstream linestream(line); 
        int asciivalchar; 
        int frequency; 
        
        if (linestream >> asciivalchar >> frequency) { 
            Node* newNode = new Node(static_cast<char>(asciivalchar), frequency);
            minqueue.push(newNode); 
        } 
    } 
        while (minqueue.size() > 1) {
        Node* child1 = minqueue.top();
        minqueue.pop();
        Node* child2 = minqueue.top();
        minqueue.pop();

        Node* newNode = new Node('\0', (child1->value + child2->value));
        newNode->left = child1;
        newNode->right = child2;
        minqueue.push(newNode);
    }
    Node* root = minqueue.top();
        auto assignPrefix = [](auto& self, Node* current, string prefix) -> void {
            if (current == nullptr) {
                return;
            }

            current->idstring = prefix; 
            self(self, current->left, prefix + "0");
            self(self, current->right, prefix + "1");
        };
        assignPrefix(assignPrefix, root, "");
    auto getleaves = [](auto& self, Node* thisroot) -> vector<Node*> {
        vector<Node*> ans;
        if (!thisroot) return ans;
        if (!thisroot->left && !thisroot->right) {
            ans.push_back(thisroot);
        } else {
            if (thisroot->left) {
                auto leftLeaves = self(self, thisroot->left);
                ans.insert(ans.end(), leftLeaves.begin(), leftLeaves.end());
            }
            if (thisroot->right) {
                auto rightLeaves = self(self, thisroot->right);
                ans.insert(ans.end(), rightLeaves.begin(), rightLeaves.end());
            }
        }
        return ans;
    };
    vector<Node*> rootchildren = getleaves(getleaves,root);
    sort(rootchildren.begin(),rootchildren.end(), [](Node* a, Node* b) {
        return a->ch < b->ch;
    });
    for(int i = 0; i < rootchildren.size();i++){
        answerstring += rootchildren[i]->idstring;
    }
    auto deleteTree = [](auto& self, Node* current) -> void {
        if (!current) return;
        self(self, current->left);
        self(self, current->right);
        delete current;
    };
    deleteTree(deleteTree, root);
    return answerstring;
}
//Driver: Caleb
string solveStep6()  { 
     string answerstring;
    struct Node { 
        int ch; 
        string idstring = "";
        int value; 
        Node* left; 
        Node* right; 
        int id;
        Node(int c, int val,int id) : ch(c), value(val), id(id), left(nullptr), right(nullptr) {} 
    };
    struct CompareNode {
        bool operator()(Node* a, Node* b) {
            if(a->value == b->value){
                return a->id > b->id;
            }
            return a->value > b->value; 
        }
    };
    int nodecount = 0;

    vector<string> partsofstep6 = partsOf("clue2/clue2_frequency_scroll.txt"); 
    istringstream ss(partsofstep6[0]); 
    string line; 
    priority_queue<Node*, vector<Node*>, CompareNode> minqueue; 

    while (getline(ss, line)) { 
        if (line.empty()) { 
            continue; 
        } 
        istringstream linestream(line); 
        int asciivalchar; 
        int frequency; 
        
        if (linestream >> asciivalchar >> frequency) { 
            Node* newNode = new Node(static_cast<char>(asciivalchar), frequency,nodecount +1);
            nodecount++;
            minqueue.push(newNode); 
        } 
    } 
        while (minqueue.size() > 1) {
        Node* child1 = minqueue.top();
        minqueue.pop();
        Node* child2 = minqueue.top();
        minqueue.pop();

        Node* newNode = new Node(256,(child1->value + child2->value),nodecount+1);
        nodecount++;
        newNode->left = child1;
        newNode->right = child2;
        minqueue.push(newNode);
    }
    Node* root = minqueue.top();
        auto assignPrefix = [](auto& self, Node* current, string prefix) -> void {
            if (current == nullptr) {
                return;
            }

            current->idstring = prefix; 
            self(self, current->left, prefix + "0");
            self(self, current->right, prefix + "1");
        };
        assignPrefix(assignPrefix, root, "");
    auto getleaves = [](auto& self, Node* thisroot) -> vector<Node*> {
        vector<Node*> ans;
        if (!thisroot) return ans;
        if (!thisroot->left && !thisroot->right) {
            ans.push_back(thisroot);
        } else {
            if (thisroot->left) {
                auto leftLeaves = self(self, thisroot->left);
                ans.insert(ans.end(), leftLeaves.begin(), leftLeaves.end());
            }
            if (thisroot->right) {
                auto rightLeaves = self(self, thisroot->right);
                ans.insert(ans.end(), rightLeaves.begin(), rightLeaves.end());
            }
        }
        return ans;
    };
    vector<Node*> rootchildren = getleaves(getleaves,root);
    sort(rootchildren.begin(),rootchildren.end(), [](Node* a, Node* b) {
        return a->ch < b->ch;
    });
    unordered_map<string,char> codechar;
    for(int i = 0; i < rootchildren.size();i++){
        codechar[rootchildren[i]->idstring] = static_cast<char>(rootchildren[i]->ch);
    }   
     string workingstring;
        for(int i = 0; i < partsofstep6[1].size();i++){
            if(partsofstep6[1][i] == '0' || partsofstep6[1][i] == '1'){
                workingstring += partsofstep6[1][i];
           if(codechar.count(workingstring)){
                answerstring+=codechar[workingstring];
                workingstring.erase(0,workingstring.size());
           }
            }
           
        }
    
    return answerstring;

 }
 //Driver: Caleb
string solveStep7()  { 
      string answerstring;
    struct Node { 
        int ch; 
        string idstring = "";
        int value; 
        Node* left; 
        Node* right; 
        int id;
        Node(int c, int val,int id) : ch(c), value(val), id(id), left(nullptr), right(nullptr) {} 
    };
    struct CompareNode {
        bool operator()(Node* a, Node* b) {
            if(a->value == b->value){
                return a->id > b->id;
            }
            return a->value > b->value; 
        }
    };
    int nodecount = 0;

    vector<string> partsofstep7 = partsOf("s7_freq.txt"); 
    istringstream ss(partsofstep7[0]); 
    string line; 
    priority_queue<Node*, vector<Node*>, CompareNode> minqueue; 

    while (getline(ss, line)) { 
        if (line.empty()) { 
            continue; 
        } 
        istringstream linestream(line); 
        int asciivalchar; 
        int frequency; 
        
        if (linestream >> asciivalchar >> frequency) { 
            Node* newNode = new Node(static_cast<char>(asciivalchar), frequency,nodecount +1);
            nodecount++;
            minqueue.push(newNode); 
        } 
    } 
        while (minqueue.size() > 1) {
        Node* child1 = minqueue.top();
        minqueue.pop();
        Node* child2 = minqueue.top();
        minqueue.pop();

        Node* newNode = new Node(256,(child1->value + child2->value),nodecount+1);
        nodecount++;
        newNode->left = child1;
        newNode->right = child2;
        minqueue.push(newNode);
    }
    Node* root = minqueue.top();
        auto assignPrefix = [](auto& self, Node* current, string prefix) -> void {
            if (current == nullptr) {
                return;
            }

            current->idstring = prefix; 
            self(self, current->left, prefix + "0");
            self(self, current->right, prefix + "1");
        };
        assignPrefix(assignPrefix, root, "");
     auto traversepre = [](auto& self, Node* current) -> string {
        if (current == nullptr) return "";
        
        if (current->ch == 256) {
            return "0" + self(self, current->left) + self(self, current->right);
        } else {
            return "1" + bitset<8>(current->ch).to_string();
        }
    };
    answerstring = traversepre(traversepre,root);
    return answerstring;
 }
 //Driver: Caleb
    string solveStep8()  { 
        struct Node { 
        int ch; 
        string idstring = "";
        int value; 
        Node* left; 
        Node* right; 
        int id;
        Node(int c, int val, int id) : ch(c), value(val), id(id), left(nullptr), right(nullptr) {} 
    };

    //Made this function cz these \n things got so annoying.
    auto cleanBits = [](const string& raw) -> string {
        string cleaned;
        for (char c : raw) {
            if (c == '0' || c == '1') cleaned += c;
        }
        return cleaned;
    };
        auto developtree = [](auto& self, string& inputstring) -> Node* {
            if (inputstring.empty()) return nullptr;

            if (inputstring[0] == '0') {
                Node* newNode = new Node(256, 0, 0);
                inputstring.erase(0, 1);
                newNode->left = self(self, inputstring);
                newNode->right = self(self, inputstring);
                return newNode;
            } else {
                inputstring.erase(0, 1);
                string characterstring = inputstring.substr(0, 8);
                inputstring.erase(0, 8);
                int character = static_cast<int>(bitset<8>(characterstring).to_ulong());
                Node* newNode = new Node(character, 0, 0);
                return newNode;
            }
        };

        vector<string> partsofstep8 = partsOf("clue3/clue3_tree_map.txt");
        string treeBits = cleanBits(partsofstep8[0]);
        Node* root = developtree(developtree, treeBits);

        string msgBits = cleanBits(partsofstep8[2]);
        int targetChars = stoi(partsofstep8[1]);
        string decodedMessage = "";
        
        Node* curr = root;
        for (char bit : msgBits) {
            if (decodedMessage.size() == targetChars){
                break;
            } 

            curr = (bit == '0') ? curr->left : curr->right;

            // Leaf node check (ch != 256, or left == nullptr && right == nullptr)
            if (!curr->left && !curr->right) {
                decodedMessage += static_cast<char>(curr->ch);
                curr = root; // Reset to root for the next character
            }
        }
        return decodedMessage;
    }
string solveStep9()  { /* s9_bits.txt            */ return ""; }
string solveStep10() {
    ifstream file("clue4/clue4_sealed_box.huff", ios::binary);
    string bytestring((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    bytestring.erase(0, 4);
    int numofchars = static_cast<unsigned char>(bytestring[0]);
    bytestring.erase(0, 1);
    map<unsigned char, int> charcounts;
    int total_chars = 0;

    for (int i = 0; i < numofchars; i++) {
        unsigned char ch = static_cast<unsigned char>(bytestring[0]);
        uint32_t chintcounts = 
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[1])) << 24) |
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[2])) << 16) |
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[3])) << 8)  |
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[4])));
        bytestring.erase(0, 5);

        charcounts[ch] = chintcounts;
        total_chars += chintcounts;
    }
    struct Node { 
        int ch; 
        int value; 
        int id;
        Node* left; 
        Node* right; 
        Node(int c, int val, int id) : ch(c), value(val), id(id), left(nullptr), right(nullptr) {} 
    };
    struct CompareNode {
        bool operator()(Node* a, Node* b) {
            if (a->value == b->value) {
                return a->id > b->id;
            }
            return a->value > b->value; 
        }
    };

    int nodecount = 0;
    priority_queue<Node*, vector<Node*>, CompareNode> minqueue;
    for (const auto& [ch, chcount] : charcounts) {
        minqueue.push(new Node(ch, chcount, nodecount++));
    }

    while (minqueue.size() > 1) {
        Node* child1 = minqueue.top(); minqueue.pop();
        Node* child2 = minqueue.top(); minqueue.pop();

        Node* newNode = new Node(256, child1->value + child2->value, nodecount++);
        newNode->left = child1;
        newNode->right = child2;
        minqueue.push(newNode);
    }

    Node* root = minqueue.top();
    string answerstring;
    Node* curr = root;

    for (unsigned char byte : bytestring) {
        for (int bit = 7; bit >= 0; bit--) {
            int b = (byte >> bit) & 1;
            curr = (b == 0) ? curr->left : curr->right;
            if (!curr->left && !curr->right) {
                answerstring.push_back(static_cast<char>(curr->ch));
                curr = root;
                if (answerstring.size() == total_chars) {
                    return answerstring;
                }
            }
        }
    }

    return answerstring;
}

string solveStep11() { 
    ifstream file("clue5/clue5_last_lock.huff", ios::binary);
    string bytestring((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    bytestring.erase(0, 4);
    int numofchars = static_cast<unsigned char>(bytestring[0]);
    bytestring.erase(0, 1);
    map<unsigned char, int> charcounts;
    int total_chars = 0;

    for (int i = 0; i < numofchars; i++) {
        unsigned char ch = static_cast<unsigned char>(bytestring[0]);
        uint32_t chintcounts = 
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[1])) << 24) |
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[2])) << 16) |
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[3])) << 8)  |
            (static_cast<uint32_t>(static_cast<unsigned char>(bytestring[4])));
        bytestring.erase(0, 5);

        charcounts[ch] = chintcounts;
        total_chars += chintcounts;
    }
    struct Node { 
        int ch; 
        int value; 
        int id;
        Node* left; 
        Node* right; 
        Node(int c, int val, int id) : ch(c), value(val), id(id), left(nullptr), right(nullptr) {} 
    };
    struct CompareNode {
        bool operator()(Node* a, Node* b) {
            if (a->value == b->value) {
                return a->id > b->id;
            }
            return a->value > b->value; 
        }
    };

    int nodecount = 0;
    priority_queue<Node*, vector<Node*>, CompareNode> minqueue;
    for (const auto& [ch, chcount] : charcounts) {
        minqueue.push(new Node(ch, chcount, nodecount++));
    }

    while (minqueue.size() > 1) {
        Node* child1 = minqueue.top(); minqueue.pop();
        Node* child2 = minqueue.top(); minqueue.pop();

        Node* newNode = new Node(256, child1->value + child2->value, nodecount++);
        newNode->left = child1;
        newNode->right = child2;
        minqueue.push(newNode);
    }

    Node* root = minqueue.top();
    string answerstring;
    Node* curr = root;

    for (unsigned char byte : bytestring) {
        for (int bit = 7; bit >= 0; bit--) {
            int b = (byte >> bit) & 1;
            curr = (b == 0) ? curr->left : curr->right;
            if (!curr->left && !curr->right) {
                answerstring.push_back(static_cast<char>(curr->ch));
                curr = root;
                if (answerstring.size() == total_chars) {
                    return answerstring;
                }
            }
        }
    }

    return answerstring;
 }
string solveStep12() { 
    vector<string> inputvector = partsOf("s12_input.txt");
    string input = inputvector[0];
    unordered_map<char, int> charfreqs;
    for (const auto ch : input) {
        charfreqs[ch]++;
    }
    priority_queue<pair<int, char>> countsofchars;
    for (const auto& [ch, count] : charfreqs) {
        countsofchars.push({count, ch});
    }
    vector<pair<char, int>> sorted_chars;
    while (!countsofchars.empty()) {
        auto [count, ch] = countsofchars.top();
        countsofchars.pop();
        sorted_chars.push_back({ch, count});
    }
    struct Node { 
        int ch; 
        int value; 
        int id;
        string idstring = "";
        Node* left; 
        Node* right; 
        Node(int c, int val, int id) : ch(c), value(val), id(id), left(nullptr), right(nullptr) {} 
    };
    struct CompareNode {
        bool operator()(Node* a, Node* b) {
            if (a->value == b->value) {
                return a->id > b->id;
            }
            return a->value > b->value; 
        }
    };

    int nodecount = 0;
    priority_queue<Node*, vector<Node*>, CompareNode> minqueue;
for (const auto& [ch, chcount] : sorted_chars) {
        minqueue.push(new Node(ch, chcount, nodecount++));
    }

    while (minqueue.size() > 1) {
        Node* child1 = minqueue.top(); minqueue.pop();
        Node* child2 = minqueue.top(); minqueue.pop();

        Node* newNode = new Node(256, child1->value + child2->value, nodecount++);
        newNode->left = child1;
        newNode->right = child2;
        minqueue.push(newNode);
    }

    Node* root = minqueue.top();
    string answerstring;
    Node* curr = root;
    auto assignPrefix = [](auto& self, Node* current, string prefix) -> void {
            if (current == nullptr) {
                return;
            }

            current->idstring = prefix; 
            self(self, current->left, prefix + "0");
            self(self, current->right, prefix + "1");
        };
        assignPrefix(assignPrefix, root, "");
    auto getleaves = [](auto& self, Node* thisroot) -> vector<Node*> {
        vector<Node*> ans;
        if (!thisroot) return ans;
        if (!thisroot->left && !thisroot->right) {
            ans.push_back(thisroot);
        } else {
            if (thisroot->left) {
                auto leftLeaves = self(self, thisroot->left);
                ans.insert(ans.end(), leftLeaves.begin(), leftLeaves.end());
            }
            if (thisroot->right) {
                auto rightLeaves = self(self, thisroot->right);
                ans.insert(ans.end(), rightLeaves.begin(), rightLeaves.end());
            }
        }
        return ans;
    };
    vector<Node*> rootchildren = getleaves(getleaves,root);
    sort(rootchildren.begin(),rootchildren.end(), [](Node* a, Node* b) {
        return a->ch < b->ch;
    });
    assignPrefix[assignPrefix,root,""];
    unordered_map<char,string> charbinarycodes;
    for(const auto& leaf : getleaves(getleaves,root)){
        charbinarycodes[leaf->ch] = leaf->idstring;
    }
    string binaryansstring;
    for(const auto& ch : input){
        binaryansstring += charbinarycodes[ch];
    }
    
}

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