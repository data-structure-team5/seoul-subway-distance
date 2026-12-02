#include "StationHashTable.h"
#include <utility>

StationHashTable::Entry::Entry(const std::string& name, std::uint64_t hash,
                               int vertex, Entry* next)
    : name(name), hash(hash), next(next) {
    vertices.push_back(vertex);
}

StationHashTable::StationHashTable() {
    rehash(8);
}

StationHashTable::~StationHashTable() {
    for (Entry* entry : buckets_) {
        while (entry != nullptr) {
            Entry* next = entry->next;
            delete entry;
            entry = next;
        }
    }
}

bool StationHashTable::insert(const std::string& name, int vertex) {
    const std::uint64_t hash = hashName(name);
    if (Entry* entry = findEntry(name, hash)) {
        entry->vertices.push_back(vertex);
        return false;
    }

    const std::size_t bucketCount = buckets_.size();
    // 서로 다른 역 이름이 칸 수의 75%를 넘기 전에 칸을 두 배로 늘린다.
    if (stationCount_ >= bucketCount - bucketCount / 4) {
        rehash(bucketCount * 2);
    }

    Entry*& head = buckets_[hash % buckets_.size()];
    head = new Entry(name, hash, vertex, head);
    ++stationCount_;
    return true;
}

const StationHashTable::VertexList* StationHashTable::find(const std::string& name) const {
    const Entry* entry = findEntry(name, hashName(name));
    return entry != nullptr ? &entry->vertices : nullptr;
}

std::uint64_t StationHashTable::hashName(const std::string& name) {
    // FNV-1a로 UTF-8 바이트를 순서대로 섞는다. 오버플로는 부호 없는 64비트에서 순환한다.
    std::uint64_t hash = 14695981039346656037ULL;
    for (unsigned char byte : name) {
        hash ^= byte;
        hash *= 1099511628211ULL;
    }
    return hash;
}

StationHashTable::Entry* StationHashTable::findEntry(const std::string& name,
                                                    std::uint64_t hash) const {
    // 같은 칸에 들어간 이름은 그 칸의 연결 리스트에서 비교한다.
    for (Entry* entry = buckets_[hash % buckets_.size()]; entry != nullptr; entry = entry->next) {
        if (entry->hash == hash && entry->name == name) {
            return entry;
        }
    }
    return nullptr;
}

void StationHashTable::rehash(std::size_t bucketCount) {
    DynamicArray<Entry*> enlarged;
    enlarged.reserve(bucketCount);
    for (std::size_t i = 0; i < bucketCount; ++i) {
        enlarged.push_back(nullptr);
    }

    // 노드는 유지하고 연결만 바꿔, 이전에 반환한 정점 목록 주소를 보존한다.
    for (Entry* entry : buckets_) {
        while (entry != nullptr) {
            Entry* next = entry->next;
            Entry*& newHead = enlarged[entry->hash % bucketCount];
            entry->next = newHead;
            newHead = entry;
            entry = next;
        }
    }
    buckets_ = std::move(enlarged);
}
