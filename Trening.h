//
// Created by macie on 9.12.2026.
//

#ifndef PLANER_TRENINGOW_TRENING_H
#define PLANER_TRENINGOW_TRENING_H
#include "Block.h"
#include <vector>
#include <string>
#include <memory>
#include <fstream>


class Trening {
public:
    void add(std::unique_ptr<Block> block);
    void add_interval(const std::unique_ptr<Block>& hard, const std::unique_ptr<Block>& recovery, int reps, bool last);
    void remove_last();
    void clear_all();
    long long time() const;
    long long distance() const;
    void blocks() const;
    void save_svg(const std::string& filename) const;
private:
    std::vector<std::unique_ptr<Block>> trening_;
};


#endif //PLANER_TRENINGOW_TRENING_H