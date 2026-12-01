// This entier file is for the graph
# include <iostream>
# include <string>
# include "storyGraph.h"

//StoryGraph:: puts the function into that class 
StoryGraph::StoryGraph(){
    numEdges = 0;
}

// crates vertexex
void StoryGraph::addVertex(string location){
    for (int i = 0; i < vertices.size(); i++){
        if (vertices[i].location == location){
            return;
        }
    }
    Vertex newVertex;
    newVertex.location = location;
    vertices.push_back(newVertex);
}

// this adds edges to the graph
void StoryGraph::addEdge(string location1, string location2){
    for (int i = 0; i < vertices.size(); i++){
        // for changes in locations
        if (vertices[i].location == location1){
            for (int j = 0; j < vertices.size(); j++){
                if(vertices[j].location == location2){
                    vertices[i].adjacent.push_back(location2);
                    vertices[j].adjacent.push_back(location1);
                    numEdges++;
                    return;
                }
            }
        }
    }
}

// prints graph
void StoryGraph::printGraph(){
    for (int i = 0; i < vertices.size(); i++){
        cout << vertices[i].location << "---->";
        for (int j = 0; j < vertices[i].adjacent.size(); j++){
            cout << vertices[i].adjacent[j] << " ";
        }
        cout << endl;
    }
}

vector<string> StoryGraph::getAdjacent(string location){
    for (int i = 0; i < vertices.size(); i++){
        if (vertices[i].location == location){
            return vertices[i].adjacent;
        }
    }
    return vector<string>(); // this reterns an empty vector aka the location was not found
}