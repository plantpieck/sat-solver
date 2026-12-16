#include "dimacs.hpp"
#include "tseitin.hpp"
#include "dpll.hpp"
#include <charconv>
#include <fstream>
#include <iostream>
#include <string_view>

constexpr const char* usage =
    "Usage: sat-solver (input.cnf | --expr FORMULA) [--algorithm dpll] [--timeout-ms N]\n";

struct Options {
    const char* path = nullptr;
    std::optional<std::string_view> expression;
    std::optional<int> timeout_ms;
};

Options parse_options(int argc, char** argv) {
    Options options;
    bool algorithm_seen = false;
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg(argv[i]);
        if (arg == "--expr") {
            if (options.expression || options.path || ++i == argc)
                throw std::invalid_argument(usage);
            options.expression = argv[i];
        } else if (arg == "--algorithm") {
            if (algorithm_seen || ++i == argc || std::string_view(argv[i]) != "dpll")
                throw std::invalid_argument("expected --algorithm dpll once");
            algorithm_seen = true;
        } else if (arg == "--timeout-ms") {
            if (options.timeout_ms || ++i == argc)
                throw std::invalid_argument("expected one timeout in milliseconds");
            const std::string_view token(argv[i]);
            unsigned value = 0;
            const auto end = token.data() + token.size();
            const auto parsed = std::from_chars(token.data(), end, value);
            if (parsed.ec != std::errc{} || parsed.ptr != end ||
                value > static_cast<unsigned>(std::numeric_limits<int>::max()))
                throw std::invalid_argument("invalid timeout in milliseconds");
            options.timeout_ms = static_cast<int>(value);
        } else if (arg.substr(0, 2) == "--" || options.path || options.expression) {
            throw std::invalid_argument(usage);
        } else {
            options.path = argv[i];
        }
    }
    if (!options.path && !options.expression) throw std::invalid_argument(usage);
    return options;
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << usage;
        return 0;
    }
    try {
        const auto options = parse_options(argc, argv);
        std::optional<sat::TseitinEncoding> encoding;
        std::optional<sat::Formula> dimacs;
        if (options.expression) {
            encoding = sat::encode_tseitin(sat::parse_expression(*options.expression));
        } else {
            std::ifstream input(options.path);
            if (!input) throw std::runtime_error(std::string("Cannot open ") + options.path);
            dimacs = sat::parse_dimacs(input);
        }
        const auto& formula = encoding ? encoding->cnf : *dimacs;
        sat::Deadline deadline;
        if (options.timeout_ms)
            deadline = sat::SearchClock::now() + std::chrono::milliseconds(*options.timeout_ms);
        const auto model = sat::solve_dpll(formula, deadline);
        if (!model) {
            std::cout << "s UNSATISFIABLE\n";
            return 0;
        }
        std::cout << "s SATISFIABLE\nv";
        if (encoding) {
            for (const auto& [name, value] : encoding->project(*model))
                std::cout << ' ' << name << '=' << (value ? "true" : "false");
            std::cout << '\n';
            return 0;
        }
        for (std::size_t i = 0; i < model->size(); ++i) {
            const int id = static_cast<int>(i + 1);
            std::cout << ' ' << ((*model)[i] ? id : -id);
        }
        std::cout << " 0\n";
    } catch (const sat::SearchTimeout&) {
        std::cout << "s UNKNOWN\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 2;
    }
}
