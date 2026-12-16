//
// Created by macie on 9.12.2026.
//

#include "Trening.h"
#include "Block.h"
#include <iostream>
#include <stdexcept>
#include <utility>
#include <string>
#include <vector>
#include <memory>
#include "ZoneColors.h"

void Trening::add(std::unique_ptr<Block> block) {
    if (!block) {
        throw std::invalid_argument("Empty block");
    }
    trening_.push_back(std::move(block));
}
void Trening::add_interval(const std::unique_ptr<Block>& hard, const std::unique_ptr<Block>& recovery, int reps, bool last) {
    if (!hard || !recovery || reps < 1) {
        throw std::invalid_argument("Empty block or wrong reps");
    }
    for (int i = 0; i < reps - 1; ++i) {
        trening_.push_back(hard->clone());
        trening_.push_back(recovery->clone());
    }
    trening_.push_back(hard->clone());
    if (last == true) {
        trening_.push_back(recovery->clone());
    }
}
void Trening::remove_last() {
    if (trening_.empty()) {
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
long long Trening::distance() const {
    long long total_distance = 0;
    for (size_t i = 0; i < trening_.size(); ++i) {
        total_distance += trening_[i]->time();
    }
    return total_distance;
}
void Trening::blocks() const
{
    for (auto& i : trening_)
    {
        std::cout << i;
    }
}
void Trening::save_svg(const std::string& filename) const {
    if (trening_.empty()) {
        std::invalid_argument("Trening is empty");
    }

    // Parametry skali i rozmiaru wykresu (możesz dowolnie dostroić)
    constexpr double px_per_second = 0.2;   // 600 s (10 min) = 120 px szerokości
    constexpr double min_width     = 4.0;   // minimalna szerokość krótkiego bloku
    constexpr double px_per_zone   = 35.0;  // wysokość jednej strefy w pikselach
    constexpr int    max_zones     = 7;     // maks. liczba stref (np. 7 dla roweru)
    constexpr double padding_top   = 20.0;  // mały margines u góry
    constexpr double padding_bot   = 20.0;  // mały margines na dole

    const double plot_height  = max_zones * px_per_zone;
    const double canvas_height = plot_height + padding_top + padding_bot;
    const double base_y        = padding_top + plot_height; // linia bazowa na dole wykresu

    // Najpierw liczymy całkowitą szerokość SVG
    double total_width = 0.0;
    for (const auto& block : trening_) {
        const double w = std::max(min_width, static_cast<double>(block->time()) * px_per_second);
        total_width += w;
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Nie udało się otworzyć pliku do zapisu: " << filename << '\n';
        return;
    }

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        << "width=\"" << total_width << "\" "
        << "height=\"" << canvas_height << "\" "
        << "viewBox=\"0 0 " << total_width << " " << canvas_height << "\">\n";

    // Delikatne tło pod wykresem
    out << "  <rect x=\"0\" y=\"0\" width=\"" << total_width << "\" height=\"" << canvas_height
        << "\" fill=\"#121212\" />\n";

    double current_x = 0.0;
    for (const auto& block : trening_) {
        const double width  = std::max(min_width, static_cast<double>(block->time()) * px_per_second);
        const int    zone   = block->zone();
        const double height = std::max(0, zone) * px_per_zone;
        const double y      = base_y - height;
        const std::string color = zone_color(zone);

        out << "  <rect "
            << "x=\"" << current_x << "\" "
            << "y=\"" << y << "\" "
            << "width=\"" << width << "\" "
            << "height=\"" << height << "\" "
            << "fill=\"" << color << "\" "
            << "stroke=\"#121212\" stroke-width=\"1\" />\n";

        current_x += width;
    }

    out << "</svg>\n";
}


