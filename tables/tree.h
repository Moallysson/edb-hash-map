#pragma once
#include <iostream>

struct Tree {
    int tree_id;
    int block_id;
    std::string status;
    std::string health;
    std::string especie;      
    std::string especieLatin; 
    std::string borough;
    double latitude;
    double longitude;
};