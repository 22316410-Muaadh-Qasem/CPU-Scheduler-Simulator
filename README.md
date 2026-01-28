
# CPU Scheduler Simulator
In this project, it is expected to develop a CPU scheduler application that simulates many
different scheduling algorithms
Inputs must be taken from text file with command arguments. And results also should be
written to output file and screen.


## 📄 Project Instructions:  
(Project_Specification.pdf)

This repository is a personal archived copy of a university project
originally created using GitHub Classroom.

---

## Supported Scheduling Algorithms
- First Come First Serve (FCFS)
- Shortest Job First (Non-Preemptive)
- Priority Scheduling (Non-Preemptive)

---

## Input Format
The program reads process information from a text file.
Each line represents a process with the following format:

BurstTime:Priority:ArrivalTime:QueueID

Example:
10:1:0:0  
5:0:1:0  
3:2:2:0  

---

## Output Format
For each QueueID and scheduling algorithm, the program outputs:
- Waiting Time for each process
- Average Waiting Time (AWT)

Output fields are delimited by `:` and written to:
- Output file
- Standard output (screen)

---

## ▶️ How to Compile
```bash
g++ *.cpp -o cpu_scheduler

