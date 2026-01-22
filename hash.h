#ifndef hash_h
#define hash_h
#include <string>
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include <iostream> 
#include <fstream>
#include <sstream>

using namespace std;

 
class node
{
    public:
    node* next;
    string data;

};

class linkedList
{
    public:
    node* head;
    node* tail;

    linkedList(){head = NULL; tail = NULL;}
    void insertTail(string data);
    string printList();
    int getLength();


};


class hash1
{
    public:
    
    hash1(int num): numSlots(num), hashType(0), inserted(0), collisions(0){}
    void add(string key);
    void printTable(int length);
    void printLengths();
    void calculateSD();
    void setHashType(int t);
    string getHashTypeName();
    void printStats();
    
    private:

    int numSlots;

    //string hashtable [500];
    linkedList hashtable [500];


    int power(int i, int j);
    int hashFunction(string key, int numSlots);
    int hashFunctionPower(string key, int slotsNum);
    int hashFunctionDJB2(string key, int slotsNum);
    int hashFunctionSDBM(string key, int slotsNum);
    int hashFunctionXOR(string key, int slotsNum);
    int hashFunctionSUM(string key, int slotsNum);
    int hashType;
    int inserted;
    long collisions;

};




#endif /* hash_h */
