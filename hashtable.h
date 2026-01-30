#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <list>
#include <vector>
#include <iterator>
#include <sstream>
#include <functional>
#include <utility>
#include <fstream>
using namespace std;

namespace cop4530{
static const unsigned int max_prime = 1301081;
static const unsigned int default_capacity = 101;

template <typename K, typename V>
class HashTable{
    public:
        HashTable(size_t size = default_capacity);                                       //Create a hash table, where the size of the vector
        ~HashTable();                                                 //Delete all elements in hash table.
        bool contains(const K & k);                                   //check if key k is in the hash table.
        bool match(const std::pair<K,V> & kv);                        //check if key-value pair is in the hash table.
        bool insert(const std::pair<K,V> & kv);                       //add the key-value pair kv into the hash table.
        bool insert (std::pair<K, V> && kv);                          //add the key-value pair kv into the hash table.
        bool remove(const K & k);                                     //delete the key k and the corresponding value if it is in the hash table.
        void clear();                                                 //delete all elements in the hash table
       size_t size(){ return count;} 
       size_t cell(){ return vector_size;}

        string getpassword(const string & s);                         //Returns the encrypted password for the user passed in
        bool load(const char *filename);                              //load the content of the file with name filename into the hash table
        void dump();                                                  //display all entries in the hash table.
        bool write(const char *filename);                             //write all elements in the hash table into a file with name filename.

    
    private:
        void makeEmpty();                                              //delete all elements in the hash table
        void rehash(); 
                                                       //Rehash function. 
        size_t myhash(const K &k);                                     //return the index of the vector entry where k should be stored. return hash value 0 -vectorsize
        unsigned long prime_below (unsigned long);                     //closest prime number to passed in size
        void setPrimes(std::vector<unsigned long>& vprimes);                                           //index isprime?
        size_t count;                                              // number of elements in table
        vector<list<pair<K,V> > > htable;                                //each index contains a list, inside the list each element is a pair of things(k,V) username and password
        size_t vector_size; 
                                                   // number of index in hash table

};
#include "hashtable.hpp"
}
 
#endif
