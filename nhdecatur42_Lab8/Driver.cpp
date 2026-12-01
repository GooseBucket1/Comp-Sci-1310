/*
	file name: Driver.cpp
	Name: Noelle Decatur
	purpose: prints menu and goes througn the motions of adding, fixing, and deleating videos
*/
#include "HashTable.h"
#include "Video.h"
#include "CSVHelper.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

//function prototypes
bool loadVideos(string, HashTable<Video>&, int&, int&, int&, int&);
void printVideo(const Video& v);
int menu();

// TODO: implement printVideo and any helper functions you choose.

// TODO: create the menu from the assignment (options 1-7).

int main() {
	const int BUCKETS = 1010;
    HashTable<Video> videos(BUCKETS);

	int processed = 0;
	int inserted = 0;
	int updated = 0;
	int skipped = 0;
	string filename = "youtube_hash_lab_data.csv";

	// TODO: call loadVideos function sending the appropriate arguments
	if(!loadVideos(filename, videos, processed, inserted, updated, skipped)){
		cout << "File could not load";
		return -1;
	}
    
	//print how many processed, inserted, updated, & skipped
	cout << "loaded " << processed << "rows; " << inserted << " unique videos; " << updated << " updates; " << skipped << "skipped.";
	
    // TODO: implement all requirements.
	int choice;

	//this goes through the different choices you will make
	do {
		cout << "\n========== YOUTUBE VIRAL VIDEO TRACKER ==========\n";
		choice = menu(); 

		switch (choice){
			case 1:{
				string id;

				cout << "You chose to look up a video";
				cout << "\nEnter Video ID: ";
				getline(cin, id);
				Video v;

				if(videos.getValue(id, v)){
					printVideo(v);
				}else{
					cout << "Sorry we could not find the video";
				}
				break;
			}
			// this crates a new video that you add
			case 2:{
				string newVidID;
				string newTitle;
				string newComments;
				string newChannel;
				long long views;
				long long likes;
				long long comments;
			
				cout << "You chose to add a new video.";
				cout << "\nEnter new video ID: ";
				getline(cin, newVidID);

				Video exist;
				if(videos.getValue(newVidID, exist)){
					cout << "That ID already exists; use Update instead";
				}else{
					cout << "Title: ";
					getline(cin, newTitle);

					cout << "Channel: ";
					getline(cin, newChannel);

					cout << "views: ";
					cin >> views;
					while(!cin){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> views;
					}
					
					cin.ignore();
					cout << "likes: ";
					cin >> likes;
					while(!cin){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> likes;
					}

					cin.ignore();
					cout << "comments: ";
					cin >> comments;
					while(!cin){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> comments;
					}
					cin.ignore();

					Video newVid{newVidID, newTitle, newChannel, views, comments};
					videos.putValue(newVidID, newVid);
				}
				break;
			}
			// this updates a videos statistics
			case 3:{
				string id;
				cout << "You chose to update video statistics.";
				cout << "\nVideo ID: ";
				getline(cin, id);
				Video v;

				if(videos.getValue(id, v)){
					cout << "Enter updated values";

					cout << "New views: ";
					cin >> v.views;
					while(!cin){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> v.views;
					}
					
					cin.ignore();
					cout << "New likes: ";
					cin >> v.likes;
					while(!cin){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> v.likes;
					}

					cin.ignore();
					cout << "New comments: ";
					cin >> v.commentCount;
					while(!cin){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> v.commentCount;
					}
					cin.ignore();

				}

				break;
			}
			// removes a video
			case 4:{
				string id;

				cout << "You chose to remove a video.";
				cout << "\nVideo ID: ";
				getline(cin, id);

				if(videos.removeValue(id)){
					cout << "Removed.";
				}else{
					cout << "Sorry, that video does not exist";
				}
				break;
			}
			case 5:{
				cout << "You chose to print statistics";
				videos.printStatistics();
				break;
			}
			case 6:{
				int bucketIndex;

				cout << "You chose to print a bucket";
				cout << "\nEnter bucket index (0 to 1009): ";
				cin >> bucketIndex;

				while(!cin || (bucketIndex < 0 || bucketIndex >= videos.getBucketCount())){
						cin.clear();
						cin.ignore(100, '\n');
						cout << "\nOops! Enter a valid number: ";
						cin >> bucketIndex;
					}
				cin.ignore();
				videos.printBucket(bucketIndex);

				break;
			}
		}
	}while(choice != 7);
	cout << "\nSee you later!";

    return 0;
}

//this function is given to you but you need to put a proper 
//comment block here to explain purpose of function
bool loadVideos(string filename, HashTable<Video>& table, int& processed, int& inserted, int& updated, int& skipped) {
    //variable definitions and initializations
	vector<string> fields;
	long long views, likes, comments;
    string line;
    processed = 0;
	inserted = 0;
	updated = 0; 
	skipped = 0;
	
	//open the input file
	ifstream input(filename);
	
	if (!input) 
		return false;
	
	getline(input, line); // Skip the CSV header line.
    while (getline(input, line)) 
	{
        processed++;
        if (!parseCSVLine(line, fields) || fields.size() != 6 ||
            fields[0].empty() || !readNonnegativeNumber(fields[3], views) ||
            !readNonnegativeNumber(fields[4], likes) ||
            !readNonnegativeNumber(fields[5], comments)) {
            skipped++;
        }
		else
		{
			Video video;
			video.videoId = fields[0];
			video.title = fields[1];
			video.channelTitle = fields[2];
			video.views = views;
			video.likes = likes;
			video.commentCount = comments;
			if (table.putValue(video.videoId, video)) 
				inserted++;
			else 
				updated++;
		}
    }
	
    return true;
}

// prints menu and checks there choice 
int menu (){
	int choice;
	cout << "1. Find video by ID";
	cout << "\n2. Add new video";
	cout << "\n3. Update video statistics";
	cout << "\n4. Remove video";
	cout << "\n5. Display hash table statistics";
	cout << "\n6. Display a bucket";
	cout << "\n7. Exit";
	cout << "\nCHOOSE 1-7: ";
	cin >> choice;

	// TODO: handle invalid numeric input.
	while(!cin || (choice < 1 || choice > 7)){
		cin.clear();
		cin.ignore(100, '\n');
		cout << "\nOops! You need to add a valid Number (1-7): ";
		cin >> choice;
	}
	cin.ignore(100, '\n');
	return choice;
}

// prints video titles 
void printVideo(const Video& v){
	cout << "\nID: " << v.videoId;
	cout << "\nTitle: " << v.title;
	cout << "\nChannel: " << v.channelTitle;
	cout << "\nVeiws: " << v.views;
	cout << "\nLikes: " << v.likes;
	cout << "\nComments: " << v.commentCount;
}