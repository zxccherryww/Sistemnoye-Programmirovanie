#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <algorithm>

void printStack(std::stack<int> s, const std::string& label) {
    std::cout << label << "[";
    std::vector<int> temp;
    while (!s.empty()) {
        temp.push_back(s.top());
        s.pop();
    }
    for (int i = temp.size() - 1; i >= 0; i--) {
        std::cout << temp[i];
        if (i > 0) std::cout << " ";
    }
    std::cout << "]" << std::endl;
}

class Graph {
    int numVertices;
    std::vector<std::vector<int>> adj;
    std::vector<bool> visited;
    bool verbose;

public:
    Graph(int v, bool verboseMode = false) {
        numVertices = v;
        adj.resize(v);
        visited.resize(v, false);
        verbose = verboseMode;
    }
    
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    void DFS(int startVertex) {  // Переименовал BFS → DFS
        std::fill(visited.begin(), visited.end(), false);
        std::stack<int> stack;
        visited[startVertex] = true;
        stack.push(startVertex);
        
        if (verbose) {
            printStack(stack, "Начало: ");
        }
        
        int step = 1;
        while (!stack.empty()) {
            int currentVertex = stack.top();
            stack.pop();
            
            if (verbose) {
                std::cout << "Шаг " << step++ << ": Обрабатываем вершину " << currentVertex << std::endl;
            }
            
            for (int neighbor : adj[currentVertex]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    stack.push(neighbor);
                    if (verbose) {
                        std::cout << "  Добавляем соседа " << neighbor << " в стек" << std::endl;
                    }
                }
            }
            
            if (verbose && !stack.empty()) {
                printStack(stack, "Текущий стек: ");
            }
        }
        
        if (verbose) {
            std::cout << "DFS завершен!" << std::endl;  // Исправлено сообщение
        }
    }
    
    void printGraph() {
        for (int i = 0; i < numVertices; i++) {
            std::cout << "Вершина " << i << ": ";
            for (int neighbor : adj[i]) {
                std::cout << neighbor << " ";
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    Graph g(6, true);
    
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    
    std::cout << "Граф:" << std::endl;
    g.printGraph();
    std::cout << "\nЗапуск DFS с вершины 0:" << std::endl;
    g.DFS(0);
    
    return 0;
}