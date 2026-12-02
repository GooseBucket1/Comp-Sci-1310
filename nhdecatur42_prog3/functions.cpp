# include <iostream>
# include <string>
# include <cstdlib>
# include <ctime>
# include <iomanip>
# include <chrono>
# include <thread>
# include <fstream>
# include <sstream>
# include "game.h"

using namespace std;


/*
The armory gives you the option to take or leave an axe and this desision will affect you latter on in the game
*/
void armory(){
    string takeLeaveAxe;
    cout << "\n\nYou walk into the armory, there is nothing there but a few broken wepons and some still intact. Dust and chard wood are scattered across the tables and floors";
    cout << "\nWould you like to take an axe? Type Yes if you would like to take it and No to leave it. ";
    cin >> takeLeaveAxe;
    if ((takeLeaveAxe == "yes") || (takeLeaveAxe == "Yes")){
        tookAxe = true;
        cout << "You took the Axe just in case.";
    }
    else if ((takeLeaveAxe == "no") || (takeLeaveAxe == "No")){
        cout << "You left the axe behind beleving you didn't need it.";
    }
}

/*
Once you reach the fountain no matter what the chapple will open up and the choice to go there comes up, but this is just a text function
*/
void fountain(){
    cout << "You head to the fountain and stair at it for a moment. You wonder why a angel... like it is watching over the town but from what you don't know.";
    cout << "\nYou clime up this fountain and look over the town, you see somthing in the distance it blends in with the cave walls but it has the silowet of a chaple.";
}

/*
Once you get to the house you will be given some text and descriptions and then give you a random key 
*/
int house(){
    srand(time(0));
    randKey = rand() % (10000 - 1000 + 1) + 1000;

    cout << "\n\nYou enter the house to your left the house has a yellow hew to it, the walls are falling apart and the roof is caving in. You wonder how the town got here";
    cout << "There is a Journal on the dresser you dust it off and open to the vary beginning in it is a poem, it reads";

    ////// Taken from The King In Yellow (1895)
    cout << "\n\nAlong the shore the clowd wave break,\nthe twin suns sink behind the lake,\nthe shadows lengthen In Carcosa";
    cout << "\n\nStrange is the night where black stars rise,\nand strange moons circle through the skies\nbut stranger still is lost carcosa";
    cout << "\n\nSongs that hyades shall sing,\nwhere flap the tatters of the King,\nmust die unheard in dim Carcosa";
    cout << "\n\nSong of my soul, my voice is dead;\ndie thou, unsing, as tears unshed\nshall dry and die in lost Carcosa";
    cout << "\n" << randKey << "\n\n";
    return randKey;

}

/*
The chaple requiers a key in order to get into this section you can't go further without it
*/
bool chapel(int randKey){
    int userKey;
    cout << "\n\nYou start heading over to the chapple the lights from the town start to faid and the lantern in your hand is your only source of light as you enter the chapple you look around ";
    cout << "\nIt's dishevaled like the other houses but there is a traped door on the ground it needs a code.";
    cout << "\nPlease enter the code: ";
    cin >> userKey;
    if (userKey == randKey){
        cout << "\nYou explore the church there are a few religous texts but nothing out of the ordinary. You see a traped door and go to the basement.\n";
        return true;
    }
    else if (userKey != randKey){
        cout << "The code doesn't work. You wonder why, maybe you typed it in wrong or missed something back in the town.";
        return false;
    }

}

/*
this is really just the start of the game
*/
void theTown(){
    cout << "You enter this town the houses and shops here are abandoned, cobwebs everywhere, and a large fountain at the center this fountain has an angel standing on it.";
    cout << "\nWhere would you like to explore?";
}

/*
this is the first ending and it is just shows up if you just want to leave at the begining of the game
*/
void leave(){
    cout << "You leave this cave and the town to live out the rest of your life. You wonder what secrets that town held but it no longer matters to you";
	cout << "\n\nEnding 1 of 4";
}

/*
The crossroads is outside of the loop and only appers if once you make it through the chapple it prompts you to go left or right and depending on which you choose 
it will give you one of two endings. 
*/
void theCrossroads(){
    char userChoice;
    cout << "You find a staircase bairly lit up you go down it's too late to turn around now you move down the stairs.";
    cout << "\n and now your standing in front of a long tunnle you contine you finnaly reach the crossroads there is no turning back now.";
    cout << "\n\n Do you wish to turn Right(R) or Left(L)?";
    cin >> userChoice;

    if ((userChoice == 'r') || (userChoice == 'R')){
        cout << "You go to your right. You move through this long winding tunnle and then you see light and somehow your back outside again...";
        cout << "\nMore importantly you are back where you started this shoulden't have happend the cave you went through never had a loop it lead to the village.";
        cout << "\nYou go back home and write in your jurnal about what you have seen having the feeling that you never want to return to that erie viliage.";
        cout << "\n\nEnding 3 of 4";   
    }
    else if ((userChoice == 'l') || (userChoice == 'L')){
        cout << "You feel as if you need to go left, you don't know why but you move there anyway. The tunnle gets darker you can't see your hands in fron of your face";
        cout << "\nanymore you are moving purly off of your sences. Then you see it, a door built into this masave cavern udorned in gold.";
        cout << "\nIt gives off this ominous glow. You move tward it to curious to turn back you peak trough the cracked doors...";
    
   
        /*
        This next section stalls the dots and as well as the image befor reveling the final message. I was able to do this with help from this here 
        https://stackoverflow.com/questions/27184746/pausing-between-cout-statements-for-a-set-duration 
        */
        
        cout << "\n\n.";
        chrono::milliseconds dura(1000);////holds the dots for 1 second
        std::this_thread::sleep_for(dura);
        cout << "..";
        ////holds the dots for 1 second
        std::this_thread::sleep_for(dura);
        cout << "...";
        chrono::milliseconds dura1(3000);////holds the dots for 3 seconds
        std::this_thread::sleep_for(dura1);

        theKing();
        chrono::milliseconds dura2(5000);/// holds image for 5 seconds
        std::this_thread::sleep_for(dura2);

        cout << "\n\n\nYou run";
        cout << "\nYou should never have come here";
        cout << "\nYou write a letter to the next person curious enough to follow the unfourtnate path you took";
        cout << "\nYou end the letter with one last warning";
        cout << "\n\nWhatever you do at the crossroads, don't turn left.";
        cout << "\n\nEnding 4 of 4";
        
    }
}

/*
This shows up if you enter the right code in the chapple. This is when the axe comes in and you have a few options in case something happens ending 2 is here
*/
bool library(bool tookAxe){
    char userlibChoice;
    cout << "You enter the basement it's a library. It's small nothing out of the ordinary for a library. You find a book on the desk,";
    cout << "\nit tells you a bit about the vilage you just been through, that they all beleave that there king is comming and that he will save them.";
    cout << "\nThe writer explans that he beleaves this King is already here, watching him write this.";

    cout << "\nThe writer tells us to turn back, to leave the game, that continuing is not for us...";
    cout << "\n\nYou close the book and continue to look around the library. There is a bookshelf you don't know why but you feel as though somthing is behind it.";
    cout << "\n\nWould you like to take the axe to it yes(y) or no(n)";
    cin >> userlibChoice;

    /// need to check if user has axe and makes sure that the player actually has
    /// the axe
    if (((userlibChoice == 'y') || (userlibChoice == 'Y')) && tookAxe == true){
        return true;
    }
    else if (((userlibChoice == 'y') || (userlibChoice == 'Y')) && tookAxe == false){
        cout << "\nYou want to break the the bookshelf down but you can't not until you get somthing to brake it.";
        return false;
    }
    else if (((userlibChoice == 'n') || (userlibChoice == 'N')) && tookAxe == true){
        cout << "\nYou leave maybe there is a reason evrything is so locked up.";
        cout << "\nEnding 2 of 4";
        return false;
    }
    else if (((userlibChoice == 'n') || (userlibChoice == 'N')) && tookAxe == false){
        cout << "\nYou don't have an axe to even try and break the bookshelf, so you leave the town and the secrets it holds.";
        cout << "Ending 2 of 4";
        return false;
    }
}

void hiddenPassage(){
    cout << "You found this hidden area of the town it's odd but you still feel like you need to go further";
}   

void archive(){
    cout << "beyond the tunnle is a room, it had gold arches all across it journals that were never finished there was this odd";
    cout << "\nfeeling in this room. As though it held so much knowlegde that it was untouchable or maybe unfathonable.";
}

/*
This is the menu it gives you options to see your inventory, progress, and you can 
even leave the game or go back to it. 
The veiw progress should show you where you have been in the world and clues obtained
The veiw inventory will show you the items you have obtained 
*/
bool menu(bool tookAxe, int randkey, const vector<string>& visitedLocation){

    int choice;
    bool menuRunning = true;
    bool returnToGame = true;

    while (menuRunning){
        cout << "-------------- Menu ----------------";

        cout << "\n1. View Inventory";
        cout << "\n2. View Progress";
        cout << "\n3. Go Back to Game";
        cout << "\n4. Leave the Game";
        cout << "\nPlease enter a menu option: ";

        cin >> choice;

        if (choice == 1){
            cout << "------------ Inventory ------------";
            cout << "\nThe key is: " << randKey;
            cout << "\nDid you pick up the axe: ";
            if (tookAxe == true){
                cout << "Yes";
            }else{
                cout << "No";
            }

        }else if (choice == 2){
            cout << "------------ Progress ------------";
            for (int i = 0; i < visitedLocation.size(); i++){
                cout << i + 1 << ". " << visitedLocation[i] << endl;
            }

        }else if (choice == 3){
            menuRunning = false;

        }else if (choice == 4){
            returnToGame = false;
            menuRunning = false;
        }else{
            cout << "\nThat is invalid please try again";
        }
    return returnToGame;
    }
}

bool loadRecords(string filename, vector<records>& record){
    ifstream inputFile(filename);
    string line;

    if (!inputFile.is_open()){
        cout << "Could not open the file.";
        return false;
    }

    getline(inputFile, line);

    while(getline(inputFile, line)) {
        stringstream ss(line);
        records newRecords;

        getline(ss, newRecords.recordID, ',');
        getline(ss, newRecords.location, ',');
        getline(ss, newRecords.recordType, ',');
        getline(ss, newRecords.description, ',');
        getline(ss, newRecords.importance, ',');
        record.push_back(newRecords);
    }
    inputFile.close();
    return true;
}

void displayRecords(string location, const vector<records>& record){
    bool foundRecord = false;
    cout << "---------- Town Records ----------" << endl;
    for (int i =0; i < record.size(); i++){
        if (record[i].location == location) {
            cout << "Record type: " << record[i].recordType << endl;
            cout << "Description: " << record[i].description << endl;
            cout << "Importance: " << record[i].importance << endl;
            foundRecord = true;
        }
    }
    if (foundRecord == false){
        cout << "It's odd there are no records here...";
    }
}

void theKing(){
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@%@%%%%%%%%%%%%@%%@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#%%%%#%%%%%%%%%%%%%%%*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%+%%%%%%%%%%%%%%%#%%%%%%%%#%%%%%%#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#%%%%%%%%%%%%%%%%%%%%%%%%*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#%%%%%%%@%%%%%%%%%#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*+*#%%%%%%%%%%#*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@*=#%#*+#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*+*@@@#*+%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*+%%@@%*+#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*#@@@@%%**%@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*%@@@@@%#*#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#**%@@@@@%#**#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@%%%####@@@@%%####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%####%%%##%%%#########%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*##**#########***####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*********#**#***#####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%####***##*********#####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*###***###****+*##*###%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#####*##**###****#######%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%##*##*##***####*#######%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%######*####*###########%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%###*#######*#******####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%############*******###%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%####*###*##********###%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@@%%%%@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%####*####*##******####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@%%%%%@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%####*###%**#*******###%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@%%%%%@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#####*##%#*##*******##%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n@@@%%%%%@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%######*#####*#*******###%%%%%%%%%%%%%%%%%%%%%%%%%%@%%%%%%%%%%";
    cout << "\n@@@%%%%%@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%######**#####*#*****###%%%%%%%%%%%%%%%%%%%%%%%%%@@@%%%%%%%%%%";
    cout << "\n@@@%%%%%@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*###*****##***#****####%%%%%%%%%%%%%@@%%%%%%@@@@@@%%%%%%%%%%";
    cout << "\n@@@%@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*###*****###*******##*#%%%%%%%%%%%%%@@%%%%%%@@@@@%%%%%%%%%%%";
    cout << "\n@@@%@@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%#*###*****####*******#*#%%%%%@@@@%%%%@@%%%%%%@@@@@%%%%%%%%%%%";
    cout << "\n@%%@@@@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%#*###*******##******##**%%%%%%@@@%%%%@@@@@@@@@@@@@@@%%%%%%%%%";
    cout << "\n@%%@@@@@@@@@@@%%%%%%@%%%%%%%%%%%%%%%%%%***##*******###*#***##**%%%%%%@@@@@@@@@@@@@@@@@@@@@@%%%%%%%%%";
    cout << "\n@%%@%@@@@@%%%@@@%%%@@%%%%%%%%%%%%%%%%%%***##*******###**#***##*#%%%%%@@@@@@@%%%%@@@@@@@@@%%%%%%%%%%%";
    cout << "\n@%%%%@@@@@@@@@@@%%%@@%%%%%%%%%%%%%%%%%%***##*******######***##*#%%%%%%@@@@@@%%%%@@@@@@@@@%%%%%%%%%%%";
    cout << "\n%%%%%@@@@@@@@@@@@@@%%@%%%%%%%%%%%%%%%%%******#*****####**##**###%%%%%%@@@@@@@@@@@@@@@@@%%%%%%%%%%%%%";
    cout << "\n%%%%%%@@@@@@@@@@@@@%%@%%%%%%%%%%%%%%%%#****###******###*#****###%%%%%%%@@@@@@@@@@@@@@@@%%%%%%%%%%%%%";
    cout << "\n%%%%%%%@@@@@@@@@@@@%%@%%%%%%%%%%%%%%%%#****###***#**##%*#*######%%%%%%%%@@@@@@@@@@@@@@@%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%@@@@@@%%@@%%%%%%%%%%%%%%%%%%%#***####***#**######*##*##%%%%%%%%%%@@%@@@@@@@%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%@%%%%%%%%%%%%%%%%%%%#***#####***#**#########**##%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#***###%#***#***##%###*#***#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    /*
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%###****###%****#****#####**#***#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%######*#*##%%@****#****#%###**#***#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%######**####%%@****##***#%%#%#*+##**%%%#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%##########%%@****##***##%#%##**##*#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%########@%****%#**#*#%#%%##**##*%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#########@%***#%#**#**###%###**###%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#######%#%@%***#%#**#**###%%###*####%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#######%%#%@%***#%##*##**###%%#########%%#%%%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#%%%####%%#%@@#***%%##**##*#%##%%#############%%%%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%%##%%%%###%%#%%@@#*#*#%##**###*%###%@%#######*######%%%%%%%%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%###%@%%###%%%%#%%@@#*#*#%###**####%#%%%@%####%%##*#%###%%#%%#%%%%%%%%%%%%%%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%@@#####%#%%%%%@@@#*#*#%###**#%##%%#%%@%%#**%%####%%%###%########%%####%#%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%@@%%%######%%%%%%%@@@#*#**%%%##**%##%%%##%%@%#*#%%%#%%%%%%%%%%%#############%";
    cout << "\n@%%%%%%%%%%%%%%%%%%%%@%@%#%##%####%%@%%@@@@@%##**%%%##**%#%%@@%%#%%%##*##%%%%%%%%%%%%%%%###########%";
    cout << "\n%%%%%%%%%%%%%%%%%@%%%%@%#%##%###%%@@%%@@@@@@%###*#%%###*##%%@@@%##%@@####%%%%%%%%%%%%%%%%%#########%";
    cout << "\n@%%%%%%%%%%%%%%%%%%%%%%%%#%%#%%%%%@@%%@@@@@@@%%###%%%####%%@@@@@%%#%%%###%%%%%%%%%%%%%%%%%%%%##%###%";
    cout << "\n%%%%%%%%%%%%%%%%%%%%%%%%%%%##%%%%@@@%%@@@@@@@@%%###%%####%%@@@@@@@%#%%%%##%%%%%%%%##%%%%%%%%%%%%%%%%";
    */
}
