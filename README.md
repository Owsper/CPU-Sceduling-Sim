# CPU Scheduling Simulator

A small C++ command-line project for simulating CPU scheduling. The current implementation runs **First-Come, First-Served (FCFS)** scheduling.

## Features

- Enter the number of processes and their arrival and burst times.
- Display each process's start time, completion time, turnaround time, waiting time, and response time.

## Requirements

- A C++ compiler, such as MinGW-w64 `g++` on Windows.

## Build and run

Run these commands from the project root:

```powershell
g++ -std=c++17 .\src\main.cpp .\src\schedulers\fcfs_algo.cpp -o .\CPUSim.exe
.\CPUSim.exe
```

When prompted, enter the process count, then the arrival time and burst time for each process.
