# include <iostream>
# include <string>
# include <vector>
# include <fstream>

using namespace std; 

struct records {
    string recordID;
    string location;
    string recordType;
    string description;
    string importance;
};

bool loadRecords(string filename, vector<records>& record);
void displayRecords(string location, const vector<records>& record);


char startEnd;

int house();
int randKey; /// global variable

bool chapel(int);

void armory();
bool tookAxe = false; /// global variable

void fountain();

void theTown();

void theKing();

void leave();

void theCrossroads();

bool library(bool);

bool menu(bool tookAxe, int randkey, const vector<string>& visitedLocation);
