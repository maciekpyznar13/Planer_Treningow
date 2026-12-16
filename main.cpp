#include <iostream>
#include <vector>
#include <string>
#include "Block.h"
#include "Trening.h"
#include "ZoneColors.h"
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    std::unique_ptr<Block> block1 = std::make_unique<Bike_Block>(60 * 5, 75, "%", 256);
    std::unique_ptr<Block> block2 = std::make_unique<Bike_Block>(10 * 10, 100, "%", 256);
    std::unique_ptr<Block> block3 = std::make_unique<Bike_Block>(5 * 60, 50, "%", 256);

    Trening trening1;
    trening1.add(block1->clone());
    trening1.add_interval(block2, block3, 3, false);
    trening1.add(std::move(block1));
    trening1.save_svg("trening.svg");

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}