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
