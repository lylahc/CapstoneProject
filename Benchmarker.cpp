//
// Created by Lylah Camire on 5/3/26.
//

#include "Benchmarker.h"
#include <iostream>
#include <chrono> //helps measure how long code took
#include <iomanip> //helps format cleanly

//prints benchmark results
void Benchmarker::printResult(const std::string& operation,
                               const std::string& structure,
                               double latencyMs,
                               double throughput,
                               size_t memoryBytes) {
    std::cout << std::left //text left alinged
             << std::setw(20) << operation //column width to 20 characters
             << std::setw(20) << structure
             << std::fixed << std::setprecision(4) << latencyMs << "ms" //prints latency with only 4 decimal places
             << "\t\t"
             << std::setprecision(0) << throughput << " ops/sec" //prints throughput with no decimal places
             << "\t\t"
             << memoryBytes << " bytes"
             << std::endl;
}

//benchmarks insertion into heap vs vector
void Benchmarker::benchmarkInsert(const std::vector<DiseaseReport>& reports) {
    int n = reports.size(); //stores number of reports

    AlertHeap heap; //creates empty heap to benchmark
    auto start = std::chrono::high_resolution_clock::now(); //records current time before inserting
    for (const DiseaseReport& r : reports) { //inserts all 260 reports into heap
        heap.insert(r);
    }
    auto end = std::chrono::high_resolution_clock::now(); //records time after all insertions
    double heapMs = std::chrono::duration<double, std::milli>(end - start).count(); //gets difference between end and beginning in milliseconds
    double heapThroughput = n / (heapMs / 1000.0); //calculates throughput (operations per second)
    size_t heapMemory = n * sizeof(DiseaseReport); //estimates memory usage
    printResult("Insert", "AlertHeap", heapMs, heapThroughput, heapMemory); //prints results for heap

    //same this as heap just for vector now
    std::vector<DiseaseReport> vec;
    start = std::chrono::high_resolution_clock::now();
    for (const DiseaseReport& r : reports) {
        vec.push_back(r);
    }
    end = std::chrono::high_resolution_clock::now();
    double vecMs = std::chrono::duration<double, std::milli>(end - start).count();
    double vecThroughput = n / (vecMs / 1000.0);
    size_t vecMemory = n * sizeof(DiseaseReport);
    printResult("Insert", "std::vector", vecMs, vecThroughput, vecMemory);
}

//benchmark search in hash table vs vector
void Benchmarker::benchmarkSearch(const std::vector<DiseaseReport>& reports) {
    int n = reports.size();
    int iterations = 1000;  //run search many times for more accurate timing

    //build the hash table and vector first so its not included in the time
    RegionHashTable table(20);
    std::vector<DiseaseReport> vec;
    for (const DiseaseReport& r : reports) {
        table.insert(r);
        vec.push_back(r);
    }

    //regions to search for
    std::vector<std::string> regions = {"nc", "ca", "tx", "fl", "ny"};

    //hashtable
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) { //searches all 5 regions 1000 times
        for (const std::string& region : regions) {
            table.search(region);
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    double tableMs = std::chrono::duration<double, std::milli>(end - start).count();
    double tableThroughput = (iterations * regions.size()) / (tableMs / 1000.0); //throughput calc
    size_t tableMemory = n * sizeof(DiseaseReport);
    printResult("Search", "HashTable", tableMs, tableThroughput, tableMemory);

    //vector
    auto start2 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) { //vector search has to go though every report one by one until find match
        for (const std::string& region : regions) {
            for (const DiseaseReport& r : vec) {
                if (r.region == region) break;
            }
        }
    }
    auto end2 = std::chrono::high_resolution_clock::now();
    double vecMs = std::chrono::duration<double, std::milli>(end2 - start2).count();
    double vecThroughput = (iterations * regions.size()) / (vecMs / 1000.0);
    size_t vecMemory = n * sizeof(DiseaseReport);
    printResult("Search", "std::vector", vecMs, vecThroughput, vecMemory);
}

//benchmark range query in BST vs vector
void Benchmarker::benchmarkRangeQuery(const std::vector<DiseaseReport>& reports) {
    int n = reports.size();
    int iterations = 100; //run 100 times

    //build the BST and vector before times starts
    CaseCountBST bst;
    std::vector<DiseaseReport> vec;
    for (const DiseaseReport& r : reports) {
        bst.insert(r);
        vec.push_back(r);
    }

    //severity range between 5000 and 15000
    double low = 5000.0;
    double high = 15000.0;

    //BST
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) { //runs BST range query 100 times
        bst.rangeQueryBenchmark(low, high);
    }
    auto end = std::chrono::high_resolution_clock::now();
    double bstMs = std::chrono::duration<double, std::milli>(end - start).count();
    double bstThroughput = iterations / (bstMs / 1000.0); //throughput calc
    size_t bstMemory = n * sizeof(DiseaseReport);
    printResult("RangeQuery", "BST", bstMs, bstThroughput, bstMemory);

    //vector
    auto start2 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) { //checks every single report to see if in range
        for (const DiseaseReport& r : vec) {
            if (r.severityScore >= low && r.severityScore <= high) {
            }
        }
    }
    auto end2 = std::chrono::high_resolution_clock::now();
    double vecMs = std::chrono::duration<double, std::milli>(end2 - start2).count();
    double vecThroughput = iterations / (vecMs / 1000.0);
    size_t vecMemory = n * sizeof(DiseaseReport);
    printResult("RangeQuery", "std::vector", vecMs, vecThroughput, vecMemory);
}

//runs all benchmarks and prints results
void Benchmarker::runAll(const std::vector<DiseaseReport>& reports) {
    std::cout << "\n========== BENCHMARK RESULTS ==========" << std::endl; //header
    std::cout << std::left
              << std::setw(20) << "Operation"
              << std::setw(20) << "Structure"
              << std::setw(16) << "Latency"
              << std::setw(20) << "Throughput"
              << std::setw(10) << "Memory"
              << std::endl;
    std::cout << std::string(86, '-') << std::endl; //divider line

    benchmarkInsert(reports);
    std::cout << std::string(86, '-') << std::endl; //divider line

    benchmarkSearch(reports);
    std::cout << std::string(86, '-') << std::endl; //divider line

    benchmarkRangeQuery(reports);
    std::cout << "========================================" << std::endl;
}