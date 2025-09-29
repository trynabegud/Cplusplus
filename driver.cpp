#include <iostream>
#include <fstream>
#include "header.h"
using namespace std;

int main(int argc, char* argv[]) {

    // Check if correct number of arguments are provided
    if (argc != 4) {
        cout << "Usage: " << argv[0] << " Tasks.txt Workers.txt Output.txt" << endl;
        return 1;
    }

    // Use Arrays to store tasks and workers
    Task tasks[20];
    Worker workers[20];
    int numTasks = 0, numWorkers = 0;

    // Read input files
    readWorkers(argv[2], workers, numWorkers);
    readTasks(argv[1], tasks, numTasks);

    // Open output file
    ofstream outFile(argv[3]);

    // Process each task
    for (int i = 0; i < numTasks; i++) {
        Task t = tasks[i];

        outFile << "Task ID: " << t.id << ", Description: " << t.description 
                << ", Difficulty: " << t.difficulty << ", Uncertainty: " << t.uncertainty 
                << ", Priority: " << t.priorityLabel << endl;

        // Evaluate each worker for the specified task
        for (int j = 0; j < t.numWorkers; j++) {
            int wId = t.workerIds[j];
            double avgPerformance = calculateAveragePerformance(workers[wId], t);
            outFile << "Worker " << workers[wId].name 
                    << " (ID " << workers[wId].id << ") Avg Performance: " 
                    << avgPerformance << endl;
        }

        // Find the best worker
        int bestIndex = getBestWorkerIndex(t, workers);
        int bestWorkerId = t.workerIds[bestIndex];
        outFile << "Assigned Worker: " << workers[bestWorkerId].name 
                << " (ID " << workers[bestWorkerId].id << ")" << endl << endl;
    }

    // Close the output file
    outFile.close();

    return 0;
}

