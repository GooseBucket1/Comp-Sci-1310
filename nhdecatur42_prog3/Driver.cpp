/*


*/


# include <iostream>
# include <string>
# include <iomanip>
# include <stack>
# include "storyGraph.h"
# include "game.h"

using namespace std;

int main (){
    string user;
    char userInput;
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
    town.addEdge("Fountain", "Chaple");
    town.addEdge("Chaple", "Library");
    town.addEdge("Library", "Crossroads");

    cin.ignore();
    cout << "Please input your username: ";
    getline (cin, user);
    cout << "Type H for help if you run into problems";
    cout << "\nType Y to start or N to leave";
    cout << "\n\nWould you like to start: ";
    cin >> startEnd;

    vector<string> visitedLocation;
    string currentLocation = "Town Square";
    visitedLocation.push_back(currentLocation);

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
        cin >> userInput;

        if ((userInput == 'a') || (userInput == 'A')){
            theTown();
            cout << "\n\ta. The house to your left\n\tb. The abandond armory\n\tc. The fountain\n";
            cin >> userInput;

            while (gameRunning){
                vector<string> options = town.getAdjacent(currentLocation);

                cout << "\nCurrent location: " <<  currentLocation;
                cout << "\n Where would you like to go next";
                cout << "Type 0 to go back";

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
                }
                // this goes through all the options
                else if (userInput >= 1 && userInput <= options.size()){
                    history.push(currentLocation);
                    currentLocation = options[userInput - 1];

                    if (currentLocation == "House"){
                        house();
                    }else if (currentLocation == "Armory"){
                        armory();
                    }else if (currentLocation == "Fountain"){
                        fountain();
                    }else if (currentLocation == "Chapel"){
                        chaple(randKey);
                    }else if (currentLocation == "Library"){
                        library(tookAxe);
                    }else if (currentLocation == "Crossroads"){
                        theCrossroads();
                        gameRunning = false;
                    }
                }
                else{
                    cout << "That choice is invalid";
                }
            }

            /*
            //////////////// The House ///////////////////////////////
            if ((userInput == 'a') || (userInput == 'A')){
                house();
                cout << "\nWhere would you like to go next? " << "\na: The armory\nb: The fountain\n";
                cin >> userInput;
                //////////////////// house -> Armory //////////////////////////////

                if ((userInput == 'a') || (userInput == 'A')){
                    armory();
                    cout << "\nWhere would you like to go next? " << "\na: fountain\n";
                    cin >> userInput;
                    /////////////////////// house -> armory -> fountain /////////////////////////////
                    if ((userInput == 'a') || (userInput == 'A')){
                        fountain();
                        cout << "\nWhere would you like to go next? " << "\na: The chaple\n";
                        cin >> userInput;

                        if ((userInput == 'h') || (userInput == 'H')){
                        help();
                        }
                        //////////////// house -> armory -> fountain -> chapple /////////////
                        if ((userInput == 'a') || (userInput == 'A')){
                            chaple();
                            break;
                        } 
                    }  
                }
                   
                //////////////////// house -> fountain ////////////////////////////
                else if ((userInput == 'b') || userInput == 'B'){
                    fountain();
                    cout << "\nWhere would you like to go next?" << "\na: The armory\nb: The Chapple\n";
                    cin >> userInput;
                    /////////////// house -> fountain -> armory //////////////////////
                    if ((userInput == 'a') || (userInput == 'A')){
                        armory();
                        cout << "\nWhere would you like to go next?" << "\na: The chaple\n";
                        cin >> userInput;
                        ///////////// house -> fountain -> armory -> chapple //////////////////////
                        if ((userInput == 'a') || (userInput == 'A')){
                            chaple();
                            break;
                        }
                    }
                    //////////////////// house -> fountain -> chaple ///////////////////////
                    else if ((userInput == 'b') || (userInput == 'B')){
                        chaple();
                    } 
                } 
            }
            

            //////////////// The Armory ////////////////////////////
            else if ((userInput == 'b') || (userInput == 'B')){
                armory();
                cout << "\nWhere would you like to go next?" << "\na: The house\nb: The fountain\n";
                cin >> userInput;
                ///////////////// armory -> house ///////////
                if ((userInput == 'a') || userInput == 'A'){
                    house();
                    cout << "\nWhere would you like to go next?" << "\na: The fountain\n";
                    cin >> userInput;
                    ////////////// armory -> house -> fountain ///////////////
                    if ((userInput == 'a') || (userInput == 'A')){
                        fountain();
                        cout << "\nWhere would you like to go next?" << "\na: the chapple\n";
                        cin >> userInput;
                        /////////////// armory -> house -> fountain -> chaple ///////////////
                        if ((userInput == 'a') || (userInput == 'A')){
                            chaple();
                            break;
                        }    
                    }
                }
                
                /////////////// armory -> fountain ////////////////////
                else if ((userInput == 'b') || (userInput == 'B')){
                    fountain();
                    cout << "\nWhere would you like to go next?" << "\na: house\nb: chapple\n";
                    cin >> userInput;
                    ///////////// armory -> fountain -> house ///////////
                    if ((userInput == 'a') || (userInput == 'A')){
                        house();
                        cout << "\nWhere would you like to go next?" << "\na: chapple\n";
                        cin >> userInput;
                        ///////////// armory -> fountain -> house -> chapple ///////////
                        if ((userInput == 'a') || (userInput == 'A')){
                            chaple();
                            break;
                        }
                        
                    }
                    ///////////// armory -> fountain -> chaple //////////////
                    else if ((userInput == 'b') || (userInput == 'B')){
                        chaple();
                    }
                }
            }
            

            /////////////// The Fountain //////////////////////////////////////
            else if ((userInput == 'c') || (userInput == 'C')){
                fountain();
                cout << "\nWhere would you like to go next?" << "\na: The house\nb: The armory\nc: The chapple\n";
                cin >> userInput;
                //////////// fountain -> house ///////////////////
                if ((userInput == 'a') || (userInput == 'A')){
                    house();
                    cout << "\nWhere would you like to go next?" << "\na: aromory\nb: The chapple\n";
                    cin >> userInput;
                    ///////////// fountain -> house -> armory ///////////////
                    if ((userInput == 'a') || (userInput == 'A')){
                        armory();
                        cout << "\nWhere would you like to go next?" << "\na: The chapple\n";
                        //////////////// fountain -> house -> armory -> chapple /////////
                        if ((userInput == 'a') || (userInput == 'A')){
                            chaple();
                            break;
                        } 
                    }
                    //////////// fountain -> house -> chapple ///////////////
                    else if ((userInput == 'b') || (userInput == 'B')){
                        chaple();
                        break;
                    }
                }
                
                //////////// fountain -> armory /////////////
                else if ((userInput == 'b') || (userInput == 'B')){
                    armory();
                    cout << "\nWhere would you like to go next?" << "\na: The house\nb: The chapple\n";
                    ///////// fountain -> armory - > house ////////////////
                    if ((userInput == 'a') || (userInput == 'A')){
                        house();
                        cout << "\nWhere would you like to go next?" << "\na: The chapple\n";
                        ///////// fountain -> armory - > house -> chapple ////////////////
                        if ((userInput == 'a') || (userInput == 'A')){
                            chaple();
                            break;
                        }
                    }
                    ////////// fountain -> armory -> chapple ///////////////////
                    else if ((userInput == 'b') || (userInput == 'B')){
                        chaple();
                    }
                }
                ////////// fountain -> chapple //////////////
                else if ((userInput == 'c') || (userInput == 'C')){
                    chaple();
                    break;
                }
            
            }
        */

        }else ((userInput == 'b') || (userInput == 'B'));
            leave();
            break;
        

    }while ((startEnd == 'Y') || (startEnd == 'y'));
   
    return 0;
}

