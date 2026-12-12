#include "wifi_board.h"
#include "miguel_audio.h"
#include "miguel_display.h"
#include "miguel_imu.h"
#include "application.h"
#include "button.h"
#include "mcp_server.h"
#include "config.h"

#include <driver/i2c_master.h>
#include <driver/spi_common.h>
#include <esp_err.h>
#include <esp_log.h>
#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_gc9a01.h>
#include <initializer_list>
#include <cstdint>
#include <ctime>
#include <cstdio>
#include <string>

namespace {
constexpr char TAG[] = "MiguelBoard";
}

class MiguelBoard : public WifiBoard {
private:
    Button boot_button_;
    MiguelDisplay* display_ = nullptr;
    i2c_master_bus_handle_t imu_bus_ = nullptr;
    MiguelImu imu_;

    void InitializeDisplay() {
        spi_bus_config_t bus = {};
        bus.mosi_io_num = MIGUEL_LCD_MOSI;
        bus.miso_io_num = GPIO_NUM_NC;
        bus.sclk_io_num = MIGUEL_LCD_SCLK;
        bus.quadwp_io_num = GPIO_NUM_NC;
        bus.quadhd_io_num = GPIO_NUM_NC;
        bus.max_transfer_sz = MIGUEL_LCD_WIDTH * MIGUEL_LCD_HEIGHT * sizeof(uint16_t);
        ESP_ERROR_CHECK(spi_bus_initialize(SPI3_HOST, &bus, SPI_DMA_CH_AUTO));
        esp_lcd_panel_io_spi_config_t io = {};
        io.cs_gpio_num = MIGUEL_LCD_CS;
        io.dc_gpio_num = MIGUEL_LCD_DC;
        io.spi_mode = 0;
        io.pclk_hz = 20 * 1000 * 1000;
        io.trans_queue_depth = 10;
        io.lcd_cmd_bits = 8;
        io.lcd_param_bits = 8;
        esp_lcd_panel_io_handle_t panel_io = nullptr;
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(SPI3_HOST, &io, &panel_io));
        esp_lcd_panel_dev_config_t cfg = {};
        cfg.reset_gpio_num = MIGUEL_LCD_RST;
        cfg.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR;
        cfg.bits_per_pixel = 16;
        esp_lcd_panel_handle_t panel = nullptr;
        ESP_ERROR_CHECK(esp_lcd_new_panel_gc9a01(panel_io, &cfg, &panel));
        ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
        ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
        ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel, true));
        ESP_ERROR_CHECK(esp_lcd_panel_mirror(panel, true, false));
        display_ = new MiguelDisplay(panel_io, panel, MIGUEL_LCD_WIDTH,
            MIGUEL_LCD_HEIGHT, 0, 0, true, false, false);
    }

    void ProbeImu() {
        i2c_master_bus_config_t cfg = {};
        cfg.i2c_port = I2C_NUM_0;
        cfg.sda_io_num = MIGUEL_IMU_SDA;
        cfg.scl_io_num = MIGUEL_IMU_SCL;
        cfg.clk_source = I2C_CLK_SRC_DEFAULT;
        cfg.glitch_ignore_cnt = 7;
        cfg.flags.enable_internal_pullup = true;
        esp_err_t err = i2c_new_master_bus(&cfg, &imu_bus_);
        if (err != ESP_OK) {
            ESP_LOGW(TAG, "IMU bus unavailable: %s", esp_err_to_name(err));
            return;
        }
        imu_.Start(imu_bus_, display_);
    }

    void InitializeClockTools() {
        auto& server = McpServer::GetInstance();
        server.AddTool("self.miguel.greeting.reply",
            "When the user greets you (bom dia, boa tarde, boa noite), use this tool and speak the returned greeting in Brazilian Portuguese according to the actual local time, even if the user's greeting differs. Do not show the clock. If the time is not synchronized, use a neutral greeting.",
            PropertyList(), [](const PropertyList&) -> ToolResult {
                const std::time_t epoch = std::time(nullptr);
                std::tm local{};
                if (!localtime_r(&epoch, &local) || local.tm_year < 125) {
                    return ReturnValue(std::string("Ola!"));
                }
                const char* greeting = local.tm_hour >= 6 && local.tm_hour < 12 ? "Bom dia!" :
                    local.tm_hour >= 12 && local.tm_hour < 18 ? "Boa tarde!" : "Boa noite!";
                return ReturnValue(std::string(greeting));
            });
        server.AddTool("self.miguel.clock.get_time",
            "Read the device local time without changing the screen. Use for spoken time questions (Miguelito, que horas sao? / me diga as horas). Speak the returned hour and minute naturally in Brazilian Portuguese; do not call clock.show unless the user explicitly asks to SEE the clock. If time is unavailable, explain that it has not synchronized; never invent a time.",
            PropertyList(), [](const PropertyList&) -> ToolResult {
                const std::time_t epoch = std::time(nullptr);
                std::tm local{};
                // Same local time convention as the Miguel clock renderer.
                if (!localtime_r(&epoch, &local) || local.tm_year < 125) {
                    return ReturnValue(std::string("Hora indisponivel: relogio ainda nao sincronizado."));
                }
                char result[48];
                std::snprintf(result, sizeof(result), "Hora local: %02d:%02d (formato 24 horas).",
                    local.tm_hour, local.tm_min);
                return ReturnValue(std::string(result));
            });
        server.AddTool("self.miguel.clock.show",
            "Show the current clock for ten seconds when idle. Only for an explicit request to SEE it (mostre o relogio / mostre as horas na tela). For a simple time question, use clock.get_time and answer aloud instead, without changing the screen. Does not change permanent mode. Requires valid synchronized time; return means request accepted, not necessarily displayed yet.",
            PropertyList(), [this](const PropertyList&) -> ToolResult {
                return ReturnValue(display_ && display_->RequestClock());
            });
        server.AddTool("self.miguel.clock.set_only",
            "Set permanent clock mode only on explicit user request (fique so no relogio / volte ao rosto). enabled=true keeps clock visible while idle; enabled=false restores avatar unless asleep. Conversation interrupts the clock temporarily. Mode resets after reboot.",
            PropertyList(std::vector<Property>{Property("enabled", kPropertyTypeBoolean)}),
            [this](const PropertyList& props) -> ToolResult {
                return ReturnValue(display_ && display_->SetClockOnly(props["enabled"].value<bool>()));
            });
        server.AddTool("self.miguel.sleep.set",
            "Set the avatar sleep state only if explicitly asked to sleep or wake (durma / acorde). Sleep shows the clock while idle; waking restores the avatar unless permanent clock mode is selected. Does not turn off the microphone or suspend the device.",
            PropertyList(std::vector<Property>{Property("sleeping", kPropertyTypeBoolean)}),
            [this](const PropertyList& props) -> ToolResult {
                return ReturnValue(display_ && display_->SetSleeping(props["sleeping"].value<bool>()));
            });
    }

public:
    MiguelBoard() : boot_button_(MIGUEL_BOOT_BUTTON, false, 3000) {
        InitializeDisplay();
        ProbeImu();
        InitializeClockTools();
        boot_button_.OnLongPress([this]() {
            if (!IsInWifiConfigMode() && Application::GetInstance().GetDeviceState() == kDeviceStateIdle) {
                EnterWifiConfigMode();
            }
        });
        boot_button_.OnClick([this]() {
            auto& app = Application::GetInstance();
            if (app.GetDeviceState() == kDeviceStateStarting) {
                EnterWifiConfigMode();
                return;
            }
            app.ToggleChatState();
        });
    }

    AudioCodec* GetAudioCodec() override {
        // Candidate separate I2S RX/TX wiring; no full-duplex/AEC claim.
        static MiguelAudioCodec codec(MIGUEL_MIC_RATE, MIGUEL_SPK_RATE,
            MIGUEL_SPK_BCLK, MIGUEL_SPK_WS, MIGUEL_SPK_DOUT,
            MIGUEL_MIC_SCK, MIGUEL_MIC_WS, MIGUEL_MIC_DIN);
        return &codec;
    }

    Display* GetDisplay() override { return display_; }
};

DECLARE_BOARD(MiguelBoard);
