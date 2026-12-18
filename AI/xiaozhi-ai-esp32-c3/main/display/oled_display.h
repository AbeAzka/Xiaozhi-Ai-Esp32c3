#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include "lvgl_display.h"

#include <cstdint>
#include <string>
#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>

class OledDisplay : public LvglDisplay {
public:
    enum class EyeExpression : uint8_t {
        Neutral,
        Surprised,
        Listening,
        Speaking,
        Thinking,
        Happy,
        Sad
    };

private:
    struct EyeState {
        lv_obj_t* left_eye = nullptr;
        lv_obj_t* right_eye = nullptr;
        lv_timer_t* timer = nullptr;
        uint32_t blink_until_ms = 0;
        uint32_t next_blink_ms = 0;
        uint32_t surprised_until_ms = 0;
        uint32_t tick = 0;
        int16_t box_w = 128;
        int16_t box_h = 42;
        int16_t eye_w = 28;
        int16_t base_eye_h = 22;
        int16_t gap = 16;
        int8_t idle_offset_x = 0;
        int8_t idle_offset_y = 0;
        uint8_t blink_phase = 0;
        EyeExpression expr = EyeExpression::Neutral;
    };

    esp_lcd_panel_io_handle_t panel_io_ = nullptr;
    esp_lcd_panel_handle_t panel_ = nullptr;

    lv_obj_t* top_bar_ = nullptr;
    lv_obj_t* status_bar_ = nullptr;
    lv_obj_t* content_ = nullptr;
    lv_obj_t* content_left_ = nullptr;
    lv_obj_t* content_right_ = nullptr;
    lv_obj_t* container_ = nullptr;
    lv_obj_t* side_bar_ = nullptr;
    lv_obj_t* chat_message_label_ = nullptr;

    EyeState eye_state_;
    std::string wifi_text_;
    bool wifi_config_mode_ = false;
    bool wifi_connecting_mode_ = false;

    virtual bool Lock(int timeout_ms = 0) override;
    virtual void Unlock() override;

    void SetupUI_128x64();
    void SetupUI_128x32();
    void ApplyAllowedTextState();

    void CreateEyesWidget(lv_obj_t* parent, int box_w, int box_h, int eye_w, int base_eye_h, int gap);
    void RenderEyes(uint32_t now_ms);
    void DestroyEyesWidget();

    static EyeExpression MapEmotionToExpression(const char* emotion);
    static void EyeTimerCallback(lv_timer_t* timer);

public:
    OledDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel, int width,
                int height, bool mirror_x, bool mirror_y);
    ~OledDisplay();

    virtual void SetChatMessage(const char* role, const char* content) override;
    virtual void SetStatus(const char* status) override;
    virtual void SetEmotion(const char* emotion) override;
    virtual void SetTheme(Theme* theme) override;
};

#endif  // OLED_DISPLAY_H
