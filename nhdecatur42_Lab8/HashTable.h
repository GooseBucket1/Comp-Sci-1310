/*
	File name: HashTable.h
	Writen by: Noelle Decatur
	Purpose: 
*/
#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>
#include <string>
#include<iomanip>
using namespace std;

// Complete TODOs in this given file. Do not use map or unordered_map.
template <typename T>
class HashTable {
	private:
		struct HashEntry {
			string key;
			T value;
			HashEntry* next;
		};
		int tableSize;
		HashEntry** hashArray;
		int entries;

		//compute & return bucket index based on the key
		int indexFor(string key) {
			// TODO: hash every character using h = (h * 31 + ch) % tableSize.
			// Convert the character to unsigned char before adding it.
			int h = 0;
			for (int i = 0; i <static_cast<int>(key.length()); i++) {
				char ch = key[i];
				h = (h * 31 +static_cast<unsigned char>(ch)) % tableSize;
			}
			
			return h;
		}
	
	public:
		//constructor
		HashTable(int size) {
			tableSize = size;
			entries = 0;
			//TODO: create the hash table
			hashArray = new HashEntry*[tableSize];
			//TODO: set all buckets in hash table to NULL
			for(int i = 0; i < tableSize; i++)
				hashArray[i] = nullptr;
		}
		
		//destructor
		~HashTable() {
			// TODO: delete every node in every chain, then delete[] hashArray.
			delete [] hashArray;
		}
		
		/*
			The function below (overloading = operator) prevents assigning one existing hash table to another because this could cause memory leaks, dangling pointers, and double deletion, You do not need to change this line.
		*/
		HashTable& operator=(HashTable& other) = delete;


		/*
			Function: putValue()
			Purpose: To add an item to the hashTable with a given key & value
					 If a duplicate item, then update existing value.
			Returns: true if was able to add the item and false when just 
					 updating value (if duplicate)
		*/
		bool putValue(string key, T value) {
			// TODO: traverse the WHOLE chain for this key; update or insert.
			int bucketIndex = indexFor(key);

			HashEntry* entry = hashArray[bucketIndex];

			while (entry != nullptr){
				if (entry -> key == key){
					entry -> value = value;
					return false;
				}
				entry = entry -> next;
			}
			HashEntry* newHE = new HashEntry;
			newHE->key = key;
			newHE->value = value;
			newHE->next = hashArray[bucketIndex];
			hashArray[bucketIndex] = newHE;

			entries++;
			return true;

		}
		
		/*
			Function: getValue()
			Purpose: To retrieve an item given key & value
			Returns: true if was able to find the item and false when item
			         wasn't found
		*/			
		bool getValue(string key, T& value) {
			// TODO: return true and write to value when the key is found.
			int bucketIndex = indexFor(key);

			if(hashArray[bucketIndex] == NULL){
				return false;
			}else{
				HashEntry *entry = hashArray[bucketIndex];
				while(entry != NULL && entry->key != key)
					entry = entry->next;
				if(entry == NULL)
					return false;
				else
					value = entry->value;
					return true;
			}
		}
		
		/*
			Function: removeValue()
			Purpose: To remove an item with a given key
			Returns: true if was able to find the item and remove it and false otherwise
		*/			
		bool removeValue(string key) {
			// TODO: unlink and delete an entry (head, middle, or tail).
			bool removed = false;
			HashEntry *entry;
			HashEntry *prevEntry;
			int bucketIndex = indexFor(key);

			if(hashArray[bucketIndex] != NULL){

				prevEntry = NULL;
				entry = hashArray[bucketIndex];
				while((entry->next != NULL) && (entry->key != key)){
					
					prevEntry = entry;
					entry = entry ->next;
				}
				
				if(entry->key == key){
					
					if(prevEntry == NULL){
						HashEntry *nextEntry = entry->next;
						delete entry;
						hashArray[bucketIndex] = nextEntry;
					}
					else{
						HashEntry *next = entry->next;
						delete entry;
						prevEntry->next = next;
					}
					removed = true;
				}
			}
			return removed;
		}
		
		//accessor functions
		int getSize() const { 
			return entries; 
		}
		int getBucketCount() const { 
			return tableSize; 
		}
		int bucketIndex(string key) const { 
			return indexFor(key); 
		}
		
		
		int bucketLength(int index) {
			// TODO: count nodes in this bucket (return -1 for an invalid index).
			if (index < 0 || index >= tableSize)
				return -1;
			int count = 0;

			HashEntry* entry = hashArray[index];

			while (entry != NULL){
				count++;
				entry = entry -> next;
			}

			return count;
		}
		
		
		void printBucket(int index) {
			// TODO: display the keys in the chain, or report an invalid index.
			HashEntry* entry = hashArray[index];
			while(entry != NULL){
				cout << entry ->key << endl;
				entry = entry -> next;
			}
		}
		
		
		void printHashTable() {
			// TODO: display every bucket and its chain.

			cout << "---------------\n";
			for (int i = 0; i < tableSize; i++){
				if(hashArray[i] != NULL){
					HashEntry* entry = hashArray[i];

					while(entry->next != NULL){
						cout << "---->" << setw(8) << entry->value << "\n";
						entry = entry -> next; 
					}
					cout << "---->" << setw(8) << entry->value << "\n";

				}else
					cout << setw(8) << "NULL" << "\n";
			}
			cout << "----------------\n\n";
		}
		
		
		void printStatistics() {
			// TODO: total unique videos, buckets, occupied/collision buckets,
			// longest chain, and average entries per bucket.

			int occupied = 0;
			int collision = 0;
			int longestChain = 0;
			double avgEnt = 0.0;

			for(int i = 0; i < tableSize; i++){
				int len = bucketLength(i);
				if(len > 0){
					occupied++;
					if(len > 1){
						collision++;
					}
					if(len >longestChain){
						longestChain = len;
					}
				}
			}
			if(tableSize == 0){
				avgEnt = 0.0;
			}else{
				avgEnt = static_cast<double>(entries) / tableSize;
			}
			cout << "Unique videos: " << entries;
			cout << "\nBuckets: " << tableSize;
			cout << "\nOccupied buckets: " << occupied;
			cout << "\nBuckets with collisions: " << collision;
			cout << "\nLongest chain: " << longestChain;
			cout << "\nAverage entries per bucket (load factor): " << avgEnt << "\n\n";
		}
};
#endif
