# CPU Scheduling Simulator

A command-line CPU scheduling simulator written in C++. The project is intended to make it easy to compare how different scheduling algorithms allocate CPU time and affect process metrics.

## Project status

The **First-Come, First-Served (FCFS)** scheduler is currently implemented. Other algorithms are planned; they are listed below as a roadmap, not as available features.

### Roadmap

- [x] First-Come, First-Served (FCFS)
- [ ] Shortest Job First (SJF)
- [ ] Shortest Remaining Time First (SRTF)
- [ ] Round Robin (RR)
- [ ] Priority scheduling
- [ ] Compare results across algorithms

## Current features

- Enter a process count and each process's arrival and burst times.
- Run FCFS using the processes' input order.
- Display each process's start time, completion time, turnaround time, waiting time, and response time.

Processes are currently labeled starting at `P1`. The current implementation does not sort processes by arrival time, so enter them in arrival order for a standard FCFS schedule. FCFS is non-preemptive: once a process starts, it runs until its CPU burst is complete.

## Scheduling metrics

- **Arrival time:** when a process becomes ready to run.
- **Burst time:** how long the process needs the CPU.
- **Start time:** when the process first gets the CPU.
- **Completion time:** when the process finishes.
- **Turnaround time:** completion time minus arrival time.
- **Waiting time:** turnaround time minus burst time.
- **Response time:** start time minus arrival time.

## Example

For three processes with arrival times `0, 1, 2` and burst times `5, 3, 1`, FCFS runs them in the order `P0`, `P1`, `P2`. The simulator reports the scheduling times and metrics for each process.

## Requirements

- A C++ compiler with C++17 support, such as MinGW-w64 `g++` on Windows.

## Build and run

Run the following commands from the project root to build and run the current FCFS implementation:

```powershell
g++ -std=c++17 .\src\main.cpp .\src\schedulers\fcfs_algo.cpp -o .\CPUSim.exe
.\CPUSim.exe
```

Enter the number of processes when prompted. Then enter the arrival time for each process, followed by the burst time for each process.

## Project structure

```text
src/
  main.cpp
  schedulers/
    fcfs_algo.cpp
    fcfs_algo.h
    round_robin_algo.cpp
    sjf_algo.cpp
```

The scheduler implementations are kept in separate files so additional algorithms can be added independently.
