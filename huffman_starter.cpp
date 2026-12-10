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

umci charcounts;
umisc countsofchars;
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
string solveStep2()  { /* s2_table.txt           */ return ""; }
string solveStep3()  { /* clue1_codebook.txt     */ return ""; }
string solveStep4()  { /* s4_queue.txt           */ return ""; }
string solveStep5()  { /* s5_freq.txt            */ return ""; }
string solveStep6()  { /* clue2_frequency_scroll.txt (in clue2.zip) */ return ""; }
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
