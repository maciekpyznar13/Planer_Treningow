//
// Created by macie on 9.12.2026.
//

#include "Block.h"

int Bike_Block::zone() const {
    if (intensity_ <= 59 * FTP_ / 100 ) {return 1;}
    if (intensity_ <= 75 * FTP_ / 100 ) {return 2;}
    if (intensity_ <= 89 * FTP_ / 100 ) {return 3;}
    if (intensity_ <= 104 * FTP_ / 100 ) {return 4;}
    if (intensity_ <= 119 * FTP_ / 100 ) {return 5;}
    if (intensity_ <= 150 * FTP_ / 100 ) {return 6;}
    return 7;
}

int Run_Block::zone() const {
    if (intensity_ <= 59 * HR_MAX_ / 100 ) {return 1;}
    if (intensity_ <= 69 * HR_MAX_ / 100 ) {return 2;}
    if (intensity_ <= 79 * HR_MAX_ / 100 ) {return 3;}
    if (intensity_ <= 89 * HR_MAX_ / 100 ) {return 4;}
    {return 5;}
}
