/* This is code developed by Muaadh Qasem  */
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;
struct Process {
    int burstTime;
    int priority;
    int arrivalTime;
    int queueID;
    int waitingTime;
    bool finished;
    Process* next;
};

int
main(int argc, char *argv[])
{

if (argc != 3) {
        cout << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return 1;
    }

    ifstream inputFile;
    inputFile.open(argv[1]);

    if (!inputFile) {
        cout << "Error: can't open input file" << endl;
        return 1;
    }
    ofstream outputFile;
    outputFile.open(argv[2]);

    if (!outputFile) {
        cout << "Error: can't open output file" << endl;
        inputFile.close();
        return 1;
    }
     Process* head = nullptr;
 Process temp;
    char colon;
    int processCount = 0;

    while (inputFile >> temp.burstTime >> colon
                     >> temp.priority  >> colon
                     >> temp.arrivalTime >> colon
                     >> temp.queueID)
    {
        
        Process* newNode = (Process*) malloc(sizeof(Process));

        newNode->burstTime = temp.burstTime;
        newNode->priority = temp.priority;
        newNode->arrivalTime = temp.arrivalTime;
        newNode->queueID = temp.queueID;
        newNode->next = nullptr;

        /* Insert node to linked list */
        if (head == nullptr) {
            head = newNode;
        } else {
            Process* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }

        processCount++;
    }

     inputFile.close();
Process* p = head;

    while (p != nullptr) {

        int currentQueue = p->queueID;
        int algorithm = 1;   // FCFS
        int currentTime = 0;
        int sumWT = 0;
        int count = 0;

        Process* q = head;
        while (q != nullptr) {
            if (q->queueID == currentQueue) {

                if (currentTime < q->arrivalTime)
                    currentTime = q->arrivalTime;

                q->waitingTime = currentTime - q->arrivalTime;
                currentTime += q->burstTime;
            }
            q = q->next;
        }


        outputFile << currentQueue << ":" << algorithm;

        q = head;
        while (q != nullptr) {
            if (q->queueID == currentQueue) {
                outputFile << ":" << q->waitingTime;
                sumWT += q->waitingTime;
                count++;
            }
            q = q->next;
        }

        double awt = 0;
        if (count > 0) {
            awt = sumWT / (count * 1.0);
        }

        int awt100 = awt * 100 + 0.5;
        int whole = awt100 / 100;
        int frac  = awt100 % 100;
        outputFile << ":" << whole << ".";
        if (frac < 10)
            outputFile << "0";
        outputFile << frac << endl;

        algorithm = 2;
        currentTime = 0;
        sumWT = 0;
        count = 0;

        q = head;
        while (q != nullptr) {
            if (q->queueID == currentQueue)
                q->finished = false;
            q = q->next;
        }

        while (true) {

            Process* chosen = nullptr;
            q = head;

            while (q != nullptr) {
                if (q->queueID == currentQueue &&
                    !q->finished &&
                    q->arrivalTime <= currentTime) {

                    if (chosen == nullptr ||
                        q->burstTime < chosen->burstTime) {
                        chosen = q;
                    }
                }
                q = q->next;
            }

            if (chosen == nullptr)
                break;

            chosen->waitingTime = currentTime - chosen->arrivalTime;
            currentTime += chosen->burstTime;
            chosen->finished = true;
        }

     
        outputFile << currentQueue << ":" << algorithm;

        q = head;
        while (q != nullptr) {
            if (q->queueID == currentQueue) {
                outputFile << ":" << q->waitingTime;
                sumWT += q->waitingTime;
                count++;
            }
            q = q->next;
        }

        awt = 0;
        if (count > 0)
            awt = sumWT / (count * 1.0);

        awt100 = awt * 100 + 0.5;
        outputFile << ":" << (awt100 / 100) << ".";
        if (awt100 % 100 < 10) outputFile << "0";
        outputFile << (awt100 % 100) << endl;

        algorithm = 3; //Priority
        currentTime = 0;
        sumWT = 0;
        count = 0;

        q = head;
        while (q != nullptr) {
            if (q->queueID == currentQueue)
                q->finished = false;
            q = q->next;
        }

        while (true) {
            Process* chosen = nullptr;
            q = head;

            while (q != nullptr) {
                if (q->queueID == currentQueue &&
                    !q->finished &&
                    q->arrivalTime <= currentTime) {

                    if (chosen == nullptr ||
                        q->priority < chosen->priority)
                        chosen = q;
                }
                q = q->next;
            }

            if (chosen == nullptr)
                break;

            chosen->waitingTime = currentTime - chosen->arrivalTime;
            currentTime += chosen->burstTime;
            chosen->finished = true;
        }

        outputFile << currentQueue << ":" << algorithm;

        q = head;
        while (q != nullptr) {
            if (q->queueID == currentQueue) {
                outputFile << ":" << q->waitingTime;
                sumWT += q->waitingTime;
                count++;
            }
            q = q->next;
        }

        awt = 0;
        if (count > 0)
            awt = sumWT / (count * 1.0);

        awt100 = awt * 100 + 0.5;
        outputFile << ":" << (awt100 / 100) << ".";
        if (awt100 % 100 < 10) outputFile << "0";
        outputFile << (awt100 % 100) << endl;
        while (p != nullptr && p->queueID == currentQueue)
            p = p->next;
    }

     outputFile.close();
  return 0;
}
