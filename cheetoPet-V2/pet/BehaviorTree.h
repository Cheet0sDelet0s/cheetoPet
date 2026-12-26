#pragma once

#include <functional>
#include <utility>
#include <vector>

namespace bt {

enum Status {
    SUCCESS,
    RUNNING,
    FAILURE
};

struct Behavior {
    std::function<Status()> run;
    bool parallel;

    Behavior(std::function<Status()> run, bool parallel = false)
        : run(std::move(run)), parallel(parallel) {}
};

class Sequence {
public:
    Sequence() = default;

    template <typename... Functions>
    Sequence(Functions&&... functions) {
        (behaviors.emplace_back(Behavior(std::forward<Functions>(functions))), ...);
    }

    Status tick();

private:
    std::vector<Behavior> behaviors;
};

class Selector {
public:
    Selector() = default;

    template <typename... Sequences>
    Selector(Sequences&&... sequences) {
        (children.emplace_back(std::forward<Sequences>(sequences)), ...);
    }

    Status tick();

private:
    std::vector<Sequence> children;
};

}
