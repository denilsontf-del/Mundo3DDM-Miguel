#include "miguel_imu.h"
#include "miguel_display.h"
#include "config.h"
#include <esp_log.h>
#include <esp_timer.h>
#include <initializer_list>

namespace {
constexpr char TAG[] = "MiguelIMU";
int16_t Signed16(const uint8_t* p) {
    return static_cast<int16_t>((uint16_t(p[0]) << 8) | p[1]);
}
float Axis(const float* v, int axis) {
    return axis > 0 ? v[axis-1] : -v[-axis-1];
}
}

bool MiguelImu::Write(uint8_t reg, uint8_t value) {
    const uint8_t data[] = {reg,value};
    return i2c_master_transmit(dev_,data,sizeof(data),30) == ESP_OK;
}
bool MiguelImu::Read(uint8_t reg, uint8_t* data, size_t size) {
    return i2c_master_transmit_receive(dev_,&reg,1,data,size,30) == ESP_OK;
}

bool MiguelImu::Start(i2c_master_bus_handle_t bus, MiguelDisplay* display) {
    display_ = display;
    for (uint16_t address : {uint16_t(0x68),uint16_t(0x69)}) {
        if (i2c_master_probe(bus,address,30) != ESP_OK) continue;
        i2c_device_config_t cfg{};
        cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        cfg.device_address = address;
        cfg.scl_speed_hz = 100000;
        if (i2c_master_bus_add_device(bus,&cfg,&dev_) != ESP_OK) continue;
        uint8_t identity = 0;
        if (Read(0x75,&identity,1) && identity == 0x68 &&
            Write(0x6B,0x01)) {
            vTaskDelay(pdMS_TO_TICKS(100));
            // 50 Hz sample rate, low pass filter, +/- 4g and +/- 500 deg/s.
            if (Write(0x1A,0x03) && Write(0x19,19) &&
                Write(0x1B,0x08) && Write(0x1C,0x08) &&
                xTaskCreate(Run,"miguel_imu",4096,this,3,nullptr)==pdPASS) {
                ESP_LOGI(TAG,"MPU6050 verified; experimental orientation map enabled");
                return true;
            }
        }
        i2c_master_bus_rm_device(dev_);
        dev_ = nullptr;
    }
    ESP_LOGW(TAG,"MPU6050 unavailable; avatar remains usable without motion");
    return false;
}

void MiguelImu::Run(void* arg) {
    auto* self = static_cast<MiguelImu*>(arg);
    vTaskDelay(pdMS_TO_TICKS(1200));
    unsigned failed = 0;
    for (;;) {
        uint8_t raw[14];
        if (self->Read(0x3B,raw,sizeof(raw))) {
            failed = 0;
            float a[] = {Signed16(raw)/8192.f,Signed16(raw+2)/8192.f,Signed16(raw+4)/8192.f};
            float g[] = {Signed16(raw+8)/65.5f,Signed16(raw+10)/65.5f,Signed16(raw+12)/65.5f};
            const miguel_motion::Sample s{
                Axis(a,MIGUEL_IMU_SIDE_AXIS),Axis(a,MIGUEL_IMU_UP_AXIS),Axis(a,MIGUEL_IMU_FACE_AXIS),
                Axis(g,MIGUEL_IMU_SIDE_AXIS),Axis(g,MIGUEL_IMU_UP_AXIS),Axis(g,MIGUEL_IMU_FACE_AXIS)};
            const auto event = self->detector_.Update(s,uint32_t(esp_timer_get_time()/1000));
            if (event != miguel_motion::Event::None &&
                !self->display_->ApplyMotion(event)) self->detector_ = {};
        } else {
            self->detector_.MissingSample();
            if (++failed == 50) ESP_LOGW(TAG,"IMU read failures; gestures paused");
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
