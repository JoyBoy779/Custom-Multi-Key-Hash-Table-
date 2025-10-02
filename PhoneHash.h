#pragma once
#include "HashBase.h"
#include <string>
#include <memory> // NEW: Include for std::shared_ptr

class PhoneHash : public HashBase {
public:
    int hashFunction(const std::string& key) const override {
        // Simple xor-based hash for demo
        unsigned long hash = 0;
        for (char c : key) hash ^= (hash << 5) + c + (hash >> 2);
        return hash % BUCKET_SIZE;
    }

    // CHANGE: Accept a shared_ptr
    void insert(std::shared_ptr<BankRecord> record) {
        int idx = hashFunction(record->phone);
        // HashNode constructor will store the shared_ptr
        table[idx].push_back(HashNode(record));
    }

    BankRecord* search(const std::string& phone) {
        int idx = hashFunction(phone);
        for (auto& node : table[idx]) {
            if (node.record->phone == phone)
                // CHANGE: Return the raw pointer from the shared pointer
                return node.record.get();
        }
        return nullptr;
    }
    void remove(const std::string& phone) {
        int idx = hashFunction(phone);
        auto& bucket = table[idx];

        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->record->phone == phone) {
                bucket.erase(it);
                return; 
            }
        }
    }
};