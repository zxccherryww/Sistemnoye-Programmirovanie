#include <iostream>
#include <vector>
#include <queue>
void printQueue(std::queue<int> q, const std::string & label){
    std::cout << label << "[";
    bool first = true;
    while(!q.empty()){
        if(!first){ 
            std::cout << " ";
        }
        std::cout << q.front();
        q.pop();
        first = false;
    }
    std::cout << " ]" << std::endl;
}
class Graph {
    int numVertices;
    std::vector<std::vector<int>> adj;
    std::vector<bool> visited;
    bool verbose;
public:
    Graph(int n, bool v = false) : numVertices(n), verbose(v) {
        adj.resize(n);
        visited.resize(n, false);
    }
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void BFS(int startVertex) {
        std::fill(visited.begin(), visited.end(), false);
        std::queue<int> q;
        visited[startVertex] = true;
        q.push(startVertex);
        if(verbose){
            printQueue(q, "очередь после добавления вершины ");
            std::cout << "посещенные вершины: ";
        }
        int step = 1;
        int level = 0;
        while(!q.empty()) { 
            if(verbose) {           
                int currentVertex = q.front();
                q.pop();
                std::cout << currentVertex << " ";
                
                for(int neighbor : adj[currentVertex]){
                    if(!visited[neighbor]){
                        visited[neighbor] = true;
                        q.push(neighbor);
                        if(verbose){ 
                            printQueue(q, "очередь ");
                        }
                        step++;
                    }
                }
                std::cout << std::endl;
                std::cout << "отказ заяв" << std::endl;
            }
        }
    }
};
int main() {
    Graph g1(5, true);
    g1.addEdge(0, 1);
    g1.addEdge(0, 2);
    g1.addEdge(1, 3);
    g1.addEdge(1, 4);
    g1.BFS(0);
    
    return 0;
}