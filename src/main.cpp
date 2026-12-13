#include "dimacs.hpp"
#include "dpll.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: sat-solver input.cnf\n";
        return 2;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open " << argv[1] << '\n';
        return 2;
    }
    try {
        const auto model = sat::solve_dpll(sat::parse_dimacs(input));
        if (!model) {
            std::cout << "s UNSATISFIABLE\n";
            return 0;
        }
        std::cout << "s SATISFIABLE\nv";
        for (std::size_t i = 0; i < model->size(); ++i) {
            const int id = static_cast<int>(i + 1);
            std::cout << ' ' << ((*model)[i] ? id : -id);
        }
        std::cout << " 0\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 2;
    }
}
