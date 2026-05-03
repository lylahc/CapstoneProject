//
// Created by Lylah Camire on 4/27/26.
//

#include "CaseCountBST.h"
#include "DiseaseReport.h"
#include <iostream>
#include <iomanip>

//constructor, initializes empty tree
CaseCountBST::CaseCountBST() {
    root = nullptr;
}

//destructor
CaseCountBST::~CaseCountBST() {
    destroy(root);
}

//deletes all nodes in tree
void CaseCountBST::destroy(Node* node) {
    if (node == nullptr) return; { //if null, nothing to delete
        destroy(node->left); //delete left subtree
        destroy(node->right); //delete right subtree
        delete node; //delete current node
    }
}

//insert, starts recursion at root
void CaseCountBST::insert(const DiseaseReport& report) {
    root = insert(root, report);
}

//takes node and report and returns node pointer
CaseCountBST::Node* CaseCountBST::insert(Node* node, const DiseaseReport& report)
{
    if (node == nullptr) { //if empty spot, create new node here
        return new Node(report);
    }
    if (report.severityScore < node->report.severityScore) { //if report's severity is less than current node, goes left
        node->left = insert(node->left, report);
    }
    else if (report.severityScore > node->report.severityScore) { //if severity greater, goes right
        node->right = insert(node->right, report);
    }
    return node;
}

//range query, starts recursion at root
void CaseCountBST::rangeQuery(double low, double high) const {
    std::vector<DiseaseReport> result; //empty vector to collect reports that fall in this range
    rangeQuery(root, low, high, result); //starts recursion at root

    //print all reports collected
    std::cout << "Regions with severity between " << std::fixed << std::setprecision(0) << low << " and " << high << ":" << std::endl;
    for (const DiseaseReport& report : result) {
        report.print();
    }
}

//takes current node, range boundaries, and result vector to fill up
void CaseCountBST::rangeQuery(Node* node, double low, double high, std::vector<DiseaseReport>& result) const {
    if (node == nullptr) return; //if empty node, nothing to check
    if (node->report.severityScore > low) { //if nodes severity is greater than low, may be nodes in left subtree in range
        rangeQuery(node->left, low, high, result);
    }
    if (node->report.severityScore >= low && node->report.severityScore <= high) { //current node falls in range
        result.push_back(node->report);
    }
    if (node->report.severityScore < high) { //current node is less than high, may be nodes in right subtree in range
        rangeQuery(node->right, low, high, result);
    }
}

//range query without printing for benchmarking
std::vector<DiseaseReport> CaseCountBST::rangeQueryBenchmark(double low, double high) const {
    std::vector<DiseaseReport> result;
    rangeQuery(root, low, high, result);
    return result;
}

//print in order, starts recursion at root
void CaseCountBST::printInOrder() const {
    printInOrder(root);
}

//takes current node we're looking at
void CaseCountBST::printInOrder(Node* node) const {
    if (node == nullptr) return; //if empty, stop
    printInOrder(node->left); //print eveything in left subtree
    node->report.print(); //print current node
    printInOrder(node->right); //print eveything in right subtree

}



