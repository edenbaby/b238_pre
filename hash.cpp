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

int hash1::hashFunction(string key, int slotsNum)
{
    int hashIndex = 0;
    int i = 0;

    for (char c: key)
    {
        hashIndex += power(c, i) % 2147483647;
    }

    return hashIndex % slotsNum;
}

void hash1::add(string key)
{
    int index = hashFunction(key, numSlots);

    //hashtable[index] = key;
    hashtable[index].insertTail(key);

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
    //cout<<mean<< endl;

    for (int i = 0; i < numSlots; i++) 
    {
        standardDeviation += ((hashtable[i].getLength() - mean) * (hashtable[i].getLength() - mean));
    }

    cout << sqrt(standardDeviation / numSlots) << endl;
}