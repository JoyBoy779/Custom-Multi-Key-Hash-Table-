#pragma once
#include "BankRecord.h"
#include <list>
#include <vector>
#include <memory> // NEW: Include for std::shared_ptr

struct HashNode {
    // CHANGE: Store a shared_ptr to manage object lifetime
    std::shared_ptr<BankRecord> record;
    HashNode(std::shared_ptr<BankRecord> rec) : record(rec) {}
};

class HashBase {
protected:
    static const int BUCKET_SIZE = 10007;  // Prime bucket count
    std::vector<std::list<HashNode>> table;

public:
    HashBase() : table(BUCKET_SIZE) {}
    virtual int hashFunction(const std::string& key) const = 0;
};