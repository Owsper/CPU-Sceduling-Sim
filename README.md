# CPU Scheduling Simulator

A small command-line CPU scheduling simulator written in C++.

The project started as a first C++ project for an Operating Systems course, where the
topic was the CPU scheduling algorithms an OS uses to decide which ready process gets
the processor next. Instead of only working the algorithms out on paper, this simulator
takes a set of processes and reports the timing and performance metrics each algorithm
produces, so the schedules can be compared directly.

## Project status

This is a learning project and it is a work in progress. The current state is:

| Algorithm | Implementation | Accessible from the CLI |
| --- | --- | --- |
| First-Come, First-Served (FCFS) | Done | Yes |
| Shortest Job First (SJF, non-preemptive) | Done | No — implemented in `src/schedulers/sjf_algo.cpp`, but `main()` still only runs FCFS |
| Round Robin (RR) | Not started — empty placeholder file | No |
| Multi-process scheduling | Not started — empty placeholder file | No |
| Shortest Remaining Time First (SRTF) | Not started | No |
| Priority scheduling | Not started | No |

In short: the program reads processes from the terminal and prints a per-process FCFS
schedule. The SJF logic exists and compiles, but it is not wired into the menu/flow yet.

## What it does today

- Reads the number of processes from standard input.
- Reads each process's **arrival time**, then each process's **burst time**.
- Names processes `P1`, `P2`, `P3`, ... in input order.
- Runs **FCFS** and prints one row per process with its arrival time, burst time,
  completion time, turnaround time, waiting time, and response time.
- Uses integer time units; the simulator has no notion of clock ticks, so any consistent
  unit works (milliseconds, quanta, and so on).

There are no averages, no Gantt chart, and no output file yet — the results are printed
to the console only.

## Metrics used

| Metric | Meaning | Formula |
| --- | --- | --- |
| Arrival time (AT) | When the process becomes ready to run | input |
| Burst time (BT) | How much CPU time the process needs | input |
| Start time | When the process first gets the CPU | computed |
| Completion time (CT) | When the process finishes | start + BT |
| Turnaround time (TAT) | Total time from arrival to completion | CT − AT |
| Waiting time (WT) | Time spent ready but not running | TAT − BT |
| Response time (RT) | Delay before the process first runs | start − AT |

For a non-preemptive algorithm such as FCFS or SJF, waiting time and response time
usually come out identical, because a process that has started is never interrupted.

## Building and running

Requirements:

- A C++17 compiler. The project has been built with MinGW-w64 `g++` on Windows.
- No external libraries, build system, or package manager is required.

From the project root:

```bash
g++ -std=c++17 src/main.cpp src/schedulers/fcfs_algo.cpp src/schedulers/sjf_algo.cpp -o CPUSim
./CPUSim
```

On Windows the executable is `CPUSim.exe`, run with `./CPUSim.exe` (Git Bash) or
`.\CPUSim.exe` (PowerShell). `sjf_algo.cpp` is included in the build command so the
project keeps compiling once SJF is called from `main()`; the current program does not
need it at run time.

`CPUSim` / `CPUSim.exe` is ignored by `.gitignore`, so build output does not end up in
version control.

### Input format

When prompted, enter:

1. The number of processes.
2. The arrival time of each process, in order.
3. The burst time of each process, in order.

FCFS does **not** sort by arrival time. It walks the processes in the order you entered
them and advances the clock to the next arrival when the CPU would otherwise be idle, so
enter processes in arrival order to get the textbook FCFS schedule.

## Example run

Input: three processes — `P1` arrives at 0 with burst 5, `P2` arrives at 1 with burst 3,
`P3` arrives at 2 with burst 1.

```text
Enter the number of processes: 3
Enter the arrival time of process 1: 0
Enter the arrival time of process 2: 1
Enter the arrival time of process 3: 2
Enter the burst time of process: 1: 5
Enter the burst time of process: 2: 3
Enter the burst time of process: 3: 1

FCFS Algorithm
P AT BT CT TAT WT RT
P1 0 5 5 5 0 0
P2 1 3 8 7 4 4
P3 2 1 9 7 6 6
```

Reading the FCFS result:

- `P1` runs `0 → 5`, so it finishes at 5 with no wait.
- `P2` was ready at 1 but had to wait for `P1`: it runs `5 → 8`.
- `P3` was ready at 2 and waits even longer: it runs `8 → 9`.
- Total elapsed time (makespan) is 9, with 6 units of that spent waiting for `P3`.

This is the classic FCFS problem: a short job stuck behind long ones (the **convoy
effect**), which is exactly why SJF and Round Robin exist.

## How the algorithms work

### First-Come, First-Served (FCFS) — implemented

Non-preemptive. Processes are served in arrival order. The simulator keeps a
`currentTime` cursor:

1. If the next process has not arrived yet, jump `currentTime` to its arrival time
   (the CPU is considered idle in the gap).
2. Start it at `currentTime`, complete it at `start + burst`.
3. Compute TAT, WT, and RT, print the row, then set `currentTime` to the completion time.

Strengths: simple, fair in the "first in line" sense, no starvation.
Weaknesses: long jobs block short ones, so average waiting time is often poor.

### Shortest Job First (SJF, non-preemptive) — implemented, not yet selectable

`SJF_ALGO::runSJF()` sorts the processes by arrival time, runs the first one, and then
repeatedly sorts the *remaining* processes by burst time once their arrival time has
been reached, always picking the shortest available job. This gives the provably
optimal average waiting time among non-preemptive algorithms when all jobs are known
up front.

Because it is not called from `main()` yet, this behavior is only visible by reading
`src/schedulers/sjf_algo.cpp` or by calling `runSJF()` yourself.

## Project structure

```text
.
├── src/
│   ├── main.cpp                              # CLI input and entry point
│   └── schedulers/
│       ├── type.h                            # Process and Input structs
│       ├── fcfs_algo.h / fcfs_algo.cpp       # FCFS implementation
│       ├── sjf_algo.h / sjf_algo.cpp         # SJF implementation (not wired in)
│       ├── round_robin_algo.cpp              # empty placeholder
│       └── multiprocess_scheduling_algo.cpp  # empty placeholder
├── test.cpp                                  # empty scratch file
├── README.md
└── .gitignore
```

Each algorithm lives in its own translation unit behind a small class, so new
algorithms can be added without touching the others. `type.h` defines the shared data
model:

```cpp
struct Process {
    std::string processID;
    int arrivalTime;
    int burstTime;
};

struct Input {
    std::vector<Process> process;
};
```

Note that `Process` only stores input data. Completion, turnaround, waiting, and
response times are computed locally inside each scheduler and printed immediately, not
stored back on the process.

## Design notes and known limitations

These are the honest limits of the current code, and the natural next things to fix:

- **SJF is unreachable from the CLI.** `main()` declares `SJF_ALGO sjf` but only calls
  `fcfs.runFCFS(input)`; there is no algorithm menu yet.
- **SJF does not handle CPU-idle gaps.** If the next process arrives after
  `currentTime`, the loop skips it instead of advancing the clock, so job selection can
  be wrong for processes that arrive later.
- **FCFS trusts input order.** Processes are not sorted by arrival time.
- **No averages.** Average TAT, WT, and RT are not computed or printed, which makes
  comparing algorithms harder.
- **No Gantt chart / timeline.** Output is a table only.
- **No validation.** Non-numeric input, zero processes, or negative times are not
  handled; `arrivalSorted[0]` in SJF would be out of bounds with an empty input.
- **Duplicate metric code.** FCFS and SJF each contain their own copy of the metric
  calculations, which is a good candidate for a shared helper.
- **Placeholders.** `round_robin_algo.cpp`, `multiprocess_scheduling_algo.cpp`, and
  `test.cpp` are empty.
- **Windows-oriented build.** Build instructions assume `g++` on the command line; there
  is no CMake or Makefile yet.

## Roadmap

- [x] Shared `Process` / `Input` data model
- [x] First-Come, First-Served (FCFS)
- [x] Shortest Job First (SJF, non-preemptive)
- [ ] Let the user choose the algorithm at run time
- [ ] Fix SJF idle-gap handling and add SJF input validation
- [ ] Round Robin with a configurable time quantum
- [ ] Shortest Remaining Time First (SRTF)
- [ ] Priority scheduling (with and without aging)
- [ ] Average turnaround, waiting, and response times
- [ ] Gantt chart / timeline output
- [ ] Run all algorithms on one input and compare results side by side
- [ ] Move metrics into a shared helper

## Why this project exists

This was written as a first C++ project, alongside an Operating Systems course. The
goal was less about building a production tool and more about turning the formulas from
the lecture slides into code: keeping a clock, deciding who runs next, and seeing how
the same set of processes produces very different waiting times depending on the policy.
The FCFS and SJF implementations are the result of that exercise; the rest of the
roadmap is what comes next.
