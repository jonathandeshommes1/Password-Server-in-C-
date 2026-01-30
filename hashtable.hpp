template<typename K, typename V>
HashTable<K,V>::HashTable(size_t size){
      size_t prime_size = prime_below(size);
    if (prime_size == 0) 
        throw std::runtime_error("No suitable prime found for the hash table size");
    
  htable.resize(size);
  vector_size = prime_size;
  count = 0;
}

template<typename K, typename V>
HashTable<K,V>::~HashTable(){ 
  makeEmpty();
  htable.resize(0);
  vector_size = 0;

} 

template<typename K, typename V>                                                
bool HashTable<K,V>::contains(const K & k){
  int index = myhash(k);                                                  
  for (auto & pair : htable[index]){                                  //<pair<K,V>> pair; 
    if (pair.first == k)
      return true;         // key already exists
  }
  return false;
} 

template<typename K, typename V>                             
bool HashTable<K,V>::match(const std::pair<K,V> & kv){
  if(!contains(kv.first))
    return false;
  
  int index = myhash(kv.first);
  for (auto & pair : htable[index]){
    if (pair.first == kv.first){
        if(pair.second == kv.second)
            return true;            // key-value pair exists
    }
  }
  return false;
}   

template<typename K, typename V>
bool HashTable<K,V>::insert(const std::pair<K,V> & kv){
  if (contains(kv.first))
    return false;     

  int index = myhash(kv.first);
  htable[index].push_back(kv);
  count++;

  if(count > vector_size)
    rehash();
  return true;
} 

template<typename K, typename V>
bool HashTable<K,V>::insert (std::pair<K, V> && kv){
  if (contains(kv.first))
    return false;   

  int index = myhash(kv.first);
  htable[index].push_back(std::move(kv));
  count++;
  if(count > vector_size)
    rehash();
  return true;
} 

template<typename K, typename V>
bool HashTable<K,V>::remove(const K & k){
  if(!contains(k))
    return false;
  
  int index = myhash(k);
  auto & cell = htable[index];                                 //list<pair<k,v>>
  for(auto itr = cell.begin(); itr != cell.end(); itr++){
    if(itr->first == k){
      cell.erase(itr);
      count--;
      return true;
    }
  }
  return false;
} 

template<typename K, typename V>
void HashTable<K,V>::clear(){
  makeEmpty();
} 
                                                      
template<typename K, typename V>
string HashTable<K,V>::getpassword(const string & s){
  int index = myhash(s);

  for(const auto& pair : htable[index]){              // Iterate over the list at the hashed index
    if(pair.first == s)
      return pair.second;                             // Return the associated password
  }
  return "";
}

template<typename K, typename V>
bool HashTable<K,V>::load(const char *filename){
  clear();

  std::ifstream in1(filename);
  if(!in1.is_open())
    return false;

  string line;
  while(getline(in1,line)){
    std::istringstream iss(line);
    K key;
    V value;

    if(!(iss >> key >> value)){
      in1.close();
      return false;
    }

    if(!insert(std::make_pair(key, value))){
      in1.close();
      return false;
    }
  }
  in1.close();
  return true;
}  

template<typename K, typename V>
void HashTable<K,V>::dump(){
  for(int index = 0; index < vector_size; index++){
    cout << "Cell " << index << " : ";
    const auto& cell = htable[index];       // Retrieve the list at the current index
          
    for (auto it = cell.begin(); it != cell.end(); ++it) {  // Iterate over the list and print key-value pairs
      cout << it->first << " " << it->second;
      if (std::next(it) != cell.end()) 
          cout << "; "; 
            
    }
        cout << endl;                                    // Move to the next line after each cell
    }
}   

template<typename K, typename V>
bool HashTable<K,V>::write(const char *filename){
  std::ofstream out1(filename);

    if (!out1.is_open()) {
      return false; // File could not be opened
    }
  
  for(int index = 0; index < vector_size; index++){
    out1 << "Cell " << index << " : ";
    const auto& cell = htable[index];       // Retrieve the list at the current index
          
    for (auto it = cell.begin(); it != cell.end(); ++it) {  // Iterate over the list and print key-value pairs
      out1 << it->first << " " << it->second;
      if (std::next(it) != cell.end()) 
          out1 << "; ";        
    }
    out1 << endl;                                    // Move to the next line after each cell
  }
    out1.close();
    return true;
}    

template<typename K, typename V>
void HashTable<K,V>::makeEmpty(){
    for(int index = 0; index < vector_size; ++index)
        htable[index].clear();                      // Clear each list in the hash table 
    count = 0; 
}                                                   //for (auto& cell : htable) cell.clear(); 

template<typename K, typename V>
void HashTable<K, V>::rehash() {
    size_t new_size = prime_below(2 * vector_size);
    if (new_size == 0) 
        throw std::runtime_error("No suitable prime found for rehashing");
    

    // Initialize the new hash table
    std::vector<std::list<std::pair<K, V>>> new_htable(new_size);

    // Rehash all existing key-value pairs into the new table
    for (size_t i = 0; i < vector_size; ++i) {
        for (const auto& pair : htable[i]) {
            size_t new_index = std::hash<K>{}(pair.first) % new_size;
            new_htable[new_index].push_back(pair);
        }
    }

    // Replace the old table with the new one
    htable = std::move(new_htable);
    vector_size = new_size;
}  


template <typename K, typename V>
size_t HashTable<K, V>::myhash(const K& k)  {
    static std::hash<K> hf;
    return hf(k) % vector_size;
}


// returns largest prime number <= n or zero if input is too large
// This is likely to be more efficient than prime_above(), because
// it only needs a vector of size n
template <typename K, typename V>
unsigned long HashTable<K, V>::prime_below (unsigned long n)
{
  if (n > max_prime)
    {
      std::cerr << "** input too large for prime_below()\n";
      return 0;
    }
  if (n == max_prime)
      return max_prime;
  
  if (n <= 1)
    {
		  std::cerr << "** input too small \n";
      return 0;
    }

  // now: 2 <= n < max_prime
  std::vector <unsigned long> v (n+1);
  setPrimes(v);
  while (n > 2)
    {
      if (v[n] == 1)
	      return n;
        --n;
    }

  return 2;
}

//Sets all prime number indexes to 1. Called by method prime_below(n) 
template <typename K, typename V>
void HashTable<K, V>::setPrimes(std::vector<unsigned long>& vprimes)
{
  int i = 0;
  int j = 0;

  vprimes[0] = 0;
  vprimes[1] = 0;
  int n = vprimes.capacity();                // number of elemnts vector can hold

  for (i = 2; i < n; ++i)
    vprimes[i] = 1;

  for( i = 2; i*i < n; ++i)
    {
      if (vprimes[i] == 1)
        for(j = i + i ; j < n; j += i)
          vprimes[j] = 0;
    }
}

