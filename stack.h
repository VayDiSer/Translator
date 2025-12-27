#ifndef STACK_H
#define STACK_H

#include <vector> 

template <class T, class TContainer = std::vector<T>>
class Stack {
private:
    TContainer data;
public:
    void push(const T& value) {
        data.push_back(value);
    }

    void pop() {
        if (empty()) {
            throw "Error";
        }
        data.pop_back();
    }

    T& top() {
        return data.back();
    }

    const T& top() const {
        return data.back();
    }

    size_t size() const {
        return data.size(); 
    }

    void clear() {
        data.clear();
    }

    bool empty() const {
        return data.empty();
    }
};

#endif