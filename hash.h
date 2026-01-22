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
    
    hash1(int num): numSlots(num){}
    void add(string key);
    void printTable(int length);
    void printLengths();
    void calculateSD();
    
    private:

    int numSlots;

    //string hashtable [500];
    linkedList hashtable [500];


    int power(int i, int j);
    int hashFunction(string key, int numSlots);

};




#endif /* hash_h */