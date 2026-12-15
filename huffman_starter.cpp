// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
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
//driver:Saly
string solveStep1() {
   
    ifstream file("s1_text.txt");
    
    map<char, int> count;
    char c;
    while (file.get(c)) {
        count[c]++;
    }
    vector<pair<char, int>> list(count.begin(), count.end());
    sort(list.begin(), list.end(), [](pair<char, int> a, pair<char, int> b) {
        if (a.second == b.second) {
            return a.first < b.first;
        }
        return a.second > b.second;     
    });
    string resultat = "";
    for (auto element : list) {
        resultat += element.first;
    }

    return resultat;
}
//387051452
//driver:Hasset
string solveStep2()  { /* s2_table.txt           */
    ifstream fin("s2_table.txt");
    map<string,char> mp;
    string line;
    while(getline(fin,line)){
        if(line == "# Part B: message bits") break;
        if(line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        int x;
        string s;
        ss >> x >> s;
        mp[s] = char(x);
    }
    string bits;
    string ans="";
    fin >> bits;
    string cur;
    for(char c : bits){
        cur += c;
        if(mp.count(cur)){
            ans+=mp[cur];
            cur = "";
        }
    }
    return ans; 
}
//driver:Hasset
string solveStep3()  { /* clue1_codebook.txt     */
    ifstream fin("clue1_codebook.txt");
    map<string,char> mp;
    string line;
    while(getline(fin,line)){
        if(line == "# Part B: the secret message (954 bits, line breaks mean nothing)") break;
        if(line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        int x;
        string s;
        ss >> x >> s;
        mp[s] = char(x);
    }
    string ans="";
    string bits, temp;
    while(fin >> temp){
        bits += temp;
    }
    string cur;
    for(char c : bits){
        cur += c;
        if(mp.count(cur)){
            ans+=mp[cur];
            cur = "";
        }
    }
    return ans;
}

//driver: Saly
string solveStep4() {
    ifstream file("s4_queue.txt");

    using Item = pair<int, char>;
    priority_queue<Item, vector<Item>, greater<Item>> pq;

    int num;
    char letter;
    
    while (file.peek() != EOF) {
        if (isdigit(file.peek())) {
            file >> num;
            while (file.peek() == ' ' || file.peek() == ',' || file.peek() == ':') {
                file.get();
            }
            file >> letter;
            pq.push({num, letter});
        } else {
            file.get();
        }
    }

    string answer = "";
    int count = 0;
    Item firstItem, lastItem;

    while (!pq.empty()) {
        Item current = pq.top();
        pq.pop();

        if (count == 0) firstItem = current;
        lastItem = current;
        
        answer += current.second;
        count++;
    }

    cout << "Total items: " << count << "\n";
    cout << "First item:  (" << firstItem.first << ", " << firstItem.second << ")\n";
    cout << "Last item:   (" << lastItem.first << ", " << lastItem.second << ")\n";

    return answer;
}

// 121551423


struct Node {
    int ch, id;
    long long freq;
    Node *left, *right;
    Node(int c, long long f, int i, Node* l = nullptr, Node* r = nullptr)
        : ch(c), freq(f), id(i), left(l), right(r) {}
};

// Règle d'Ineza : trie du plus petit au plus grand (fréquence, puis id)
struct Cmp {
    bool operator()(Node* a, Node* b) {
        return a->freq != b->freq ? a->freq > b->freq : a->id > b->id;
    }
};

// Lit un texte de fréquences et construit l'arbre
Node* buildTree(string text) {
    map<int, long long> freqs;
    stringstream ss(text);
    int ch; long long f;
    string line;
    while (getline(ss, line)) {
        if (line.empty() || line[0] == '#') continue;
        stringstream ls(line);
        if (ls >> ch >> f) freqs[ch] = f;
    }

    priority_queue<Node*, vector<Node*>, Cmp> pq;
    int id = 0;
    for (auto [c, count] : freqs) pq.push(new Node(c, count, id++)); // id attribué par ordre ASCII

    while (pq.size() > 1) {
        Node* L = pq.top(); pq.pop(); // 1er = gauche (0)
        Node* R = pq.top(); pq.pop(); // 2e = droite (1)
        pq.push(new Node(-1, L->freq + R->freq, id++, L, R));
    }
    return pq.top();
}

// driver:<ton_nom>
void getCodes(Node* n, string path, map<int, string>& codes) {
    if (!n) return;
    if (n->ch != -1) { codes[n->ch] = path; return; }
    getCodes(n->left, path + "0", codes);
    getCodes(n->right, path + "1", codes);
}

// driver:<Nom>
string solveStep5() {
    Node* root = buildTree(readFile("s5_freq.txt"));
    map<int, string> codes;
    getCodes(root, "", codes);
    string ans = "";
    for (auto [c, code] : codes) ans += code;
    return ans;
}

// driver:<ton_nom>
string solveStep6() {
    auto parts = partsOf("clue2/clue2_frequency_scroll.txt");
    Node* root = buildTree(parts[0]);
    Node* curr = root;
    string ans = "";

    for (char b : onlyBits(parts[1])) {
        curr = (b == '0') ? curr->left : curr->right;
        if (curr->ch != -1) {
            ans += (char)curr->ch;
            curr = root;
        }
    }
    return ans;
}

// driver:<ton_nom>
string toBits(Node* n) {
    if (n->ch != -1) return "1" + bitset<8>(n->ch).to_string();
    return "0" + toBits(n->left) + toBits(n->right);
}

// driver:<Nom>
string solveStep7() {
    return toBits(buildTree(readFile("s7_freq.txt")));
}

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
