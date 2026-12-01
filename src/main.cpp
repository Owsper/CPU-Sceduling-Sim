#include <iostream>
#include "schedulers/fcfs_algo.h"
#include <vector>

int main(){

    int process;

    int arrivalTime;

    int burstTime;

    std::vector<int> arrivalTimes;
    std::vector<int> burstTimes;
    
    std::cout << "Enter the number of processes: ";
    std::cin >> process;
    

    for (int i = 1; i <= process; i++) {
        std::cout << "Enter the arrival time of process " << i << ": ";
        std::cin >> arrivalTime;
        arrivalTimes.push_back(arrivalTime);
    }

    for (int i = 1; i <= process; i++) {
        std::cout << "Enter the burst time of process " << i << ": ";
        std::cin >> burstTime;
        burstTimes.push_back(burstTime);
    }


    FCFS_ALGO fcfsAlgo;
    fcfsAlgo.runFCFS(process, arrivalTimes, burstTimes);

    

    






    
    return 0;
}


