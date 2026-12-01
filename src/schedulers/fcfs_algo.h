#pragma once
#include <string>
#include <vector>


class FCFS_ALGO{

    private:
        void processLabeller(int process);
        int arrivalTime(int arrivalTime);
        int burstTime(int burstTime);
        int startTime(int startTime);
        int completionTime(int completionTime, int burstTime);
        void turnAroundTime(int turnAroundTime);
        void waitingTime(int waitingTime);
        void responseTime(int responseTime);
        
        
        
    public:

        void runFCFS(int processes, std::vector<int> arrivalTimes, std::vector<int> burstTimes);


};