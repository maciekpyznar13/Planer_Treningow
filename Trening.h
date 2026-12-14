//
// Created by macie on 9.12.2026.
//

#ifndef PLANER_TRENINGOW_TRENING_H
#define PLANER_TRENINGOW_TRENING_H
#include "Block.h"
#include <vector>
#include <string>
#include <memory>


class Trening {
public:
    void add(std::unique_ptr<Block> block);
    void add_interval(std::unique_ptr<Block> hard, std::unique_ptr<Block> recovery, int reps, bool last);
    void remove_last();
    void clear_all();
    void blocks() const;

    long long time() const;

private:
    std::vector<std::unique_ptr<Block>> trening_;
};


#endif //PLANER_TRENINGOW_TRENING_H