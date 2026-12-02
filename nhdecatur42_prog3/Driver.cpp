/*


*/


# include <iostream>
# include <string>
# include <iomanip>
# include <stack>
# include <vector>
# include "storyGraph.h"
# include "game.h"

using namespace std;

char startEnd;
int randKey = 0;
bool tookAxe = false;

int main (){
    string user;
    int userInput;
    char leaveStay;
    bool gameRunning = true;
    string currentLocation = "Town Square";
    stack<string> history;

    StoryGraph town;

    //locations
    town.addVertex("Town Square");
    town.addVertex("House");
    town.addVertex("Armory");
    town.addVertex("Fountain");
    town.addVertex("Chapel");
    town.addVertex("Library");
    town.addVertex("Crossroads");
    //Add connections
    town.addEdge("Town Square", "House");
    town.addEdge("Town Square", "Armory");
    town.addEdge("Town Square", "Fountain");
    town.addEdge("House", "Armory");
    town.addEdge("House", "Fountain");
    town.addEdge("Armory", "Fountain");
    town.addEdge("Fountain", "Chapel");
    town.addEdge("Chapel", "Library");
    town.addEdge("Library", "Crossroads");

    cin.ignore();
    cout << "Please input your username: ";
    getline (cin, user);
    cout << "\nType Y to start or N to leave";
    cout << "\n\nWould you like to start: ";
    cin >> startEnd;

    if (startEnd == 'N' || startEnd == 'n'){
        leave();
        return 0;
    }

    vector<string> visitedLocation;
    visitedLocation.push_back(currentLocation);
    

    vector<records> record;

    if (loadRecords("Data/townRecords.csv", record) == false){
        return 1;
    }


        


    /* 
    Here is an overvew of this section: it brings you into a loop and depending on which where you choose to go it will move through the code
    new options will show up. After choosing where you want to go you will get some text and then an option on where you want to go next
    */

    do {

        cout << "Dear " << user;
        cout << "\n\nRecently I found a town, I know it might not seem like much but this one was different it was in a cave.";
        cout << "\nI know that I could have gone into and explored this town but I'm going to leave that to you. There is something off about";
        cout << "\nthis place. I just can't figure it out. Your a braver person than I so let me know what you find. Good Luck.";
            vector<string> options = town.getAdjacent(currentLocation);
        cout << "\n\nWhere would you like to go? " << "\na: the town\nb: leave\n";
        cin >> leaveStay;

        if ((leaveStay == 'a') || (leaveStay == 'A')){
            theTown();
            cout << "\n\ta. The house to your left\n\tb. The abandond armory\n\tc. The fountain\n";
            cin >> userInput;

            while (gameRunning){
                vector<string> options = town.getAdjacent(currentLocation);

                cout << "\nCurrent location: " <<  currentLocation;
                cout << "\n Where would you like to go next";
                cout << "Type 0 to go back";
                cout << "Type -1 to open menu";

                for (int i = 0; i < options.size(); i++){
                    cout << "\n" << i + 1 << ". " << options[i];
                }
                cout << "\nChoice: ";
                cin >> userInput;
                
                //for backtracking
                if (userInput == 0){
                    if (!history.empty()){
                        currentLocation = history.top();
                        history.pop();
                    }
                    else {
                        cout << "There is nowhere to go back to.";
                    }
                }else if (userInput == -1){
                    if (menu(tookAxe, randKey, visitedLocation) == false){
                        gameRunning = false;
                    }
                }
                // this goes through all the options
                else if (userInput >= 1 && userInput <= options.size()){
                    history.push(currentLocation);
                    currentLocation = options[userInput - 1];

                    visitedLocation.push_back(currentLocation);
                    displayRecords(currentLocation, record);

                    if (currentLocation == "House"){
                        randKey = house();
                    }else if (currentLocation == "Armory"){
                        armory();
                    }else if (currentLocation == "Fountain"){
                        fountain();
                    }else if (currentLocation == "Chapel"){
                        chapel(randKey);
                    }else if (currentLocation == "Library"){
                        library(tookAxe);
                    }else if (currentLocation == "Crossroads"){
                        theCrossroads();
                        gameRunning = false;
                    }else if (currentLocation == "Hidden Passage"){
                        hiddenPassage();
                    }else if (currentLocation == "Archive"){
                        archive();
                    }
                }
                else{
                    cout << "That choice is invalid";
                }
            }

        }else if ((leaveStay == 'b') || (leaveStay == 'B')){
            leave();
            gameRunning = false;
        }  
        

    }while ((startEnd == 'Y') || (startEnd == 'y'));
   
    return 0;
}

