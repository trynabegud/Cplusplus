#include "header.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <random>
#include <cmath>

// Read the workers from Workers.txt file
void readWorkers(const string& filename, Worker workers[], int& numWorkers) {
    ifstream inFile(filename);
    numWorkers = 0;
    string line;

    while (getline(inFile, line)) {
        Worker w;
        char sep;
        stringstream ss(line);

        ss >> w.id >> sep;
        getline(ss, w.name, '%');
        ss >> w.variability >> sep;
        ss >> w.ability >> sep;
        ss >> w.experienceLabel;

        workers[numWorkers] = w;
        numWorkers++;
    }

    inFile.close();
}

// Read tasks from Tasks.txt
void readTasks(const string& filename, Task tasks[], int& numTasks) {
    ifstream inFile(filename);
    numTasks = 0;
    string line;

    while (getline(inFile, line)) {
        Task t;
        t.numWorkers = 0;

        stringstream ss(line);
        char sep;

        ss >> t.id >> sep;
        getline(ss, t.description, ';');
        ss >> t.uncertainty >> sep;
        ss >> t.difficulty >> sep;
        ss >> t.priorityLabel;

        string dummy, workerList;
        getline(ss, dummy, ':'); // in here skip "workers"
        getline(ss, workerList);

        stringstream ws(workerList);
        string wid;
        while (getline(ws, wid, ',')) {
            t.workerIds[t.numWorkers] = stoi(wid);
            t.numWorkers++;
        }

        tasks[numTasks] = t;
        numTasks++;
    }

    inFile.close();
}

// Calculate average performance of a worker for each specified task
double calculateAveragePerformance(const Worker& worker, const Task& task) {
    int draws = (task.priorityLabel == 1) ? 15 : 10;
    double mean = worker.ability - task.difficulty;
    double stddev = fabs(task.uncertainty + worker.variability);
    if (stddev == 0) stddev = 1;

    default_random_engine rng(static_cast<unsigned>(time(0)));
    normal_distribution<double> dist(mean, stddev);

    double total = 0;
    for (int i = 0; i < draws; i++) {
        total += dist(rng);
    }

    double avg = total / draws;
    if (worker.experienceLabel == 1) avg += 2;

    return avg;
}

// Return index of the best performing worker for a task
int getBestWorkerIndex(const Task& task, Worker workers[]) {
    int bestIndex = 0;
    double bestAvg = calculateAveragePerformance(workers[task.workerIds[0]], task);

    for (int i = 1; i < task.numWorkers; i++) {
        double avg = calculateAveragePerformance(workers[task.workerIds[i]], task);
        if (avg > bestAvg) {
            bestAvg = avg;
            bestIndex = i;
        }
    }

    return bestIndex;
}
