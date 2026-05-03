#include <iostream>
#include "DiseaseReport.h"
#include "RegionHashTable.h"
#include "AlertHeap.h"
#include "CaseCountBST.h"
#include "CDCClient.h"
#include "Benchmarker.h"

int main() {
    std::cout << "=== FLU SURVEILLANCE SYSTEM ===" << std::endl;

    // Load data
    CDCClient client;
    std::vector<DiseaseReport> reports = client.loadFromFile("fluview.json"); //loads all 260 real flu reports from json file into vector

    //creates all 3 data structures, processes each report one by one
    RegionHashTable table(20);
    AlertHeap heap;
    CaseCountBST bst;
    for (DiseaseReport& report : reports) {
        table.insert(report);
        heap.insert(report);
        bst.insert(report);
    }

    //top 5 alerts
    std::cout << "\n--- TOP 5 SEVERITY ALERTS ---" << std::endl;
    AlertHeap tempHeap = heap; //makes copy of heap, so we can extract without destroying original
    for (int i = 0; i < 5 && !tempHeap.isEmpty(); i++) { //extracts and prints top 5 highest severity score reports
        tempHeap.extractMax().print();
    }

    //hash table lookup
    std::cout << "\n--- CURRENT STATUS OF ALL REGIONS ---" << std::endl;
    std::vector<std::string> regions = {"nc", "ca", "tx", "fl", "ny"};
    for (const std::string& r : regions) {
        DiseaseReport* result = table.search(r); //lookup by region code
        if (result != nullptr) result->print(); //only print if region exists
    }

    // BST range query
    std::cout << "\n--- REGIONS WITH SEVERITY 15000-20000 ---" << std::endl;
    bst.rangeQuery(15000, 20000); //uses tree to find records efficiently between 100000 and 200000

    //runs all 3 benchmarks, comparing hash table, heap, and bst with vector
    Benchmarker benchmarker;
    benchmarker.runAll(reports);

    return 0;
}