#include <iostream>
#include "schedulers/fcfs_algo.h"
#include "schedulers/sjf_algo.h"
#include "schedulers/type.h"


#include <vector>

std::string processLabeller(int process){
    return "P" + std::to_string(process);
}

int main(){

    int processes;

    Process process;
    Input input;

    FCFS_ALGO fcfs;
    SJF_ALGO sjf;

    
    std::cout << "Enter the number of processes: ";
    std::cin >> processes;
    

    for (int i = 1; i <= processes; i++) {
        
        process.processID = processLabeller(i);

        std::cout << "Enter the arrival time of process " << i << ": ";
        std::cin >> process.arrivalTime;

        input.process.push_back(process);
    }

    for (int i = 1; i <= processes; i++) {

        std::cout << "Enter the burst time of process: " << i << ": ";
        std::cin >> input.process[i-1].burstTime;

    }


    fcfs.runFCFS(input);

    return 0;
}




