//
// Created by Lylah Camire on 4/29/26.
//

#ifndef CAPSTONEPROJECT_CDCCLIENT_H
#define CAPSTONEPROJECT_CDCCLIENT_H
#include "DiseaseReport.h"
#include <vector>
#include <string>

class CDCClient {
public:
    //loads flu data from a local JSON file
    std::vector<DiseaseReport> loadFromFile(const std::string& filename);
};

#endif //CAPSTONEPROJECT_CDCCLIENT_H