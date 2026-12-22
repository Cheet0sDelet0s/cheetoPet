#pragma once

#include <functional>
#include <initializer_list>
#include <memory>
#include <utility>
#include <vector>

namespace behavior {

enum class Status {
    Success,
    Failure,
    Running
};

class Node {
public:
    virtual ~Node() = default;
    virtual Status tick() = 0;
};

class Action : public Node {
public:
    explicit Action(std::function<Status()> action)
        : action_(std::move(action)) {}

    Status tick() override {
        return action_();
    }

private:
    std::function<Status()> action_;
};

class Sequence : public Node {
public:
    Sequence() = default;
    explicit Sequence(std::initializer_list<std::shared_ptr<Node>> children)
        : children_(children) {}

    Status tick() override {
        while (nextChild_ < children_.size()) {
            Status status = children_[nextChild_]->tick();
            if (status == Status::Running) {
                return Status::Running;
            }
            if (status == Status::Failure) {
                reset();
                return Status::Failure;
            }
            ++nextChild_;
        }

        reset();
        return Status::Success;
    }

    void addChild(const std::shared_ptr<Node>& child) {
        children_.push_back(child);
    }

private:
    std::vector<std::shared_ptr<Node>> children_;
    size_t nextChild_ = 0;

    void reset() {
        nextChild_ = 0;
    }
};

class Selector : public Node {
public:
    Selector() = default;
    explicit Selector(std::initializer_list<std::shared_ptr<Node>> children)
        : children_(children) {}

    Status tick() override {
        while (nextChild_ < children_.size()) {
            Status status = children_[nextChild_]->tick();
            if (status == Status::Running) {
                return Status::Running;
            }
            if (status == Status::Success) {
                reset();
                return Status::Success;
            }
            ++nextChild_;
        }

        reset();
        return Status::Failure;
    }

    void addChild(const std::shared_ptr<Node>& child) {
        children_.push_back(child);
    }

private:
    std::vector<std::shared_ptr<Node>> children_;
    size_t nextChild_ = 0;

    void reset() {
        nextChild_ = 0;
    }
};

class Parallel : public Node {
public:
    Parallel() = default;
    explicit Parallel(std::initializer_list<std::shared_ptr<Node>> children)
        : children_(children) {}

    Status tick() override {
        bool anySuccess = false;
        bool anyRunning = false;

        for (const auto& child : children_) {
            Status status = child->tick();
            if (status == Status::Running) {
                anyRunning = true;
            } else if (status == Status::Success) {
                anySuccess = true;
            }
        }

        if (anyRunning) {
            return Status::Running;
        }
        return anySuccess ? Status::Success : Status::Failure;
    }

    void addChild(const std::shared_ptr<Node>& child) {
        children_.push_back(child);
    }

private:
    std::vector<std::shared_ptr<Node>> children_;
};

} // namespace behavior
