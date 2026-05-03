//
// Created by Lylah Camire on 4/22/26.
//

#ifndef CAPSTONEPROJECT_DISEASEREPORT_H
#define CAPSTONEPROJECT_DISEASEREPORT_H
#include <string>

class DiseaseReport
{
public:
    std::string region; //stores the state from API
    int epiweek; //stores week number from API
    int num_ili; //stores number of influenza-like illness cases that week in that region
    int num_patients; //stores total number of patients seen that week
    double wili; //stores weighted ili percentage (percentage of doctor visits in a region that week where the patient had flu-like symptoms)
    double severityScore; //uses wili and num_patients to rank regions against each other

    //constructor - creates new DiseaseReport object
    DiseaseReport(std::string region, int epiweek, int num_ili, int num_patients, double wili);

    void computeSeverity(); //function that calculates severityScore
    void print() const;
};


#endif //CAPSTONEPROJECT_DISEASEREPORT_H