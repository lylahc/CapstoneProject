FLU SURVEILLANCE SYSTEM:
- An influenza surveillance system that processes and analyzes flu data from the Delphi Lab Group at Carnegie Mellon.
- API link: https://api.delphi.cmu.edu/epidata/fluview/?regions=nc,ny,ca,tx,fl&epiweeks=202401-202452

OVERVIEW OF PROJECT:
- System ingests data of weekly influenza-like illness cases for 5 U.S. states which are NC, CA, TX, FL, NY.
- Processes this data using 3 different data structures
  - MaxHeap --> ranks regions based on severity score
  - Hash Table --> provides O(1) lookup of current flu status in different regions
  - BST --> allows for efficient range queries across historical data

SETUP INSTRUCTIONS:
- Clone repository
- Open in CLion
- The fluview.json data file is included in the repository — no API 
  key or internet connection required to run the project
- In CLion, go to Run → Edit Configurations → set Working Directory 
  to the CapstoneProject folder
- Build and run

FILE STRUCTURE:
- `DiseaseReport.h/cpp` — core data model representing one weekly 
  flu report from the API. Stores region, epiweek, ILI cases, 
  patients, wili, and severity score.
- `AlertHeap.h/cpp` — MaxHeap priority queue that ranks all reports 
  by severity score. Highest severity region always at the top.
- `RegionHashTable.h/cpp` — Hash table with chaining that stores 
  the most recent report for each region. O(1) lookup by region code.
- `CaseCountBST.h/cpp` — Binary search tree keyed on severity score. 
  Supports efficient range queries across all historical records.
- `CDCClient.h/cpp` — Loads and parses flu data from fluview.json 
  into a vector of DiseaseReport objects.
- `Benchmarker.h/cpp` — Measures and compares latency, throughput, 
  and memory usage of each data structure against std::vector.
- `main.cpp` — Ties everything together. Loads data, feeds it into 
  all three structures, demonstrates key functionality, runs benchmarks.
- `fluview.json` — Cached flu data from the Delphi Epidata API. 
  260 weekly reports across NC, CA, TX, FL, NY for 2024.
