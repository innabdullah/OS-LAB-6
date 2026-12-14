#include <algorithm>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

enum Algo { FCFS = 1, RR, SPN, SRT, HRRN, FB1, FB2I, AGING };

struct Proc {
  char name;
  int arrival;
   int service;
};

struct Out {
    vector<string> timeline;
  vector<int> finish;
};

int endTime;
vector<Proc> pList;

Out runSched(int algo, int q)
{
  int n = pList.size();
    Out ans;
   ans.timeline.resize(n);
  for (int i = 0; i < n; i++) {
   ans.timeline[i] = string(endTime, ' ');
 }
    ans.finish.resize(n);
  for (int i = 0; i < n; i++) ans.finish[i] = -1;

   vector<int> rem(n), lvl(n, 0), prio(n, 0);
  for (int i = 0; i < n; i++)
        rem[i] = pList[i].service;

    vector<int> ready;
  int cur = -1;
   int used = 0;
  int done = 0;

    for (int t = 0; t < endTime || (algo != AGING && done < n); t++) {
     for (int i = 0; i < n; i++) {
       if (pList[i].arrival == t) {
          ready.push_back(i);
          prio[i] = pList[i].service;
      }
     }

     int prev = -1;
   bool doPick = (cur == -1);
   if (cur != -1) {
    if ((algo == RR || algo == AGING) && used == q) {
     ready.push_back(cur);
      doPick = true;
    }
    else if ((algo == FB1 && used == 1) ||
       (algo == FB2I && used == (1 << lvl[cur]))) {
       if (!ready.empty())
          lvl[cur]++;
       ready.push_back(cur);
       doPick = true;
    }
    else if (algo == SRT) {
        ready.insert(ready.begin(), cur);
       doPick = true;
    }
    if (doPick) {
        prev = cur;
      cur = -1;
    }
   }

   if (doPick && !ready.empty()) {
    if (algo == AGING) {
       if (prev != -1)
          prio[prev] = pList[prev].service;
      for (int i : ready)
          if (i != prev)
            prio[i]++;
     }

     int pickIdx = 0;
     for (int i = 1; i < (int)ready.size(); i++) {
       bool isBetter = false;
        int a = ready[i];
        int b = ready[pickIdx];
        if (algo == SPN) {
           isBetter = pList[a].service < pList[b].service;
        } 
        else if (algo == SRT) {
           isBetter = rem[a] < rem[b];
        } 
        else if (algo == HRRN) {
           double ra = (double)(t - pList[a].arrival + pList[a].service) / pList[a].service;
           double rb = (double)(t - pList[b].arrival + pList[b].service) / pList[b].service;
           isBetter = ra > rb;
        } 
        else if (algo == FB1 || algo == FB2I) {
           isBetter = lvl[a] < lvl[b];
        }
         else if (algo == AGING) {
           isBetter = prio[a] > prio[b];
        }
        if (isBetter) pickIdx = i;
     }
     cur = ready[pickIdx];
      ready.erase(ready.begin() + pickIdx);
     used = 0;
   }

   if (t < endTime) {
      for (int i : ready)
        ans.timeline[i][t] = '.';
      if (cur != -1)
          ans.timeline[cur][t] = '*';
   }

   if (cur != -1) {
      used++;
       if (algo != AGING && --rem[cur] == 0) {
        ans.finish[cur] = t + 1;
        cur = -1;
         done++;
       }
   }
 }
   return ans;
}

string polName(int algo, int q)
{
    switch (algo) {
    case FCFS: return "FCFS";
    case RR: return "RR-" + to_string(q);
    case SPN: return "SPN";
    case SRT: return "SRT";
    case HRRN: return "HRRN";
    case FB1: return "FB-1";
    case FB2I: return "FB-2i";
    case AGING: return "Aging";
    default: return "";
    }
}

void showTrace(const string &label, const Out &ans)
{
  string sep(2 * endTime + 8, '-');

   printf("%-6s", label.c_str());
    for (int t = 0; t <= endTime; t++)
      printf("%d ", t % 10);
  printf("\n%s\n", sep.c_str());

    for (size_t i = 0; i < pList.size(); i++) {
      printf("%c     |", pList[i].name);
     for (char c : ans.timeline[i])
         printf("%c|", c);
        printf(" \n");
    }
   printf("%s\n\n", sep.c_str());
}

void showStats(const string &label, const Out &ans)
{
   int n = pList.size();
    double totalTat = 0, totalNt = 0;

   printf("%s\n", label.c_str());

    printf("Process    |");
  for (auto &p : pList)
        printf("  %c  |", p.name);

   printf("\nArrival    |");
    for (auto &p : pList) printf("%3d  |", p.arrival);

  printf("\nService    |");
     for (auto &p : pList) printf("%3d  |", p.service);
    printf(" Mean|");

   printf("\nFinish     |");
     for (int i = 0; i < n; i++) printf("%3d  |", ans.finish[i]);
  printf("-----|");

    printf("\nTurnaround |");
    for (int i = 0; i < n; i++) {
        int tat = ans.finish[i] - pList[i].arrival;
       totalTat += tat;
        printf("%3d  |", tat);
    }
  printf("%5.2f|", totalTat / n);

  printf("\nNormTurn   |");
  for (int i = 0; i < n; i++) {
        double nt = double(ans.finish[i] - pList[i].arrival) / pList[i].service;
      totalNt += nt;
       printf("%5.2f|", nt);
  }
  printf("%5.2f|\n\n", totalNt / n);
}

int main()
{
    string mode, polList;
  int nP;
  cin >> mode >> polList >> endTime >> nP;

    pList.resize(nP);
  for (auto &p : pList) {
     char junk;
    cin >> p.name >> junk >> p.arrival >> junk >> p.service;
  }

  stringstream ss(polList);
  string tok;
  while (getline(ss, tok, ',')) {
        int algo = 0;
    int q = 1;
      int pos = (int)tok.find('-');
    if (pos == (int)string::npos) {
       algo = stoi(tok);
    } else {
       algo = stoi(tok.substr(0, pos));
       q = stoi(tok.substr(pos + 1));
    }
    Out ans = runSched(algo, q);
    if (mode == "trace")
        showTrace(polName(algo, q), ans);
    else
        showStats(polName(algo, q), ans);
  }
  return 0;
}