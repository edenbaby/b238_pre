
#include <string>
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include <iostream> 
#include <fstream>
#include <sstream>
#include <iomanip>
#include "hash.h"
/*
*/
 
using namespace std;

int main() 
{

    int k = 0;
    int n = 0;
    string texts[500];

    // WARNING: Start of the tokenizer that loads the input from std::cin, DO NOT change this part!
    cin >> k;
    string line;
    getline(cin, line);

    while (getline(cin, line)) {
        texts[n] = line;
        n++;
    }
    // WARNING: End of the tokenizer, DO NOT change this part!

    // By this point, k is the # of slots, and n is the # of tokens to fit in
    // texts[] stores the input sequence of tokens/keys to be inserted into your hash table

    // The template is able to be compiled by running 
    //   make
    //   ./encoder < inputs/sample_input.txt
    // which puts out the placeholders only.

    // Your time to shine starts now
    
    auto trim = [](string s){
        int a = 0;
        while (a < (int)s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) a++;
        int b = (int)s.size() - 1;
        while (b >= 0 && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r')) b--;
        if (b >= a) return s.substr(a, b - a + 1);
        return string("");
    };
    auto upper = [](string s){
        for (int i = 0; i < (int)s.size(); i++)
        {
            char c = s[i];
            if (c >= 'a' && c <= 'z') s[i] = c - 'a' + 'A';
        }
        return s;
    };
    auto parseType = [&](string name){
        string u = upper(trim(name));
        if (u == "POWER") return 0;
        if (u == "DJB2") return 1;
        if (u == "SDBM") return 2;
        if (u == "XOR") return 3;
        if (u == "SUM") return 4;
        return -1;
    };
    int selected[10];
    int selectedCount = 0;
    int startIndex = 0;
    if (n > 0)
    {
        string first = trim(texts[0]);
        string up = upper(first);
        bool isHash = false;
        bool isCompare = false;
        if (up.size() >= 5 && up.substr(0,5) == "HASH=") isHash = true;
        if (up.size() >= 8 && up.substr(0,8) == "COMPARE=") isCompare = true;
        if (isHash || isCompare)
        {
            startIndex = 1;
            string payload = first.substr(isHash ? 5 : 8);
            payload = trim(payload);
            string upPayload = upper(payload);
            if (upPayload == "ALL")
            {
                selected[0] = 0;
                selected[1] = 1;
                selected[2] = 2;
                selected[3] = 3;
                selected[4] = 4;
                selectedCount = 5;
            }
            else
            {
                string item;
                string temp = payload;
                int i = 0;
                while (i <= (int)temp.size())
                {
                    if (i == (int)temp.size() || temp[i] == ',')
                    {
                        int t = parseType(item);
                        if (t != -1) { selected[selectedCount] = t; selectedCount++; }
                        item.clear();
                        i++;
                        continue;
                    }
                    item.push_back(temp[i]);
                    i++;
                }
            }
        }
    }
    if (selectedCount == 0)
    {
        selected[0] = 0;
        selected[1] = 1;
        selected[2] = 2;
        selected[3] = 3;
        selected[4] = 4;
        selectedCount = 5;
    }
    for (int si = 0; si < selectedCount; si++)
    {
        hash1* hashTable = new hash1(k);
        hashTable->setHashType(selected[si]);
        for (int i = startIndex; i < n; i++)
        {
            string t = trim(texts[i]);
            if (t.size() == 0) continue;
            string ut = upper(t);
            if (ut.size() >= 5 && ut.substr(0,5) == "HASH=") continue;
            if (ut.size() >= 8 && ut.substr(0,8) == "COMPARE=") continue;
            hashTable->add(t);
        }
        cout << "==== Printing the contents of the first 5 slots ====" << endl;
        int firstCount = 5;
        if (k < 5) firstCount = k;
        hashTable->printTable(firstCount);
        cout << "==== Printing the slot lengths ====" << endl;
        hashTable->printLengths();
        cout << "==== Printing the standard deviation =====" << endl;
        hashTable->calculateSD();
        cout << "==== Hash statistics ====" << endl;
        hashTable->printStats();
        delete hashTable;
    }
    return 0;
}
