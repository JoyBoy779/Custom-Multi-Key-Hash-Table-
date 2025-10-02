#pragma once
#include "HashBase.h"
#include <string>
#include <memory> // NEW: Include for std::shared_ptr

class AccountHash : public HashBase {
public:
    int hashFunction(const std::string& key) const override {
        // Simple djb2 hash for strings
        unsigned long hash = 5381;
        for (char c : key) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash % BUCKET_SIZE;
    }

    // CHANGE: Accept a shared_ptr
    void insert(std::shared_ptr<BankRecord> record) {
        int idx = hashFunction(record->account_no);
        // HashNode constructor will store the shared_ptr
        table[idx].push_back(HashNode(record));
    }

    BankRecord* search(const std::string& account_no) {
        int idx = hashFunction(account_no);
        for (auto& node : table[idx]) {
            if (node.record->account_no == account_no)
                // CHANGE: Return the raw pointer from the shared pointer
                return node.record.get(); 
        }
        return nullptr;
    }
    // NEW: Deletes the record from this hash table
    void remove(const std::string& account_no) {
        int idx = hashFunction(account_no);
        auto& bucket = table[idx];
        
        // Use an iterator to traverse and remove the node
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            // Compare against the stored shared_ptr's raw pointer
            if (it->record->account_no == account_no) {
                bucket.erase(it);
                return; // Found and removed
            }
        }
    }
};