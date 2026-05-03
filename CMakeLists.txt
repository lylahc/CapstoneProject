cmake_minimum_required(VERSION 4.1)
project(CapstoneProject)

set(CMAKE_CXX_STANDARD 20)

add_executable(CapstoneProject main.cpp
        DiseaseReport.cpp
        DiseaseReport.h
        RegionHashTable.cpp
        RegionHashTable.h
        AlertHeap.cpp
        AlertHeap.h
        CaseCountBST.cpp
        CaseCountBST.h
        CDCClient.cpp
        CDCClient.h
        Benchmarker.cpp
        Benchmarker.h)

