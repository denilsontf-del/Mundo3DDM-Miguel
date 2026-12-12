#pragma once
#include <driver/i2c_master.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "miguel_motion.h"
class MiguelDisplay;
class MiguelImu {
public:
    bool Start(i2c_master_bus_handle_t bus, MiguelDisplay* display);
private:
    i2c_master_dev_handle_t dev_ = nullptr;
    MiguelDisplay* display_ = nullptr;
    miguel_motion::Detector detector_;
    bool Write(uint8_t reg, uint8_t value);
    bool Read(uint8_t reg, uint8_t* data, size_t size);
    static void Run(void* arg);
};
