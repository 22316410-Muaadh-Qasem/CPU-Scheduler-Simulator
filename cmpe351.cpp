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
     inputFile.close();
     outputFile.close();
  return 0;
}
