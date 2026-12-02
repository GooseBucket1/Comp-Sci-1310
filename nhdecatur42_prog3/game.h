#ifndef GAME_H
#define GAME_H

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


extern char startEnd;

int house();
extern int randKey;

bool chapel(int);

void armory();
extern bool tookAxe; 

void fountain();

void theTown();

void theKing();

void leave();

void theCrossroads();

bool library(bool);

bool menu(bool tookAxe, int randKey, const vector<string>& visitedLocation);

void hiddenPassage();

void archive();

#endif