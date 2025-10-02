#pragma once
#include "HashBase.h"
#include <string>
#include <memory> // NEW: Include for std::shared_ptr

class EmailHash : public HashBase {
public:
    int hashFunction(const std::string& key) const override {
        // Simple sum hash for illustration
        unsigned long hash = 0;
        for (char c : key) hash += c;
        return hash % BUCKET_SIZE;
    }

    // CHANGE: Accept a shared_ptr
    void insert(std::shared_ptr<BankRecord> record) {
        int idx = hashFunction(record->email);
        // HashNode constructor will store the shared_ptr
        table[idx].push_back(HashNode(record));
    }

    BankRecord* search(const std::string& email) {
        int idx = hashFunction(email);
        for (auto& node : table[idx]) {
            if (node.record->email == email)
                // CHANGE: Return the raw pointer from the shared pointer
                return node.record.get();
        }
        return nullptr;
    }
    void remove(const std::string& email) {
        int idx = hashFunction(email);
        auto& bucket = table[idx];

        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->record->email == email) {
                bucket.erase(it);
                return; 
            }
        }
    }
};