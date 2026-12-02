#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>


struct Process{

    std::string processID;
    int arrivalTime;
    int burstTime;

};

struct Input{

    std::vector<Process> process;

};

#endif
