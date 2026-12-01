#ifndef STORYGRAPH_H
#define STORYGRAPH_H

# include <iostream>
# include <string>
# include <vector>

using namespace std;

struct Vertex{
    string location;
    vector<string> adjacent;
};


class StoryGraph{
    private:
        vector<Vertex> vertices;
        int numEdges;

    public:
        StoryGraph();
        void addVertex(string location);
        void addEdge(string location1, string location2);
        vector<string> getAdjacent(string location);
        void printGraph();
};

#endif