//
// Created by macie on 9.12.2026.
//

#ifndef PLANER_TRENINGOW_BLOK_H
#define PLANER_TRENINGOW_BLOK_H

#include <string>
#include <stdexcept>
#include <vector>

class Block {
public:
    virtual ~Block() = default;
    virtual int intensity() const = 0;
    virtual long long distance() const = 0;
    virtual long long time() const = 0;
    virtual std::string name() const = 0;
};

class Bike_Block : public Block {
    //wyświetlane niech zawsze będą waty z możliwością podawania stref lub %ftp
public:
    Bike_Block(long long time, int intensity, std::string type, int FTP): time_(time), type_(type), FTP_(FTP)
    {
        if (type_ == "W")
        {
            intensity_ = intensity;
        } else if (type_ == "%"){
            intensity_ = FTP_ * intensity / 100;
        } else
        {
            throw std::invalid_argument("Invalid block type");
        }
    };
    int intensity() const override;
    long long distance() const override;
    long long time() const override {
        return time_;
    };
    virtual std::string name() const override {
        return "Bike"
    }

private:
    long long time_;
    int intensity_;
    std::string type_;
    int FTP_;
};

#endif //PLANER_TRENINGOW_BLOK_H