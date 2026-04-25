#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <fstream> 
#include <sstream>


struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f, Node* l = nullptr, Node* r = nullptr) {
        ch = c; freq = f; left = l; right = r;
    }
};

struct Compare {
    bool operator()(Node* l, Node* r) { return l->freq > r->freq; }
};

Node* rootGlobal = nullptr; 

void generateCodes(Node* root, std::string str, std::unordered_map<char, std::string> &huffmanCode) {
    if (!root) return;
    if (!root->left && !root->right) huffmanCode[root->ch] = str;
    generateCodes(root->left, str + "0", huffmanCode);
    generateCodes(root->right, str + "1", huffmanCode);
}

std::string decodeText(Node* root, std::string encodedStr) {
    std::string decodedStr = "";
    Node* curr = root;
    for (char bit : encodedStr) {
        if (bit == '0') curr = curr->left;
        else curr = curr->right;

        if (!curr->left && !curr->right) {
            decodedStr += curr->ch;
            curr = root;
        }
    }
    return decodedStr;
}

/*Extra C++ File Reading */
std::string readFromFile(std::string filename) {
    std::ifstream inFile(filename);
    std::stringstream buffer;
    if (inFile) {
        buffer << inFile.rdbuf();
        return buffer.str();
    }
    return ""; 
}

/* Main function */
std::string huffmanCompress(std::string text) {
    if (text.empty()) return "";

    
    std::unordered_map<char, int> freq;
    for (char c : text) freq[c]++;


    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;
    for (auto pair : freq) pq.push(new Node(pair.first, pair.second));

    while (pq.size() != 1) {
        Node *left = pq.top(); pq.pop();
        Node *right = pq.top(); pq.pop();
        pq.push(new Node('$', left->freq + right->freq, left, right));
    }
    rootGlobal = pq.top();

  
    std::unordered_map<char, std::string> huffmanCode;
    generateCodes(rootGlobal, "", huffmanCode);

    /* Encode Input*/
    std::string encodedString = "";
    for (char c : text) encodedString += huffmanCode[c];

    /* Write Encoded Data to File */
    std::ofstream outFile("encoded_output.txt");
    outFile << encodedString;
    outFile.close();

    /* table data*/
    std::string tableData = "";
    for (auto pair : huffmanCode) {
        tableData += pair.first;
        tableData += ":" + std::to_string(freq[pair.first]) + ":" + pair.second + ",";
    }

    return encodedString + "||" + tableData;
}

std::string huffmanDecompress(std::string binaryString) {
    if (rootGlobal == nullptr) return "Error: Compress some text first to build the tree!";
    return decodeText(rootGlobal, binaryString);
}