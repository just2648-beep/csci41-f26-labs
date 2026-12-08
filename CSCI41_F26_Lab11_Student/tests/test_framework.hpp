#ifndef GRAPH_TEST_FRAMEWORK_HPP
#define GRAPH_TEST_FRAMEWORK_HPP

#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct TestCase {
    std::string name;
    std::function<void()> func;
};

inline void fail(const std::string& message) {
    throw std::runtime_error(message);
}

inline void expectTrue(bool condition, const std::string& message) {
    if (!condition) {
        fail(message);
    }
}

inline void expectFalse(bool condition, const std::string& message) {
    if (condition) {
        fail(message);
    }
}

inline void expectEq(int actual, int expected, const std::string& message) {
    if (actual != expected) {
        std::ostringstream out;
        out << message << " expected " << expected << " but got " << actual;
        fail(out.str());
    }
}

#endif
