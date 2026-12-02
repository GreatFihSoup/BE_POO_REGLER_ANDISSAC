#ifndef SHT31_H
#define SHT31_H

class SHT31 {
public:
    SHT31();
    bool begin(int address = 0x44);
    bool read();
    float getTemperature();
    float getHumidity();

private:
    int _address;
    float _temperature;
    float _humidity;
};

#endif