#include <string>
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include <iostream> 
#include <fstream>
#include <sstream>
#include "hash.h"
 
using namespace std;

 
void linkedList::insertTail(string data)
{
    node* newnode = new node();
    newnode->data = data;
    newnode->next = NULL;

    if (tail == NULL)
    {
        
        head = newnode;
        tail = newnode;
    }
    else
    {
        newnode->next = tail->next;
        tail->next = newnode;
        tail = newnode;
    }
    
}

string linkedList::printList()
{
    string list;
    node* temp = head;

    while (temp != NULL)
    {
        //cout<<"num";
        list += temp->data + " ";
        temp = temp->next;
    }

    return list;

}

int linkedList::getLength()
{
    int len = 0;
    node* temp = head;

    while (temp != NULL)
    {
        temp = temp->next;
        len++;
    }

    return len;

}

int hash1::power(int c, int i)
{
    int power = c;
    for (int j = 0; j < i; j++)
    {
        power *= c % 2147483647; 
    }

    return power;
}

int hash1::hashFunctionPower(string key, int slotsNum)
{
    long long hashIndex = 0;
    int i = 0;
    for (char c: key)
    {
        hashIndex += power((unsigned char)c, i) % 2147483647;
        i++;
    }
    long long r = hashIndex % slotsNum;
    if (r < 0) r += slotsNum;
    return (int)r;
}

int hash1::hashFunctionDJB2(string key, int slotsNum)
{
    unsigned long hash = 5381;
    for (char c: key)
    {
        hash = ((hash << 5) + hash) + (unsigned char)c;
    }
    return (int)(hash % (unsigned long)slotsNum);
}

int hash1::hashFunctionSDBM(string key, int slotsNum)
{
    unsigned long hash = 0;
    for (char c: key)
    {
        hash = (unsigned char)c + (hash << 6) + (hash << 16) - hash;
    }
    return (int)(hash % (unsigned long)slotsNum);
}

int hash1::hashFunctionXOR(string key, int slotsNum)
{
    unsigned int hash = 0;
    for (char c: key)
    {
        hash ^= (unsigned char)c;
        hash = (hash << 1) | (hash >> 31);
    }
    return (int)(hash % (unsigned int)slotsNum);
}

int hash1::hashFunctionSUM(string key, int slotsNum)
{
    unsigned long sum = 0;
    for (char c: key)
    {
        sum += (unsigned char)c;
        sum *= 131u;
    }
    return (int)(sum % (unsigned long)slotsNum);
}

int hash1::hashFunction(string key, int slotsNum)
{
    if (hashType == 1) return hashFunctionDJB2(key, slotsNum);
    if (hashType == 2) return hashFunctionSDBM(key, slotsNum);
    if (hashType == 3) return hashFunctionXOR(key, slotsNum);
    if (hashType == 4) return hashFunctionSUM(key, slotsNum);
    return hashFunctionPower(key, slotsNum);
}

void hash1::add(string key)
{
    int index = hashFunction(key, numSlots);
    if (hashtable[index].getLength() > 0) collisions++;
    hashtable[index].insertTail(key);
    inserted++;

}

void hash1::printTable(int length)
{
    
    for (int i = 0; i < length; i++)
    {
        cout << "Slot " << i << ": " << hashtable[i].printList() << endl;
    }


    /*
    hashtable[0].insertTail("key");
    cout << hashtable[0].printList() << endl;
    */
}

void hash1::printLengths()
{
    
    for (int i = 0; i < numSlots; i++)
    {
        cout << "Slot " << i << ": " << hashtable[i].getLength() << endl;
    }

    /*
    hashtable[0].insertTail("key");
    cout << hashtable[0].printList() << endl;
    */
}

void hash1::calculateSD()
{
    float sum = 0.0;
    float mean;
    float standardDeviation = 0.0;

    for (int i = 0; i < numSlots; i++) 
    {
        sum += hashtable[i].getLength();
    }
    
    mean = sum / numSlots;
    
    for (int i = 0; i < numSlots; i++) 
    {
        standardDeviation += ((hashtable[i].getLength() - mean) * (hashtable[i].getLength() - mean));
    }

    cout << sqrt(standardDeviation / numSlots) << endl;
}

void hash1::setHashType(int t)
{
    hashType = t;
}

string hash1::getHashTypeName()
{
    if (hashType == 1) return "DJB2";
    if (hashType == 2) return "SDBM";
    if (hashType == 3) return "XOR";
    if (hashType == 4) return "SUM";
    return "POWER";
}

void hash1::printStats()
{
    int empty = 0;
    int maxLen = 0;
    float sum = 0.0;
    for (int i = 0; i < numSlots; i++)
    {
        int len = hashtable[i].getLength();
        sum += len;
        if (len == 0) empty++;
        if (len > maxLen) maxLen = len;
    }
    float mean = sum / numSlots;
    float sdSum = 0.0;
    for (int i = 0; i < numSlots; i++)
    {
        float d = hashtable[i].getLength() - mean;
        sdSum += d * d;
    }
    float sd = sqrt(sdSum / numSlots);
    float load = 0.0;
    if (numSlots > 0) load = ((float)inserted) / ((float)numSlots);
    cout << "Hash Function: " << getHashTypeName() << endl;
    cout << "Total Inserted: " << inserted << endl;
    cout << "Collisions: " << collisions << endl;
    cout << "Empty Slots: " << empty << endl;
    cout << "Max Bucket Length: " << maxLen << endl;
    cout << "Average Bucket Length: " << mean << endl;
    cout << "Standard Deviation: " << sd << endl;
    cout << "Load Factor: " << load << endl;
}
