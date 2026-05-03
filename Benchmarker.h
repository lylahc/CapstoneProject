//
// Created by Lylah Camire on 5/3/26.
//

#ifndef CAPSTONEPROJECT_BENCHMARKER_H
#define CAPSTONEPROJECT_BENCHMARKER_H

#include "DiseaseReport.h"
#include "AlertHeap.h"
#include "RegionHashTable.h"
#include "CaseCountBST.h"
#include <vector>
#include <string>

class Benchmarker {
public:
    void runAll(const std::vector<DiseaseReport>& reports); //runs every benchmark and print results

private:
    void benchmarkInsert(const std::vector<DiseaseReport>& reports); //times how long it takes to insert all 260 reports into heap vs vector
    void benchmarkSearch(const std::vector<DiseaseReport>& reports); //times how long it takes to look up regions in hash table vs vector one by one
    void benchmarkRangeQuery(const std::vector<DiseaseReport>& reports); //times BST range query vs scanning very element in vector to find ones in range
    //prints benchmarks
    void printResult(const std::string& operation,
                 const std::string& structure,
                 double latencyMs,
                 double throughput,
                 size_t memoryBytes);
};


#endif //CAPSTONEPROJECT_BENCHMARKER_H