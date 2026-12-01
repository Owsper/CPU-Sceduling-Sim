#include "fcfs_algo.h"
#include <iostream>
#include <string>
#include <vector>



void FCFS_ALGO::runFCFS(int processes, std::vector<int> arrivalTimes, std::vector<int> burstTimes){   

    int start_Time = 0;
    int wait_Time = 0;
    int respone_Time = 0;


    std::cout << "==========FCFS Algorithm=======\n";
    
    for (int i = 0; i < processes; i++) {
    
        processLabeller(i);
        arrivalTime(arrivalTimes[i]);
        burstTime(burstTimes[i]);

        if (start_Time < arrivalTimes[i]) {
            start_Time = arrivalTimes[i];
        }
        
        startTime(start_Time);

        int completion_Time = completionTime(start_Time, burstTimes[i]);

        int turn_AroundTime = completion_Time - arrivalTimes[i];

        turnAroundTime(turn_AroundTime);

        if (turn_AroundTime - burstTimes[i] <= 0) {
            wait_Time = 0;
            respone_Time = 0;
        }
        else {
            wait_Time = turn_AroundTime - burstTimes[i];
            respone_Time = start_Time - arrivalTimes[i];
        }

        waitingTime(wait_Time);
        responseTime(respone_Time);

        
        start_Time += burstTimes[i];
        wait_Time += turn_AroundTime - burstTimes[i];
        respone_Time += start_Time - arrivalTimes[i];
        
        
        std::cout << "\n";
    }
    
}

int FCFS_ALGO::arrivalTime(int arrivalTime){
    
    std::cout << "Arrival Time: " << arrivalTime << "\n";
    
    return arrivalTime;
    
}

int FCFS_ALGO::burstTime(int burstTime){
    
    std::cout << "Burst Time: " << burstTime << "\n";
    
    return burstTime;
}

int FCFS_ALGO::startTime(int startTime){

    std::cout << "Start Time: " << startTime << "\n";

    return startTime;

}

int FCFS_ALGO::completionTime(int startTime, int burstTimes){

    std::cout << "Completion Time: " << startTime + burstTimes << "\n";

    return startTime + burstTimes;

}

void FCFS_ALGO::turnAroundTime(int turnAroundTime){


    std::cout << "Turn Around Time: " << turnAroundTime << "\n";

}

void FCFS_ALGO::waitingTime(int waitingTime){
    

    std::cout << "Waiting Time: " << waitingTime << "\n";

}


void FCFS_ALGO::responseTime(int responseTime){
    std::cout << "Response Time: " << responseTime << "\n";
}

void FCFS_ALGO::processLabeller(int process){

    std::string id = "P" + std::to_string(process);
    std::cout << id << "\n";

}




