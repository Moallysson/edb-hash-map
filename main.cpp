#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <cstdlib>
#include <ctime>

#include "tables/tree.h"

Tree* find_linear(std::vector<Tree>& trees, int id)
{
    for (auto& t : trees) {
        if (t.tree_id == id)
            return &t;
    }
    return nullptr;
}

long long benchmark_vector(std::vector<Tree>& trees, std::vector<int>& queries)
{
    auto start = std::chrono::high_resolution_clock::now();

    long long sum = 0;

    for (int id : queries) {
        for (const auto& t : trees) {
            if (t.tree_id == id) {
                sum += t.tree_id;
                break;
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Busca Sequencial(Vector): "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
              << " ms\n";

    return sum;
}

long long benchmark_hash(std::unordered_map<int, Tree>& tree_map, std::vector<int>& queries)
{
    auto start = std::chrono::high_resolution_clock::now();

    long long sum = 0;

    for (int id : queries) {
        auto it = tree_map.find(id);
        if (it != tree_map.end()) {
            sum += it->second.tree_id;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Busca Indexada(Hash): "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
              << " ms\n";

    return sum;
}

int main()
{
    std::ifstream file("2015_Street_Tree_Census_-_Tree_Data.csv");

    if (!file.is_open()) {
        std::cout << "Erro ao abrir arquivo\n";
        return 1;
    }

    std::vector<Tree> trees;
    std::unordered_map<int, Tree> tree_map;

    std::string line;
    getline(file, line); 


    // carregamento
    while (getline(file, line))
    {
        std::stringstream ss(line);

        Tree tree;
        std::string field;

        getline(ss, field, ',');
        if (field.empty()) continue;

        tree.tree_id = std::stoi(field);

        for (int i = 0; i < 8; i++)
            getline(ss, field, ',');

        getline(ss, tree.especie, ',');

        trees.push_back(tree);
        tree_map[tree.tree_id] = tree;
    }

    std::cout << "Total de registros: " << trees.size() << "\n";

    // consultas
    srand(time(NULL));

    std::vector<int> query_sizes = {1000, 10000, 50000};

    for (int QTD : query_sizes)
    {
        std::vector<int> queries;
        queries.reserve(QTD);

        for (int i = 0; i < QTD; i++) {
            queries.push_back(
                trees[rand() % trees.size()].tree_id
            );
        }

        std::cout << "\n============================\n";
        std::cout << "Consultas: " << QTD << "\n";

        long long sum1 = benchmark_vector(trees, queries);
        long long sum2 = benchmark_hash(tree_map, queries);
        
        std::cout << "Checksum Vector: " << sum1 << "\n";
        std::cout << "Checksum Hash: " << sum2 << "\n";
    }

    return 0;
}