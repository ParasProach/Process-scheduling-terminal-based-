#include <iostream>
#include <string>
#include <climits> 
using namespace std;

const int MAX = 20;

struct Process {
    string name;
    int at, bt, ct, tat, wt, pr, rt;
    Process* next;
};

Process* head = nullptr;
int n, quantum;

void insertProcess(string name, int at, int bt, int pr) {
    Process* p = new Process{name, at, bt, 0, 0, 0, pr, bt, nullptr};
    if (!head) head = p;
    else {
        Process* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = p;
    }
}

void input() {
    cout << "Enter number of jobs: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        string nm;
        int a, b, p;
        cout << "\nEnter job name: ";
        cin >> nm;
        cout << "Enter arrival time: ";
        cin >> a;
        cout << "Enter burst time: ";
        cin >> b;
        cout << "Enter priority (lower => higher): ";
        cin >> p;
        insertProcess(nm, a, b, p);
    }
}

void reset() {
    Process* temp = head;
    while (temp) {
        temp->ct = 0;
        temp->tat = 0;
        temp->wt = 0;
        temp->rt = temp->bt;
        temp = temp->next;
    }
}

void printGantt(string gantt[], int times[], int count) {
    cout << "\nGantt Chart:\n";
    for (int i = 0; i < count; i++) {
        cout << "| " << gantt[i] << " ";
    }
    cout << "|\n";
    for (int i = 0; i <= count; i++) {
        cout << times[i] << "   ";
    }
    cout << "\n";
}

void print() {
    cout << "\nJob\tAT\tBT\tCT\tTAT\tWT\n";
    Process* temp = head;
    float totalTAT = 0, totalWT = 0;
    while (temp) {
        cout << temp->name << "\t" << temp->at << "\t" << temp->bt << "\t"
             << temp->ct << "\t" << temp->tat << "\t" << temp->wt << "\n";
        totalTAT += temp->tat;
        totalWT += temp->wt;
        temp = temp->next;
    }
    cout << "\nAverage Turnaround Time: " << totalTAT / n;
    cout << "\nAverage Waiting Time   : " << totalWT / n << "\n";
}

void FCFS() {
    reset();
    int time = 0;
    Process* temp = head;
    string gantt[MAX];
    int times[MAX+1] = {0};
    int count = 0;
    
    while (temp) {
        time = max(time, temp->at);
        gantt[count] = temp->name;
        times[count] = time;
        time += temp->bt;
        temp->ct = time;
        temp->tat = temp->ct - temp->at;
        temp->wt = temp->tat - temp->bt;
        count++;
        temp = temp->next;
    }
    times[count] = time;
    printGantt(gantt, times, count);
    print();
}

void sortByBurstTime(Process* arr[]) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j]->bt > arr[j+1]->bt) {
                Process* temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void SJF() {
    reset();
    Process* arr[MAX];
    Process* temp = head;
    for (int i = 0; i < n; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    int time = 0, completed = 0;
    string gantt[MAX];
    int times[MAX+1] = {0};
    int count = 0;

    while (completed < n) {
        int shortest = -1;
        int min_bt = 9999;  // Large initial value instead of INT_MAX
        for (int i = 0; i < n; i++) {
            if (arr[i]->at <= time && arr[i]->rt > 0 && arr[i]->rt < min_bt) {
                min_bt = arr[i]->rt;
                shortest = i;
            }
        }
        if (shortest == -1) {
            time++;
            continue;
        }
        gantt[count] = arr[shortest]->name;
        times[count] = time;
        time += arr[shortest]->rt;
        arr[shortest]->ct = time;
        arr[shortest]->tat = arr[shortest]->ct - arr[shortest]->at;
        arr[shortest]->wt = arr[shortest]->tat - arr[shortest]->bt;
        arr[shortest]->rt = 0;
        completed++;
        count++;
    }
    times[count] = time;
    printGantt(gantt, times, count);
    print();
}
void sortByPriority(Process* arr[]) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j]->pr > arr[j+1]->pr) {
                Process* temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}
void PriorityScheduling() {
    reset();
    Process* arr[MAX];
    Process* temp = head;
    for (int i = 0; i < n; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    int time = 0, completed = 0;
    string gantt[MAX];
    int times[MAX+1] = {0};
    int count = 0;

    while (completed < n) {
        int highest_priority = -1;
        int min_pr = 9999;  // Large initial value instead of INT_MAX
        for (int i = 0; i < n; i++) {
            if (arr[i]->at <= time && arr[i]->rt > 0 && arr[i]->pr < min_pr) {
                min_pr = arr[i]->pr;
                highest_priority = i;
            }
        }
        if (highest_priority == -1) {
            time++;
            continue;
        }
        
        gantt[count] = arr[highest_priority]->name;
        times[count] = time;
        time += arr[highest_priority]->rt;
        arr[highest_priority]->ct = time;
        arr[highest_priority]->tat = arr[highest_priority]->ct - arr[highest_priority]->at;
        arr[highest_priority]->wt = arr[highest_priority]->tat - arr[highest_priority]->bt;
        arr[highest_priority]->rt = 0;
        completed++;
        count++;
    }
    times[count] = time;
    printGantt(gantt, times, count);
    print();
}

struct Queue {
    Process* items[MAX];
    int front, rear;
    
    Queue() {
        front = -1;
        rear = -1;
    }
    
    bool isEmpty() {
        return front == -1;
    }
    
    void enqueue(Process* p) {
        if (rear == MAX-1) return;
        if (front == -1) front = 0;
        rear++;
        items[rear] = p;
    }
    
    Process* dequeue() {
        if (isEmpty()) return nullptr;
        Process* item = items[front];
        if (front >= rear) {
            front = -1;
            rear = -1;
        } else {
            front++;
        }
        return item;
    }
};

void RoundRobin() {
    cout << "\nEnter Time Quantum: ";
    cin >> quantum;
    reset();
    
    Queue q;
    int time = 0;
    string gantt[MAX];
    int times[MAX+1] = {0};
    int count = 0;
    int completed = 0;
    Process* temp = head; 
    while (completed < n) {
        while (temp && temp->at <= time && temp->rt > 0) {
            q.enqueue(temp);
            temp = temp->next;
        }
        
        if (q.isEmpty()) {
            time++;
            continue;
        }
        Process* p = q.dequeue();
        gantt[count] = p->name;
        times[count] = time;
        
        int run = min(quantum, p->rt);
        time += run;
        p->rt -= run;
        while (temp && temp->at <= time && temp->rt > 0) {
            q.enqueue(temp);
            temp = temp->next;
        }
        
        if (p->rt > 0) {
            q.enqueue(p);
        } else {
            p->ct = time;
            p->tat = p->ct - p->at;
            p->wt = p->tat - p->bt;
            completed++;
        }
        count++;
    }
    times[count] = time;
    printGantt(gantt, times, count);
    print();
}

int main() {
    input();
    int choice;
    while (true) {
        cout << "\n1.FCFS  2.SJF  3.Round Robin  4.Priority Scheduling  5.Exit\n";
        cin >> choice;
        if (choice == 1) FCFS();
        else if (choice == 2) SJF();
        else if (choice == 3) RoundRobin();
        else if (choice == 4) PriorityScheduling();
        else break;
    }
    return 0;
}

