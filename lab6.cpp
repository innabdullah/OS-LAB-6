#include <algorithm>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

enum Policy { FCFS = 1, RR, SPN, SRT, HRRN, FB1, FB2I, AGING };

struct Process {
    char name;
    int arrival;
    int service;
};

struct Result {
    vector<string> timeline;
    vector<int> finish;
};

int lastInstant;
vector<Process> procs;

Result simulate(int policy, int quantum)
{
 int n = procs.size();
   Result res;
    res.timeline.assign(n, string(lastInstant, ' '));
 res.finish.assign(n, -1);

   vector<int> remaining(n), level(n, 0), priority(n, 0);
    for (int i = 0; i < n; i++)
        remaining[i] = procs[i].service;

    vector<int> ready;
    int current = -1;
    int used = 0;
    int done = 0;

   for (int t = 0; t < lastInstant || (policy != AGING && done < n); t++) {
      for (int i = 0; i < n; i++) {
         if (procs[i].arrival == t) {
        ready.push_back(i);
            priority[i] = procs[i].service;
            }
        }

      int previous = -1;
   bool reschedule = (current == -1);
        if (current != -1) {
            if ((policy == RR || policy == AGING) && used == quantum) {
             ready.push_back(current);
             reschedule = true;
            } else if ((policy == FB1 && used == 1) ||
                       (policy == FB2I && used == (1 << level[current]))) {
              if (!ready.empty())
              level[current]++;
            ready.push_back(current);
                reschedule = true;
          } else if (policy == SRT) {
             ready.insert(ready.begin(), current);
                reschedule = true;
        }
            if (reschedule) {
             previous = current;
                current = -1;
        }
        }

        if (reschedule && !ready.empty()) {
         if (policy == AGING) {
             if (previous != -1)
                    priority[previous] = procs[previous].service;
                for (int i : ready)
                 if (i != previous)
                priority[i]++;
        }

            auto better = [&](int a, int b) {
                switch (policy) {
                case SPN:
                    return procs[a].service < procs[b].service;
                case SRT:
                    return remaining[a] < remaining[b];
                case HRRN: {
                   long long ra = t - procs[a].arrival + procs[a].service;
                    long long rb = t - procs[b].arrival + procs[b].service;
                    return ra * procs[b].service > rb * procs[a].service;
                }
                case FB1:
                case FB2I:
                    return level[a] < level[b];
                case AGING:
                    return priority[a] > priority[b];
                default:
                    return false;
                }
            };

         auto best = min_element(ready.begin(), ready.end(), better);
      current = *best;
        ready.erase(best);
            used = 0;
        }

        if (t < lastInstant) {
         for (int i : ready)
           res.timeline[i][t] = '.';
            if (current != -1)
            res.timeline[current][t] = '*';
    }

        if (current != -1) {
          used++;
            if (policy != AGING && --remaining[current] == 0) {
             res.finish[current] = t + 1;
             current = -1;
              done++;
        }
        }
    }
    return res;
}

