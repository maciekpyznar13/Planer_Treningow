//
// Created by macie on 9.12.2026.
//

#include "Trening.h"
#include <stdexcept>
#include <utility>
#include <string>
#include <vector>

void Trening::add(std::unique_ptr<Block> block) {
    if (!block) {
        throw std::invalid_argument("Empty block");
    }
    trening_.push_back(std::move(block));
}
void Trening::add_interval(std::unique_ptr<Block> hard, std::unique_ptr<Block> recovery, int reps, bool last) {
    if (!hard || !recovery || reps < 1) {
        throw std::invalid_argument("Empty block or wrong reps");
    }
    for (int i = 0; i < reps - 1; ++i) {
        trening_.push_back(std::move(hard));
        trening_.push_back(std::move(recovery));
    }
    if (last == true) {
        trening_.push_back(std::move(hard));
    }
}
void Trening::remove_last() {
    if (!trening_.empty()) {
        throw std::invalid_argument("Trening is empty");
    }
    trening_.pop_back();
}
void Trening::clear_all() {
    trening_.clear();
}
long long Trening::time() const {
    long long total_time = 0;
    for (size_t i = 0; i < trening_.size(); ++i) {
        total_time += trening_[i]->time();
    }
    return total_time;
}

