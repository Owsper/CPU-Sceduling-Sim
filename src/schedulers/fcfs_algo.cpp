#include "fcfs_algo.h"
#include <iostream>
#include "type.h"

void FCFS_ALGO::runFCFS(struct Input input){

    std::cout << "FCFS Algorithm" << std::endl;
    std::cout << "P" << " " << "AT" << " " << "BT" << " " << "CT" << " " << "TAT" << " " << "WT" << " " << "RT" << std::endl;
    
    
    int startTime;
    int completionTime = 0;
    int turnAroundTime = 0;
    int waitingTime = 0;
    int responseTime = 0;
    
    int currentTime = 0;

    for (int i = 0; i < input.process.size(); i++) {

        if (currentTime < input.process[i].arrivalTime){
            currentTime = input.process[i].arrivalTime;
        }

        startTime = currentTime;
        completionTime = startTime + input.process[i].burstTime;
        turnAroundTime = completionTime - input.process[i].arrivalTime;
        waitingTime = turnAroundTime - input.process[i].burstTime;
        responseTime = startTime - input.process[i].arrivalTime;

        std::cout << input.process[i].processID << " " << input.process[i].arrivalTime << " " << input.process[i].burstTime << " " << completionTime << " " << turnAroundTime << " " << waitingTime << " " << responseTime << std::endl;

        currentTime = completionTime;
    }

}
