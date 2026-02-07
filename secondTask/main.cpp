#include <future>
#include <iterator>
#include <numeric>
#include <functional>

import Libio;

template<typename Iterator, typename Func>
void for_each(Iterator first, Iterator last, Func &&f, const unsigned min_per_task) {
    if (first == last) {
        throw std::runtime_error("Begin and end iterators cannot be the same");
    }
    auto distance = std::distance(first, last);
    if (distance <= static_cast<decltype(distance)>(min_per_task)) {
        for (auto it = first; it != last; ++it) {
            std::invoke(f, *it);
        }
        return;
    }

    Iterator mid = first;
    std::advance(mid, distance / 2);

    auto exec_task = std::async(std::launch::async,
                                [first, mid, &f, min_per_task]() {
                                    for_each(first, mid, f, min_per_task);
                                });

    for_each(mid, last, f, min_per_task);
    exec_task.get();
}

int main() {
    auto data = libio::concurrency::create_vector<int>(1000);
    auto begin = data.begin();
    auto end = data.end();
    std::iota(begin, end, 6);

    auto available_threads = std::thread::hardware_concurrency();

    for_each(begin, end, [](int x) {
        libio::output::println(x); //no guarantee that output will be on the another line
    }, available_threads);
}