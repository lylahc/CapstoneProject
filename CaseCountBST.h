//
// Created by Lylah Camire on 4/27/26.
//

#ifndef CAPSTONEPROJECT_CASECOUNTBST_H
#define CAPSTONEPROJECT_CASECOUNTBST_H
#include "DiseaseReport.h"
#include <vector>


class CaseCountBST {
public:
    CaseCountBST(); //constructor
    ~CaseCountBST(); //destructor
    void insert(const DiseaseReport& report); //adds reports to BST, reports w lower severity go left, higher severity go right
    void rangeQuery(double low, double high) const; //finds all reports w severity score between low and high
    std::vector<DiseaseReport> rangeQueryBenchmark(double low, double high) const; //specifically just for benchmarking so it doesnt print
    void printInOrder() const; //prints all reports of severity score from lowest to highest

private:
    //each node holds a DiseaseReport and two pointers one to left and one to right
    struct Node {
        DiseaseReport report;
        Node* left;
        Node* right;
        Node(const DiseaseReport& r) : report(r), left(nullptr), right(nullptr) {} //sets boths pointers to nullptr
    };

    Node* root; //top node
    Node* insert(Node* node, const DiseaseReport& report); //helper for inserting
    void rangeQuery(Node* node, double low, double high, std::vector<DiseaseReport>& result) const; //helper for range queries, severity scores between low and high
    void printInOrder(Node* node) const; //helper for printing
    void destroy(Node* node); //helper for destructor
};


#endif //CAPSTONEPROJECT_CASECOUNTBST_H