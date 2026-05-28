# CSCI-115_Term-Project
Term Project for CSCI 115 - Comparison of Sorting Algorithms (Group 8)

### How To Run:
Have all files in the same directory. Do not change the name of data set files as the testing function uses the file name to retrieve the data. You can replicate our results by simply compiling main.cpp and sorting.cpp and then running the generated .exe file. In the terminal, if using g++ this can be done by navigating to the directory containing the files, running 
`g++ main.cpp sorting.cpp -Wl,--stack,1000000000000`
Followed by the command
`a.exe`.
The results of the test run will be output to the terminal. It may take several minutes to complete depending on your machine.

**Note, the `-Wl,--stack,1000000000000` flag increases the stack size limit of the program and is necessary to avoid a recursive stack overflow for quicksort's worst case. If you are not using g++ and do not know how to increase the stack size limit, you can comment out line 159 in main.cpp to avoid the program crashing. Though keep in mind this means the worst case for quicksort will not be tested correctly.**

Link to our recorded data and graphs: https://docs.google.com/spreadsheets/d/1SaPwdDZdb6iliMVasVdM6yRFMCtWzlO-n3dWMET9ZFs/edit?usp=sharing
