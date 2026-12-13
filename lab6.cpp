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

