#include <iostream>
#include <future>

import Libio;

std::future<std::vector<int>> async_sort(const std::vector<int> &input) {
    return std::async(std::launch::async, [input]() -> std::vector<int> {
        std::vector<int> vec_copy = input;
        const size_t elem_count = vec_copy.size();

        for (size_t i = 0; i + 1 < elem_count; ++i) {
            size_t min_idx = 0;
            //task block
            {
                std::future<size_t> minimum_future = std::async(std::launch::async, [&vec_copy, i, elem_count]() {
                    size_t mi = i;
                    for (size_t k = i + 1; k < elem_count; ++k) {
                        if (vec_copy[k] < vec_copy[mi]) {
                            mi = k;
                        }
                    }
                    return mi;
                });
                min_idx = minimum_future.get();
            }
            if (min_idx != i) {
                std::swap(vec_copy[i], vec_copy[min_idx]);
            }
        }
        return vec_copy;
    });
}

int main() {
    std::vector<int> data = {13543, 654534, 354667, 2545754, 342456, 85787, 96765};

    try {
        auto sort_task = async_sort(data);
        std::vector<int> sorted = sort_task.get();

        libio::output::print("Sorted vector: ");
        libio::output::line_array_output(sorted);
    } catch (const std::exception &e) {
        throw std::runtime_error("An exception occurred during async task: " + std::string(e.what()));
    }

    return 0;
}
