//
// Created by Lylah Camire on 4/22/26.
//

#include "DiseaseReport.h"
#include <iostream>
#include <iomanip>

//constructor initializes a DiseaseReport w data from API
DiseaseReport::DiseaseReport(std::string region, int epiweek, int num_ili, int num_patients, double wili) {
    this->region = region; //stores passed-in region into this object's region field
    this->epiweek = epiweek; //stores passed-in epiweek into this object's epiweek field
    this->num_ili = num_ili; //stores passed-in num_ili into this object's num_ili field
    this->num_patients = num_patients; //stores passed-in num_patients into this object's field
    this->wili = wili; //stores passed-in wili into this object's wili field

    this->severityScore = 0.0; //initializes severityScore to 0 before computing the real value
    computeSeverity(); //immediately compute the real severity score
}

//computes the severity score using wili and num_patients
//higher wili and more patients = higher severity = higher priority in the heap
void DiseaseReport::computeSeverity() {
    severityScore = (wili / 100.0) * num_patients;
}

//prints a summary of report
void DiseaseReport::print() const{
    std::cout << "Region: " << region
            << " | Week: " << epiweek
            << " | ILI Cases: " << num_ili
            << " | wili: " << std::fixed << std::setprecision(2) << wili << "%"
            << " | Severity: " << std::fixed << std::setprecision(0) << severityScore
            << std::defaultfloat << std::endl;
}