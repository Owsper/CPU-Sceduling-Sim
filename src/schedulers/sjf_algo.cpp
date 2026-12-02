#include "sjf_algo.h"
#include <vector>
#include <iostream>
#include "type.h"
#include <algorithm>


void SJF_ALGO::runSJF(struct Input input){

    std::cout << "SJF Algorithm" << std::endl;
    std::cout << "P" << " " << "AT" << " " << "BT" << " " << "CT" << " " << "TAT" << " " << "WT" << " " << "RT" << std::endl;
    
    
    int startTime;
    int completionTime = 0;
    int turnAroundTime = 0;
    int waitingTime = 0;
    int responseTime = 0;
    
    int currentTime = 0;


    std::vector<Process> arrivalSorted = std::vector<Process>(input.process);
    std::sort(arrivalSorted.begin(), arrivalSorted.end(), [](struct Process a, struct Process b)
    {
        return a.arrivalTime < b.arrivalTime;
    });

    currentTime = arrivalSorted[0].arrivalTime;

    startTime = currentTime;
    completionTime = startTime + arrivalSorted[0].burstTime;
    turnAroundTime = completionTime - arrivalSorted[0].arrivalTime;
    waitingTime = turnAroundTime - arrivalSorted[0].burstTime;
    responseTime = startTime - arrivalSorted[0].arrivalTime;

    std::cout << arrivalSorted[0].processID << " " << arrivalSorted[0].arrivalTime << " " << arrivalSorted[0].burstTime << " " << completionTime << " " << turnAroundTime << " " << waitingTime << " " << responseTime << std::endl;

    currentTime = completionTime;


    for (int i = 1; i < arrivalSorted.size(); i++) {

        if (currentTime >= arrivalSorted[i].arrivalTime){

            std::sort(arrivalSorted.begin() + i, arrivalSorted.end(), [](struct Process a, struct Process b){
                return a.burstTime < b.burstTime;
            });

            startTime = currentTime;
            completionTime = startTime + arrivalSorted[i].burstTime;
            turnAroundTime = completionTime - arrivalSorted[i].arrivalTime;
            waitingTime = turnAroundTime - arrivalSorted[i].burstTime;
            responseTime = startTime - arrivalSorted[i].arrivalTime;
            std::cout << arrivalSorted[i].processID << " " << arrivalSorted[i].arrivalTime << " " << arrivalSorted[i].burstTime << " " << completionTime << " " << turnAroundTime << " " << waitingTime << " " << responseTime << std::endl;
            currentTime = completionTime;

        }

    }

}



