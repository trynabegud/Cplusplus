#ifndef HEADER_H
#define HEADER_H

#include <string>
using namespace std;

// Struct to store worker information
struct Worker {
    int id;               // Worker ID
    string name;          // Name of the worker
    double variability;   // Variability for performance calculation
    double ability;       // shows base ability of each worker
    int experienceLabel;  // experience label
};

// Struct to store task information
struct Task {
    int id;               // Task ID
    string description;   // description of task
    double uncertainty;   // Uncertainty of task
    double difficulty;    // difficulty of task
    int priorityLabel;    // priority label
    int workerIds[20];    // shows the IDs of candidate workers
    int numWorkers;       // Number of candidate workers
};

// prototypes of each function used
void readWorkers(const string& filename, Worker workers[], int& numWorkers);
void readTasks(const string& filename, Task tasks[], int& numTasks);
double calculateAveragePerformance(const Worker& worker, const Task& task);
int getBestWorkerIndex(const Task& task, Worker workers[]);

#endif

