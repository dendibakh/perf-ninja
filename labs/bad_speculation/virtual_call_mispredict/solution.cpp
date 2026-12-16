#include "solution.h"

#include <random>

void generateObjects(InstanceArray& array) {
    std::default_random_engine generator(0);
    std::uniform_int_distribution<std::uint32_t> distribution(0, 2);

    array.resize(N);
    int positionA = 0, positionC = N - 1;
    for (std::size_t i = 0; i < N; i++) {
        int value = distribution(generator);
        if (value == 0) {
            array[positionA++] = std::make_unique<ClassA>();
        } else if (value == 2) {
            array[positionC--] = std::make_unique<ClassC>();
        }
    }
    for (int i = positionA; i <= positionC; i++) {
        array[i] = std::make_unique<ClassB>();
    }
}

// Invoke the `handle` method on all instances in `output`
void invoke(InstanceArray& array, std::size_t& data) {
    for (const auto& item: array) {
        item->handle(data);
    }
}

/*
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            375 us          372 us         7611

-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
bench1            153 us          138 us        20180
*/