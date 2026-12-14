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
    //wyświetlane niech zawsze będą waty z  %ftp
public:
    Bike_Block(long long time, int intensity, std::string type, int FTP): time_(time), intensity(0), type_(type), FTP_(FTP)
    {
        if (type_ == "W") {
            intensity_ = intensity;
        } else if (type_ == "%"){
            intensity_ = FTP_ * intensity / 100;
        } else {
            throw std::invalid_argument("Invalid block type");
        }
    };
    int intensity() const override {
        return intensity_;
    }; //W
    long long distance() const override;
    long long time() const override {
        return time_;
    };
    std::string name() const {
        return "Bike";
    }

private:
    long long time_;
    int intensity_;
    std::string type_;
    int FTP_;
};

class Run_Block : public Block {
    //wyświetlane niech zawsze będą bmp z możliwością %hrmax
public:
    Run_Block(long long time, int intensity, std::string type, int HR_MAX): time_(time), intensity_(0) type_(type), HR_MAX_(HR_MAX)
    {
        if (type_ == "BPM") {
            intensity_ = intensity;
        } else if (type_ == "%"){
            intensity_ = HR_MAX_ * intensity / 100;
        } else {
            throw std::invalid_argument("Invalid block type");
        }
    }
    int intensity() const override {
        return intensity_;
    }; //bpm
    long long distance() const override;
    long long time() const override {
        return time_;
    };
    std::string name() const {
        return "Run";
    }


private:
    long long time_;
    int intensity_;
    std::string type_;
    int HR_MAX_;
};

#endif //PLANER_TRENINGOW_BLOK_H