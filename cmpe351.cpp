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

    cout << "the number of  processes : " << processCount << endl;

    /*  Print linked list  */

    Process* current = head;
    while (current != nullptr) {
        cout << "stored : "
             << current->burstTime << " "
             << current->priority << " "
             << current->arrivalTime << " "
             << current->queueID << endl;

        current = current->next;
    }


     inputFile.close();
     outputFile.close();
  return 0;
}
