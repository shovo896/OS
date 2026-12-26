#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

struct Task {
    double execution;  // C_i
    double period;     // P_i
    double deadline;   // D_i
    int id;
};

// Check whether task i meets its deadline using response-time analysis.
bool isTaskSchedulable(const vector<Task>& tasks, int i) {
    const double EPS = 1e-9;

    // Initial response-time estimate
    double responseTime = tasks[i].execution;

    while (true) {
        double nextResponseTime = tasks[i].execution;

        // Interference from all higher-priority tasks
        for (int j = 0; j < i; ++j) {
            nextResponseTime +=
                ceil((responseTime - EPS) / tasks[j].period)
                * tasks[j].execution;
        }

        // Deadline missed
        if (nextResponseTime > tasks[i].deadline + EPS) {
            return false;
        }

        // Fixed point reached: exact worst-case response time found
        if (abs(nextResponseTime - responseTime) < EPS) {
            return true;
        }

        responseTime = nextResponseTime;
    }
}

int main() {
    int n;
    double deadlineRatio;

    cout << "Number of tasks: ";
    cin >> n;

    cout << "Deadline ratio D_i / P_i (e.g., 0.7 or 1.0): ";
    cin >> deadlineRatio;

    vector<Task> tasks(n);

    cout << "Enter execution time C_i and period P_i for each task:\n";
    for (int i = 0; i < n; ++i) {
        cout << "Task " << i + 1 << ": ";
        cin >> tasks[i].execution >> tasks[i].period;

        if (tasks[i].execution <= 0 || tasks[i].period <= 0) {
            cerr << "Execution time and period must be positive.\n";
            return 1;
        }

        tasks[i].id = i + 1;
        tasks[i].deadline = deadlineRatio * tasks[i].period;
    }

    // Rate Monotonic priority: shorter period means higher priority.
    sort(tasks.begin(), tasks.end(),
         [](const Task& a, const Task& b) {
             return a.period < b.period;
         });

    cout << fixed << setprecision(3);
    cout << "\nRM priority order (highest priority first):\n";

    for (const Task& task : tasks) {
        cout << "T" << task.id
             << ": C = " << task.execution
             << ", P = " << task.period
             << ", D = " << task.deadline << '\n';
    }

    double utilization = 0.0;
    for (const Task& task : tasks) {
        utilization += task.execution / task.period;
    }

    cout << "\nTotal utilization U = " << utilization << '\n';

    bool allSchedulable = true;

    cout << "\nResponse-time test:\n";
    for (int i = 0; i < n; ++i) {
        bool schedulable = isTaskSchedulable(tasks, i);

        cout << "T" << tasks[i].id << ": "
             << (schedulable ? "Schedulable" : "Not schedulable")
             << " (deadline = " << tasks[i].deadline << ")\n";

        if (!schedulable) {
            allSchedulable = false;
        }
    }

    cout << "\nFinal result: "
         << (allSchedulable
                 ? "Task set is schedulable under RM."
                 : "Task set is NOT schedulable under RM.")
         << '\n';

    return 0;
}
