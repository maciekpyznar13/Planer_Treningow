//
// Created by macie on 9.12.2026.
//

#ifndef PLANER_TRENINGOW_BLOK_H
#define PLANER_TRENINGOW_BLOK_H

#include <string>
#include <stdexcept>
#include <vector>
#include <memory>

class Block {
public:
    virtual ~Block() = default;
    virtual int intensity() const = 0;
    virtual long long distance() const = 0;
    virtual long long time() const = 0;
    virtual std::string name() const = 0;
    virtual std::unique_ptr<Block> clone() const = 0;
    virtual int zone() const = 0;
};

class Bike_Block : public Block {
    //wyświetlane niech zawsze będą waty z  %ftp
public:
    Bike_Block(long long time, int intensity, const std::string& type, int FTP): time_(time), intensity_(0), type_(type), FTP_(FTP)
    {
        if (type_ == "W") {
            intensity_ = intensity;
        } else if (type_ == "%"){
            intensity_ = FTP_ * intensity / 100;
        } else {
            throw std::invalid_argument("Invalid block type");
        }
    };
    int intensity() const override {return intensity_;}; //W
    long long distance() const override {return 0;}; // m
    long long time() const override {return time_;}; // s
    std::string name() const override {return "Bike";}
    std::unique_ptr<Block> clone() const override {return std::make_unique<Bike_Block>(*this);}
    int zone() const override;
private:
    long long time_;
    int intensity_;
    std::string type_;
    int FTP_;
};

class Run_Block : public Block {
    //wyświetlane niech zawsze będą bmp z możliwością %hrmax
public:
    Run_Block(long long time, int intensity, const std::string& type, int HR_MAX): time_(time), intensity_(0), type_(type), HR_MAX_(HR_MAX)
    {
        if (type_ == "BPM") {
            intensity_ = intensity;
        } else if (type_ == "%"){
            intensity_ = HR_MAX_ * intensity / 100;
        } else {
            throw std::invalid_argument("Invalid block type");
        }
    }
    int intensity() const override {return intensity_;}; // bpm
    long long distance() const override {return 0;}; // m
    long long time() const override {return time_;}; // s
    std::string name() const override {return "Run";}
    std::unique_ptr<Block> clone() const override {return std::make_unique<Run_Block>(*this);}
    int zone() const override;
private:
    long long time_;
    int intensity_;
    std::string type_;
    int HR_MAX_;
};

/*class Swim_Block : public Block {
public:
    Swim_Block(int distance, int pace): distance_(distance), pace_(pace) {}

    int intensity() const override {return pace_;} // s/100m
    long long distance() const override {return distance_;} // s
    long long time() const override {return pace_ * distance_ / 100;} // m
    std::string name() const override {return "Swim";}
    std::unique_ptr<Block> clone() const override {return std::make_unique<Swim_Block>(*this);}
private:
    int distance_;
    int pace_; // s/100m
};*/

#endif //PLANER_TRENINGOW_BLOK_H