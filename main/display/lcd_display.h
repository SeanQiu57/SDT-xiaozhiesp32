#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include "display.h"

#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>
#include <font_emoji.h>

#include <atomic>
#include <queue>
#include <string>

struct ThemeColors
{
    lv_color_t background;
    lv_color_t text;
    lv_color_t chat_background;
    lv_color_t user_bubble;
    lv_color_t assistant_bubble;
    lv_color_t system_bubble;
    lv_color_t system_text;
    lv_color_t border;
    lv_color_t low_battery;
};

extern ThemeColors current_theme;

class LcdDisplay : public Display
{
protected:
    esp_lcd_panel_io_handle_t panel_io_ = nullptr;
    esp_lcd_panel_handle_t panel_ = nullptr;

    lv_draw_buf_t draw_buf_;
    lv_obj_t *status_bar_ = nullptr;
    lv_obj_t *content_ = nullptr;
    lv_obj_t *container_ = nullptr;
    lv_obj_t *side_bar_ = nullptr;
    lv_obj_t *gif_overlay_ = nullptr;
    lv_obj_t *gif_player_ = nullptr;
    lv_obj_t *gif_test_ = nullptr;
    lv_obj_t *overlay_top_ = nullptr;
    lv_obj_t *gif_player_top_ = nullptr;
    // GIF情绪显示（大表情）
    lv_obj_t *gif_box_ = nullptr; // 装GIF的容器，固定200x200并居中
    lv_obj_t *gif_obj_ = nullptr; // 真正的lv_gif对象
                                  // 遮罩,用于遮蔽开始那一帧的绿色背景
    lv_obj_t *gif_cover_ = nullptr;
    bool first_frame_pending_ = false;
    lv_event_dsc_t *gif_draw_evt_dsc_ = nullptr;
    lv_timer_t *gif_cover_timeout_tmr_ = nullptr;

    lv_obj_t *textbox_ = nullptr;                // 文字框背景
    lv_obj_t *chat_message_container_ = nullptr; // 对话框容器（圆角矩形）

    // 回调
    static void GifDrawPostCb_(lv_event_t *e);
    static void GifCoverTimeoutCb_(lv_timer_t *t);

    void ShowGifCover_();
    void HideGifCover_();
    lv_timer_t *gif_timer_ = nullptr;
    int gif_index_ = -1;

    bool gif_visible_ = false;

    int current_emotion_gif_index_ = -1; // Track current emotion GIF to avoid redundant set_src

    uint64_t last_emotion_set_time_ = 0; // For rate limiting emotion changes

    // 表情切换队列系统
    std::queue<std::string> emotion_queue_;
    esp_timer_handle_t emotion_process_timer_ = nullptr;
    bool is_processing_emotion_ = false;
    uint64_t next_emotion_process_time_ = 0; // 下次可以处理表情的时间

    void ProcessEmotionQueue_();
    static void EmotionQueueTimerCb_(void *arg);

    DisplayFonts fonts_;

    void SetupUI();
    virtual bool Lock(int timeout_ms = 0) override;
    virtual void Unlock() override;

protected:
    // 添加protected构造函数
    LcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel, DisplayFonts fonts)
        : panel_io_(panel_io), panel_(panel), fonts_(fonts) {}

private:
    void CreateEmotionGifBoxIfNeeded_();
    void ShowCurrentEmotionGif_();
    void StartEmotionGifRotation_();
    void StopEmotionGifRotation_();

public:
    ~LcdDisplay();
    void HandleGifTimer_();
    virtual void SetEmotion(const char *emotion) override;
    virtual void SetIcon(const char *icon) override;
    virtual void SetListeningModeIndicator(const char *text) override;
    lv_obj_t *listening_mode_label_ = nullptr;
    void ShowTestGif(bool on);
    virtual void SetChatMessage(const char *role, const char *content) override;

    // Add theme switching function
    virtual void SetTheme(const std::string &theme_name) override;
};

// RGB LCD显示器
class RgbLcdDisplay : public LcdDisplay
{
public:
    RgbLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                  int width, int height, int offset_x, int offset_y,
                  bool mirror_x, bool mirror_y, bool swap_xy,
                  DisplayFonts fonts);
};

// MIPI LCD显示器
class MipiLcdDisplay : public LcdDisplay
{
public:
    MipiLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                   int width, int height, int offset_x, int offset_y,
                   bool mirror_x, bool mirror_y, bool swap_xy,
                   DisplayFonts fonts);
};

// // SPI LCD显示器
class SpiLcdDisplay : public LcdDisplay
{
public:
    SpiLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                  int width, int height, int offset_x, int offset_y,
                  bool mirror_x, bool mirror_y, bool swap_xy,
                  DisplayFonts fonts);
};

// QSPI LCD显示器
class QspiLcdDisplay : public LcdDisplay
{
public:
    QspiLcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                   int width, int height, int offset_x, int offset_y,
                   bool mirror_x, bool mirror_y, bool swap_xy,
                   DisplayFonts fonts);
};

// MCU8080 LCD显示器
class Mcu8080LcdDisplay : public LcdDisplay
{
public:
    Mcu8080LcdDisplay(esp_lcd_panel_io_handle_t panel_io, esp_lcd_panel_handle_t panel,
                      int width, int height, int offset_x, int offset_y,
                      bool mirror_x, bool mirror_y, bool swap_xy,
                      DisplayFonts fonts);
};
#endif // LCD_DISPLAY_H
