#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

class Graph {
    char type_graph;

    int N, D, W;
    int* M;

    vector<vector<int>> graph_edges;
    vector<vector<pair<int, int>>> graph_ad_v;
    vector<vector<int>> graph_ad_matrix;

public:
    void readGraph(string fileName) {
        ifstream fin;
        fin.open(fileName);

        if (fin.is_open()) {
            fin >> type_graph;

            if (type_graph == 'E') {
                M = new int;

                fin >> N >> *M >> D >> W;

                if (W == 1) {
                    int a, b, w;

                    for (int i = 0; i < *M; i++) {
                        fin >> a >> b >> w;

                        graph_edges.emplace_back(vector<int>{a,b,w});
                    }
                }
                else {
                    int a, b;

                    for (int i = 0; i < *M; i++) {
                        fin >> a >> b;

                        graph_edges.emplace_back(vector<int>{a,b});
                    }
                }

                cout << "Граф в виде списка ребер прочитан" << endl;
            }

            else if (type_graph == 'L') {
                fin >> N >> D >> W;
                fin.ignore();

                string line;
                graph_ad_v.resize(N+1);

                for (int i = 1; i < N+1; i++) {
                    getline(fin, line);
                    istringstream iss(line);

                    int b,w;
                    w = 1;

                    while (!iss.eof()) {
                        iss >> b;

                        if (W == 1){
                            iss >> w;
                        }

                        graph_ad_v[i].emplace_back(b,w);

                        if (D == 0) {
                            graph_ad_v[b].emplace_back(i,w);
                        }
                    }
                }

                cout << "Граф в виде списка смежных ребер прочитан" << endl;
            }

            else if (type_graph == 'C') {
                fin >> N >> D >> W;
                fin.ignore();

                string line;
                graph_ad_matrix.resize(N+1);

                for (int i = 1; i < N+1; i++) {
                    getline(fin, line);
                    istringstream iss(line);

                    int e;

                    while (!iss.eof()) {
                        iss >> e;

                        graph_ad_matrix[i].emplace_back(e);
                    }
                }

                cout << "Граф в виде матрицы смежности прочитан" << endl;
            }
        }

        fin.close();
    }

    void addEdge(int from, int to, int weight = 1) {
        if (type_graph == 'E') {
            if (W == 1) {
                graph_edges.emplace_back(vector<int>{from, to, weight});
            }
            else {
                graph_edges.emplace_back(vector<int>{from, to});
            }

            *M++;

            if (to >= graph_ad_v.size()) {
                N++;
            }

            if (from >= graph_ad_v.size()) {
                N++;
            }
        }

        else if (type_graph == 'L') {
            graph_ad_v[from].emplace_back(to, weight);

            if (D == 0) {
                graph_ad_v[to].emplace_back(from, weight);
            }

            if (to >= graph_ad_v.size()) {
                N++;
            }

            if (from >= graph_ad_v.size()) {
                N++;
            }
        }

        else if (type_graph == 'C'){
            if (from < graph_ad_matrix.size() - 1 && to < graph_ad_matrix.size() - 1) {
                graph_ad_matrix[from][to-1] = weight;
                graph_ad_matrix[to][from-1] = weight;
            }

            else {
                graph_ad_matrix[to].emplace_back(weight);

                graph_ad_matrix.resize(N+2);

                N = graph_ad_matrix.size() - 1;

                for (int i = 1; i < N+1; i++) {
                    if (i != to) {
                        graph_ad_matrix[i].emplace_back(0);

                        graph_ad_matrix[from].emplace_back(0);
                    }

                    else if (i == to) {
                        graph_ad_matrix[from].emplace_back(weight);
                    }
                }

                graph_ad_matrix[from].emplace_back(0);
            }
        }
    }

    void removeEdge(int from, int to) {
        if (type_graph == 'E') {
            for (int i = 0; i < *M; i++) {
                if (graph_edges[i][0] == from && graph_edges[i][1] == to) {
                    graph_edges.erase(graph_edges.begin() + i);

                    break;
                }
            }

            *M--;
        }

        else if (type_graph == 'L') {
            for (int i = 0; i < graph_ad_v[from].size(); i++) {
                if (graph_ad_v[from][i].first == to) {
                    graph_ad_v[from].erase(graph_ad_v[from].begin() + i);
                }
            }
        }

        else if (type_graph == 'C'){
            graph_ad_matrix[from][to-1] = 0;
        }
    }

    int changeEdge(int from, int to, int newWeight) {
        int old_weight;

        if (type_graph == 'E') {
            for (int i = 0; i < *M; i++) {
                if (graph_edges[i][0] == from && graph_edges[i][1] == to) {
                    old_weight = graph_edges[i][2];

                    graph_edges[i][2] = newWeight;

                    break;
                }
            }
        }

        else if (type_graph == 'L') {
            for (int i = 0; i < graph_ad_v[from].size(); i++) {
                if (graph_ad_v[from][i].first == to) {
                    old_weight = graph_ad_v[from][i].second;

                    graph_ad_v[from][i].second = newWeight;
                }
            }
        }

        else if (type_graph == 'C'){
            old_weight = graph_ad_matrix[from][to-1];

            graph_ad_matrix[from][to-1] = newWeight;
        }

        return old_weight;
    }

    void transformToAdjList() {
        graph_ad_v.resize(N+1);

        if (type_graph == 'E') {
            for (int i = 0; i < *M; i++) {
                graph_ad_v[graph_edges[i][0]].emplace_back(graph_edges[i][1], graph_edges[i][2]);

                if (D == 0) {
                    graph_ad_v[graph_edges[i][1]].emplace_back(graph_edges[i][0], graph_edges[i][2]);
                }
            }

            delete M;

            graph_edges.clear();
            graph_edges.shrink_to_fit();

            cout << "Список ребер -> Список смежных вершин" << endl;
        }

        else if (type_graph == 'C') {
            for (int i = 1; i < N+1; i++) {
                for (int j = 0; j < N; j++) {
                    if (graph_ad_matrix[i][j] != 0) {
                        graph_ad_v[i].emplace_back(j+1, graph_ad_matrix[i][j]);
                    }
                }
            }
            graph_ad_matrix.clear();
            graph_ad_matrix.shrink_to_fit();

            cout << "Матрица смежности -> Список смежных вершин" << endl;
        }

        type_graph = 'L';
    }

    void transformToAdjMatrix() {
        graph_ad_matrix.resize(N+1);

        for (int i = 1; i < N+1; i++) {
            graph_ad_matrix[i].resize(N);
        }

        if (type_graph == 'E') {
            for (int i = 0; i < *M; i++) {
                graph_ad_matrix[graph_edges[i][0]][graph_edges[i][1] - 1] = graph_edges[i][2];

                if (D == 0) {
                    graph_ad_matrix[graph_edges[i][1]][graph_edges[i][0] - 1] = graph_edges[i][2];
                }
            }

            delete M;

            graph_edges.clear();
            graph_edges.shrink_to_fit();

            cout << "Список ребер -> Матрица смежности" << endl;
        }

        else if (type_graph == 'L') {
            for (int i = 1; i < N+1; i++) {
                int size_row = graph_ad_v[i].size();

                for (int j = 0; j < size_row; j++) {
                    graph_ad_matrix[i][graph_ad_v[i][j].first - 1] = graph_ad_v[i][j].second;
                }
            }

            graph_ad_v.clear();
            graph_ad_v.shrink_to_fit();

            cout << "Список смежных вершин -> Матрица смежности" << endl;
        }


        type_graph = 'C';
    }

    void transformToListOfEdges() {
        if (type_graph == 'C') {
            for (int i = 1; i < N+1; i++) {
                for (int j = 0; j < N; j++) {
                    if (graph_ad_matrix[i][j] != 0 && find(graph_edges.begin(), graph_edges.end(), vector<int>{j+1, i, graph_ad_matrix[i][j]}) == graph_edges.end()) {
                        graph_edges.emplace_back(vector<int>{i,j+1,graph_ad_matrix[i][j]});
                    }

                    else if (graph_ad_matrix[i][j] != 0 && find(graph_edges.begin(), graph_edges.end(), vector<int>{j+1, i, graph_ad_matrix[i][j]}) != graph_edges.end()
                        && D == 1) {
                        graph_edges.emplace_back(vector<int>{j+1,i,graph_ad_matrix[i][j]});
                    }
                }
            }

            graph_ad_matrix.clear();
            graph_ad_matrix.shrink_to_fit();

            cout << "Матрица смежности -> Список ребер" << endl;
        }

        else if (type_graph == 'L') {
            for (int i = 1; i < N+1; i++) {
                int size_row = graph_ad_v[i].size();

                for (int j = 0; j < size_row; j++) {
                    if (find(graph_edges.begin(), graph_edges.end(), vector<int>{graph_ad_v[i][j].first, i, graph_ad_v[i][j].second}) == graph_edges.end()
                        && find(graph_edges.begin(), graph_edges.end(), vector<int>{i, graph_ad_v[i][j].first, graph_ad_v[i][j].second}) == graph_edges.end()) {

                        graph_edges.emplace_back(vector<int>{i, graph_ad_v[i][j].first, graph_ad_v[i][j].second});
                    }

                    else if (find(graph_edges.begin(), graph_edges.end(), vector<int>{graph_ad_v[i][j].first, i, graph_ad_v[i][j].second}) != graph_edges.end()
                        && D == 1) {
                        graph_edges.emplace_back(vector<int>{i, graph_ad_v[i][j].first, graph_ad_v[i][j].second});
                    }
                }
            }

            graph_ad_v.clear();
            graph_ad_v.shrink_to_fit();

            cout << "Список смежных вершин -> Список ребер" << endl;
        }


        M = new int(0);
        *M = graph_edges.size();

        type_graph = 'E';

    }

    void writeGraph(std::string fileName) {
        ofstream fout;
        fout.open(fileName);

        if (type_graph == 'E') {
            fout << type_graph << " " << N << " " << *M << "\n" <<
            D << " " << W << endl;

            if (W == 0) {
                for (int i = 0; i < *M; i++) {
                    fout << graph_edges[i][0] << " " << graph_edges[i][1] << "\n";
                }
            }
            else if (W == 1) {
                for (int i = 0; i < *M; i++) {
                    fout << graph_edges[i][0] << " " << graph_edges[i][1] <<
                        " " << graph_edges[i][2] << "\n";
                }
            }

        }
        else if (type_graph == 'L') {
            fout << type_graph << " " << N << "\n" <<
                D << " " << W << endl;

            for (int i = 1; i < N+1; i++) {
                int size_row = graph_ad_v[i].size();

                for (int j = 0; j < size_row; j++) {
                    if (j + 1 != size_row) {
                        fout << graph_ad_v[i][j].first << " " << graph_ad_v[i][j].second << " ";
                    }

                    else if (j + 1 == size_row) {
                        fout << graph_ad_v[i][j].first << " " << graph_ad_v[i][j].second << endl;
                    }
                }
            }
        }

        else if (type_graph == 'C') {
            fout << type_graph << " " << N << "\n" <<
                D << " " << W << endl;

            for (int i = 1; i < N+1; i++) {
                for (int j = 0; j < N; j++) {
                    if (j + 1 != N) {
                        fout << graph_ad_matrix[i][j] << " ";
                    }

                    else if (j + 1 == N) {
                        fout << graph_ad_matrix[i][j] << endl;
                    }
                }
            }
        }

        fout.close();

        cout << "Граф записан в " << fileName << endl;
    }
};


int main() {

    Graph a;
    a.readGraph("input_1e5_1e5.txt");

    a.transformToAdjMatrix();

    a.addEdge(6, 2, 10);
    a.removeEdge(2, 3);

    a.writeGraph("result_c.txt");

    a.transformToAdjList();

    a.addEdge(4, 1, 44);
    a.removeEdge(4, 5);

    a.writeGraph("result_l.txt");

    a.transformToListOfEdges();

    a.addEdge(5, 2, 7);
    a.removeEdge(3, 5);

    a.writeGraph("result_e.txt");


    return 0;
}