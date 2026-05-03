//
// Created by Lylah Camire on 4/22/26.
//

#include "RegionHashTable.h"

//constructor initializing table
RegionHashTable::RegionHashTable(int size){
    this->size = size;
    table.resize(size); //creates slots in table, because vectors start with zero
}

//taking string and returning an int
int RegionHashTable::hash(const std::string& region) const {
    int sum = 0;
    for (char c : region) {
        sum += c;
    }
    return sum % size; //taking the ASCII values and using mod so that the number can fit within table size
}

//insert or update a region's report in table
void RegionHashTable::insert(const DiseaseReport& report) {
    int index = hash(report.region); //gets slot index
    for (DiseaseReport& existing : table[index]) { //check if region already exists in a slot
        if (existing.region == report.region) {
            existing = report; //region found...updates slot for region with new report
            return;
        }
    }
    table[index].push_back(report); //region not found...add it to slot's list
}

//search for a region's report by region code
//returns a pointer to the report if found, nullptr if not found
DiseaseReport* RegionHashTable::search(const std::string& region) {
    int index = hash(region); //gets slot index for region

    for (DiseaseReport& report : table[index]) { //loops through list at that slot
        if (report.region == region) {
            return &report; //found, returns a pointer to it
        }
    }
    return nullptr; //not found
}

//print all entries in table
void RegionHashTable::printAll() const {
    for (int i = 0; i < size; i++) { //loops through every slot in table
        for (const DiseaseReport& report : table[i]) { //for each slot loops thorough each report
            report.print(); //print that report's details
        }
    }
}