//
// Created by Lylah Camire on 4/22/26.
//

#ifndef CAPSTONEPROJECT_REGIONHASHTABLE_H
#define CAPSTONEPROJECT_REGIONHASHTABLE_H
#include "DiseaseReport.h"
#include <vector>
#include <list>
#include <string>

class RegionHashTable
{
public:
    //constructor passing in number of slots in table
    RegionHashTable(int size);
    void insert(const DiseaseReport& report); //adds a report to table
    DiseaseReport* search(const std::string& region); //looks up region by name and returns a pointer to its report
    void printAll() const; //prints every entry in table

private:
    int size; //stores how many slots table has
    std::vector<std::list<DiseaseReport>> table; //vector containing DiseaseReport objects
    int hash(const std::string& region) const; //takes region string and turns it into an index number
};


#endif //CAPSTONEPROJECT_REGIONHASHTABLE_H