#include "passserver.h"

PassServer::PassServer(size_t size) : ht(size) {}  // Initializes with a hash table of the given size
PassServer::~PassServer(){}                      // Destructor

bool PassServer::load(const char *filename){
    std::ifstream file(filename);                 // Opens the file
    if (!file.is_open()) {
        return false;                            // File open failure
    }
    
    std::string username;
    std::string password;
    while (file >> username >> password) {
        std::string encryptedPassword = encrypt(password);  // Encrypts password
        std::pair<std::string, std::string> kv(username, encryptedPassword);  // Creates pair
        ht.insert(kv);                          // Inserts into hash table
    }
    file.close();                               // Closes file
    return true;                                // Success
}

bool PassServer::addUser(std::pair<std::string, std::string> & kv){
    kv.second = encrypt(kv.second);             // Encrypts password
    return ht.insert(kv);                      // Inserts into hash table
}

bool PassServer::addUser(std::pair<std::string, std::string> && kv){
    kv.second = encrypt(kv.second);             // Encrypts password
    return ht.insert(std::move(kv));           // Inserts with move semantics
}

bool PassServer::removeUser(const std::string & k){
    return ht.remove(k);                       // Removes user from hash table
}

bool PassServer::changePassword(const std::pair<std::string, std::string> & p, const std::string & newpassword){
    std::string encryptOldPass = encrypt(p.second);    // Encrypts old password
    std::string encrypNewPass = encrypt(newpassword); // Encrypts new password

    if(!ht.contains(p.first))                    // Checks if user exists
        return false;

    std::string currPass = ht.getpassword(p.first); // Gets current password
    if(currPass != encryptOldPass || newpassword == p.second) // Validates passwords
        return false;

    ht.remove(p.first);                          // Removes old user data
    ht.insert(std::make_pair(p.first, encrypNewPass)); // Inserts new password
    return true;
}

bool PassServer::find(const std::string & user){
    return ht.contains(user);                   // Checks if user exists
}

std::string PassServer::decodepw(const std::string & s) {
    // return base64::decode(s);                 // Decodes base64 (commented out)
    char decoded[1024]; // Adjust size as needed
    base64_decode(s.c_str(), decoded, s.size()); // Decodes base64
    return std::string(decoded);                // Returns decoded password
}

void PassServer::dump(){
    ht.dump();                                  // Dumps hash table data
}

size_t PassServer::size() {
    return ht.size();                          // Returns number of key-value pairs
}

size_t PassServer::cells(){
    return ht.cell();                         // Returns number of cells
}

bool PassServer::write_to_file(const char *filename){
    return ht.write(filename);                // Writes hash table data to file
}

std::string PassServer::encrypt(const std::string & str){
    // return base64::encode(str);              // Encodes base64 (commented out)
    char encoded[1024]; // Adjust size as needed
    base64_encode(str.c_str(), encoded, str.size(), 1); // Encodes with base64
    return std::string(encoded);              // Returns encoded string
}