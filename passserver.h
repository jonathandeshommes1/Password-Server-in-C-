#ifndef PASSSERVER_H
#define PASSSERVER_H

#include <string>
#include "hashtable.h"
#include "base64.h" 

// The PassServer class manages user credentials with a hash table
class PassServer {
public:
    PassServer(size_t size = cop4530::default_capacity);                    // Constructor initializes the hash table with a default or given size
    ~PassServer();                                                           // Destructor cleans up resources

    bool load(const char *filename);                                         // Loads user data from a file

    bool addUser(std::pair<std::string, std::string> & kv);                  // Adds a user with the given key-value pair
    bool addUser(std::pair<std::string, std::string> && kv);                 // Adds a user with the given key-value pair, taking ownership of the pair

    bool removeUser(const std::string & k);                                  // Removes a user based on the given key (username)

    bool changePassword(const std::pair<std::string, std::string> & p,       // Changes the password for a user, identified by the key-value pair, to a new password
                        const std::string & newpassword);

    bool find(const std::string & user);                                     // Checks if a user exists in the system

    std::string getpassword(const std::string & s) { return ht.getpassword(s); } // Gets the encrypted password for a given username

    std::string decodepw(const std::string & s);                             // Decodes an encrypted password into its original form

    void dump();                                                             // Dumps all user data for debugging or display purposes

    size_t size();                                                           // Returns the number of key-value pairs in the hash table
    size_t cells();                                                          // Returns the number of cells in the hash table

    bool write_to_file(const char *filename);                                // Writes the current state of the user data to a file

private:
    std::string encrypt(const std::string & str);                            // Encrypts a given string for storage or transmission

    cop4530::HashTable<std::string, std::string> ht;                         // Hash table for storing user credentials
};

#endif