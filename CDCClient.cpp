//
// Created by Lylah Camire on 4/29/26.
//

#include "CDCClient.h"
#include <fstream>
#include <sstream>
#include <iostream>

//loads flu data from JSON file and returns vector of DiseaseReports
std::vector<DiseaseReport> CDCClient::loadFromFile(const std::string& filename) {
    std::vector<DiseaseReport> reports;

    std::ifstream file(filename); //opens file
    if (!file.is_open()) { //checks if file has been opened successfully
        std::cerr << "Error: could not open file " << filename << std::endl;
        return reports;
    }

    //reads entire file into a string at once
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string json = buffer.str();

    //loops though JSON to find every occurence of "\"region\":\"", each time it finds one means start of new record
    size_t pos = 0;
    while ((pos = json.find("\"region\":\"", pos)) != std::string::npos) {
        //after fidning "\"region\":\"" , it skips forward 10 characters (length of "\"region\":\"") to get to actual value, like nc and extracts it
        pos += 10;
        std::string region = json.substr(pos, json.find("\"", pos) - pos);

        //finds "\"epiweek\":", skips past it and extracts week value
        size_t epiPos = json.find("\"epiweek\":", pos);
        epiPos += 10;
        int epiweek = std::stoi(json.substr(epiPos, json.find(",", epiPos) - epiPos)); //converts string into integer

        //finds "\"num_ili\":", skips past it and extracts number of influenza like cases
        size_t iliPos = json.find("\"num_ili\":", pos);
        iliPos += 10;
        int num_ili = std::stoi(json.substr(iliPos, json.find(",", iliPos) - iliPos)); //converts string into integer

        //finds "\"num_patients\":", skips past it and extracts number of patients
        size_t patPos = json.find("\"num_patients\":", pos);
        patPos += 15;
        int num_patients = std::stoi(json.substr(patPos, json.find(",", patPos) - patPos)); //converts string into integer

        //finds "\"wili\":", skips past it and extracts number of weighted influenza like cases
        size_t wiliPos = json.find("\"wili\":", pos);
        wiliPos += 7;
        double wili = std::stod(json.substr(wiliPos, json.find(",", wiliPos) - wiliPos)); //converts string into double

        //creates new DiseaseReport with extracted values
        reports.push_back(DiseaseReport(region, epiweek, num_ili, num_patients, wili));
    }
    //prints how many reports were loaded and returns vector
    std::cout << "Loaded " << reports.size() << " reports from " << filename << std::endl;
    return reports;
}