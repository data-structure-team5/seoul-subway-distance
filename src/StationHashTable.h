#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include "DynamicArray_vector.h"

// 역 이름을 키로 사용하고, 그 역의 호선별 정점 번호를 한곳에 모은다.
class StationHashTable {
public:
    using VertexList = DynamicArray<int>;

    StationHashTable();
    ~StationHashTable();

    StationHashTable(const StationHashTable&) = delete;
    StationHashTable& operator=(const StationHashTable&) = delete;

    // 새 역 이름을 추가하면 true, 기존 역에 정점 번호를 추가하면 false.
    bool insert(const std::string& name, int vertex);

    // 못 찾으면 nullptr. 반환한 목록의 주소는 테이블이 살아 있는 동안 유지된다.
    const VertexList* find(const std::string& name) const;

private:
    struct Entry {
        std::string name;
        std::uint64_t hash;
        VertexList vertices;
        Entry* next;

        Entry(const std::string& name, std::uint64_t hash, int vertex, Entry* next);
    };

    DynamicArray<Entry*> buckets_;
    std::size_t stationCount_ = 0;

    static std::uint64_t hashName(const std::string& name);
    Entry* findEntry(const std::string& name, std::uint64_t hash) const;
    void rehash(std::size_t bucketCount);
};
