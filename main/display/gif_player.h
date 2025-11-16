#ifndef EMOTION_GIF_H_
#define EMOTION_GIF_H_

#include "lvgl.h"
#include "E:/xiaozhi-esp32-main/xiaozhi-esp32-main/managed_components/lvgl__lvgl/src/libs/gif/lv_gif.h"
#include "esp_log.h"

// Extern text_bg image
extern const lv_image_dsc_t text_bg;

// ================= Version helpers =================
#if LVGL_VERSION_MAJOR >= 9
#define LV_ACT_SCR lv_screen_active()
#else
#define LV_ACT_SCR lv_scr_act()
#endif

// ================= Theme colors (optional) =================
// Dark theme
#define DARK_BACKGROUND_COLOR lv_color_hex(0x121212)
#define DARK_TEXT_COLOR lv_color_white()
#define DARK_CHAT_BACKGROUND_COLOR lv_color_hex(0x1E1E1E)
#define DARK_USER_BUBBLE_COLOR lv_color_hex(0x1A6C37)
#define DARK_ASSISTANT_BUBBLE_COLOR lv_color_hex(0x333333)
#define DARK_SYSTEM_BUBBLE_COLOR lv_color_hex(0x2A2A2A)
#define DARK_SYSTEM_TEXT_COLOR lv_color_hex(0xAAAAAA)
#define DARK_BORDER_COLOR lv_color_hex(0x333333)
#define DARK_LOW_BATTERY_COLOR lv_color_hex(0xFF0000)

// Light theme
#define LIGHT_BACKGROUND_COLOR lv_color_white()
#define LIGHT_TEXT_COLOR lv_color_black()
#define LIGHT_CHAT_BACKGROUND_COLOR lv_color_hex(0xE0E0E0)
#define LIGHT_USER_BUBBLE_COLOR lv_color_hex(0x95EC69)
#define LIGHT_ASSISTANT_BUBBLE_COLOR lv_color_white()
#define LIGHT_SYSTEM_BUBBLE_COLOR lv_color_hex(0xE0E0E0)
#define LIGHT_SYSTEM_TEXT_COLOR lv_color_hex(0x666666)
#define LIGHT_BORDER_COLOR lv_color_hex(0xE0E0E0)
#define LIGHT_LOW_BATTERY_COLOR lv_color_black()

// ================= Module config =================
#ifndef EMO_GIF_LOG_TAG
#define EMO_GIF_LOG_TAG "EmotionGif"
#endif

#ifndef EMO_GIF_BOX_W
#define EMO_GIF_BOX_W 200
#endif
#ifndef EMO_GIF_BOX_H
#define EMO_GIF_BOX_H 200
#endif

#ifndef EMO_GIF_ROTATION_MS
#define EMO_GIF_ROTATION_MS 2500
#endif

// Enable extra deep diagnostics
#ifndef EMO_GIF_DEEP_DIAG
#define EMO_GIF_DEEP_DIAG 1
#endif

// ================= Context =================
typedef struct EmotionGifCtx
{
    // External
    lv_obj_t *parent;                // content container (not null)
    const lv_image_dsc_t **gif_list; // array of GIF resources
    int gif_count;                   // number of items in gif_list

    // Internals created/owned by module
    lv_obj_t *gif_box;  // container for the GIF (floating)
    lv_obj_t *gif_obj;  // lv_gif object
    lv_obj_t *text_box; // text background image

    lv_timer_t *gif_timer; // rotation timer

    int gif_index; // current index

    // Optional: override log tag per instance
    const char *tag;
} EmotionGifCtx;

// ================= Utilities =================
static inline void EmoGif_DumpGifHdr(const char *tag, const lv_image_dsc_t *d)
{
    if (!d)
        return;
    ESP_LOGI(tag ? tag : EMO_GIF_LOG_TAG,
             "GIF hdr: cf=%d w=%d h=%d data=%p size=%u",
             (int)d->header.cf, (int)d->header.w, (int)d->header.h,
             d->data, (unsigned)d->data_size);
}

static inline const char *EmoGif_Tag(const EmotionGifCtx *ctx)
{
    return ctx && ctx->tag ? ctx->tag : EMO_GIF_LOG_TAG;
}

#if EMO_GIF_DEEP_DIAG
static inline void EmoGif_LogFlags(const char *tag, const char *name, lv_obj_t *o)
{
    if (!o)
    {
        ESP_LOGW(tag, "%s=null", name);
        return;
    }
    ESP_LOGI(tag,
             "%s=%p flags: HIDDEN=%d FLOATING=%d IGN_LAYOUT=%d ADV_HIT=%d SCROLLABLE=%d visible=%d opa(0)=%d",
             name, (void *)o,
             (int)lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN),
             (int)lv_obj_has_flag(o, LV_OBJ_FLAG_FLOATING),
             (int)lv_obj_has_flag(o, LV_OBJ_FLAG_IGNORE_LAYOUT),
             (int)lv_obj_has_flag(o, LV_OBJ_FLAG_ADV_HITTEST),
             (int)lv_obj_has_flag(o, LV_OBJ_FLAG_SCROLLABLE),
             (int)lv_obj_is_visible(o),
             (int)lv_obj_get_style_bg_opa(o, 0));
    ESP_LOGI(tag, "%s pos(%d,%d) size(%d,%d) parent=%p",
             name,
             (int)lv_obj_get_x(o), (int)lv_obj_get_y(o),
             (int)lv_obj_get_width(o), (int)lv_obj_get_height(o),
             (void *)lv_obj_get_parent(o));
}
#endif

// ================= Forward decl of callbacks =================
static void EmoGif_TimerCb(lv_timer_t *t);

// ================= Public API =================
static inline void EmoGif_Init(EmotionGifCtx *ctx,
                               lv_obj_t *parent,
                               const lv_image_dsc_t **gif_list,
                               int gif_count,
                               const char *tag_optional)
{
    if (!ctx)
        return;
    // Clean up previous objects if re-initializing
    if (ctx->gif_timer || ctx->gif_box || ctx->gif_obj || ctx->text_box)
    {
        ESP_LOGW(tag_optional ? tag_optional : EMO_GIF_LOG_TAG, "Re-init detected, cleaning previous objects");
        // Stop timers and events
        if (ctx->gif_timer)
        {
            lv_timer_del(ctx->gif_timer);
            ctx->gif_timer = NULL;
        }
        // Deleting box will delete children (gif_obj and text_box)
        if (ctx->gif_box)
        {
            lv_obj_del(ctx->gif_box);
        }
    }

    *ctx = (EmotionGifCtx){0};
    ctx->parent = parent;
    ctx->gif_list = (const lv_image_dsc_t **)gif_list;
    ctx->gif_count = gif_count;
    ctx->gif_index = 0;
    ctx->tag = tag_optional;

    ESP_LOGI(EmoGif_Tag(ctx), "Init: parent=%p gif_count=%d", (void *)parent, gif_count);
}

static inline void EmoGif_CreateIfNeeded(EmotionGifCtx *ctx)
{
    if (!ctx || !ctx->parent)
        return;
    const char *TAG = EmoGif_Tag(ctx);

    if (!ctx->gif_box)
    {
        ctx->gif_box = lv_obj_create(ctx->parent);
        ESP_LOGI(TAG, "gif_box created: %p (parent=%p)", (void *)ctx->gif_box, (void *)ctx->parent);
        // Detach from parent flex/layout immediately to avoid 0x0 size overrides
        lv_obj_add_flag(ctx->gif_box, LV_OBJ_FLAG_FLOATING);
        lv_obj_add_flag(ctx->gif_box, LV_OBJ_FLAG_IGNORE_LAYOUT);
        lv_obj_set_size(ctx->gif_box, EMO_GIF_BOX_W, EMO_GIF_BOX_H);
        lv_obj_center(ctx->gif_box);

        // style
        lv_obj_set_style_bg_opa(ctx->gif_box, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(ctx->gif_box, 0, 0);
        lv_obj_set_style_pad_all(ctx->gif_box, 0, 0);
    }

    if (!ctx->gif_obj)
    {
        ctx->gif_obj = lv_gif_create(ctx->gif_box);
        ESP_LOGI(TAG, "gif_obj created: %p (parent=%p)", (void *)ctx->gif_obj, (void *)ctx->gif_box);

        // ✅ 不设置 size/scale，让 GIF 以固有尺寸 (200x200) 显示
        lv_obj_center(ctx->gif_obj);

        lv_obj_add_flag(ctx->gif_obj, LV_OBJ_FLAG_FLOATING);
        lv_obj_set_style_bg_opa(ctx->gif_obj, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(ctx->gif_obj, 0, 0);
    }
    if (!ctx->text_box)
    {
        // ctx->text_box = lv_img_create(ctx->gif_box);
        // lv_img_set_src(ctx->text_box, &text_bg);
        // lv_obj_set_size(ctx->text_box, LV_PCT(100), 32); // 宽度 100%，高度 32
        // lv_obj_align(ctx->text_box, LV_ALIGN_BOTTOM_MID, 0, 0);
        // lv_obj_add_flag(ctx->text_box, LV_OBJ_FLAG_FLOATING);
        // lv_obj_add_flag(ctx->text_box, LV_OBJ_FLAG_HIDDEN); // Initially hidden
        // lv_obj_set_style_img_opa(ctx->text_box, 255, 0);    // 图像不透明
        // ESP_LOGI(TAG, "text_box created: %p (parent=%p)", (void *)ctx->text_box, (void *)ctx->gif_box);
    }

#if EMO_GIF_DEEP_DIAG
    EmoGif_LogFlags(TAG, "gif_box", ctx->gif_box);
    EmoGif_LogFlags(TAG, "gif_obj", ctx->gif_obj);
    EmoGif_LogFlags(TAG, "text_box", ctx->text_box);
#endif
}

static inline void EmoGif_ShowTextBox(EmotionGifCtx *ctx)
{
    if (!ctx || !ctx->text_box)
        return;
    const char *TAG = EmoGif_Tag(ctx);
    ESP_LOGI(TAG, "Show text box: %p", (void *)ctx->text_box);
    lv_obj_clear_flag(ctx->text_box, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(ctx->text_box);
}

static inline void EmoGif_HideTextBox(EmotionGifCtx *ctx)
{
    if (!ctx || !ctx->text_box)
        return;
    const char *TAG = EmoGif_Tag(ctx);
    ESP_LOGI(TAG, "Hide text box: %p", (void *)ctx->text_box);
    lv_obj_add_flag(ctx->text_box, LV_OBJ_FLAG_HIDDEN);
}

static inline void EmoGif_ShowCurrent(EmotionGifCtx *ctx)
{
    if (!ctx || !ctx->gif_obj || !ctx->gif_list || ctx->gif_count <= 0)
        return;
    const char *TAG = EmoGif_Tag(ctx);

    if (ctx->gif_index < 0 || ctx->gif_index >= ctx->gif_count)
        ctx->gif_index = 0;
    const lv_image_dsc_t *src = ctx->gif_list[ctx->gif_index];
    EmoGif_DumpGifHdr(TAG, src);

    lv_gif_set_src(ctx->gif_obj, src);
    lv_gif_set_loop_count(ctx->gif_obj, 0); // loop forever, rotation by timer
    lv_obj_center(ctx->gif_obj);

    lv_obj_clear_flag(ctx->gif_obj, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(ctx->gif_obj);
    // lv_refr_now(NULL);

    ESP_LOGI(TAG, "Show GIF[%d]=%p box=%p pos=(%d,%d) size=(%d,%d) hidden=%d visible=%d",
             ctx->gif_index, (void *)src, (void *)ctx->gif_box,
             (int)lv_obj_get_x(ctx->gif_obj), (int)lv_obj_get_y(ctx->gif_obj),
             (int)lv_obj_get_width(ctx->gif_obj), (int)lv_obj_get_height(ctx->gif_obj),
             (int)lv_obj_has_flag(ctx->gif_obj, LV_OBJ_FLAG_HIDDEN),
             (int)lv_obj_is_visible(ctx->gif_obj));
}

static void EmoGif_HandleTimer(EmotionGifCtx *ctx)
{
    if (!ctx || !ctx->gif_obj || !ctx->gif_list || ctx->gif_count <= 0)
        return;
    const char *TAG = EmoGif_Tag(ctx);

    ctx->gif_index = (ctx->gif_index + 1) % ctx->gif_count;
    const lv_image_dsc_t *src = ctx->gif_list[ctx->gif_index];
    ESP_LOGI(TAG, "Timer: switch to GIF[%d] obj=%p", ctx->gif_index, (void *)ctx->gif_obj);
    EmoGif_DumpGifHdr(TAG, src);

    // Directly set new GIF source and restart
    lv_gif_set_src(ctx->gif_obj, src);
    lv_gif_set_loop_count(ctx->gif_obj, 0);
    lv_gif_restart(ctx->gif_obj);
}

static void EmoGif_TimerCb(lv_timer_t *t)
{
    EmotionGifCtx *ctx = (EmotionGifCtx *)lv_timer_get_user_data(t);
    if (ctx)
        EmoGif_HandleTimer(ctx);
}

static inline void EmoGif_StartRotation(EmotionGifCtx *ctx)
{
    if (!ctx)
        return;
    EmoGif_CreateIfNeeded(ctx);

    const char *TAG = EmoGif_Tag(ctx);
    if (!ctx->gif_obj)
    {
        ESP_LOGE(TAG, "StartRotation: gif_obj is null, abort");
        return;
    }
    if (ctx->gif_index < 0)
        ctx->gif_index = 0;

    if (ctx->gif_list && ctx->gif_count > 0)
    {
        lv_gif_set_src(ctx->gif_obj, ctx->gif_list[ctx->gif_index]);
        lv_gif_set_loop_count(ctx->gif_obj, 0);
    }

    if (!ctx->gif_timer)
    {
        ctx->gif_timer = lv_timer_create(EmoGif_TimerCb, EMO_GIF_ROTATION_MS, ctx);
        ESP_LOGI(TAG, "Start GIF rotation (timer-driven), count=%d", ctx->gif_count);
    }

#if EMO_GIF_DEEP_DIAG
    EmoGif_LogFlags(TAG, "gif_box(at-start)", ctx->gif_box);
    EmoGif_LogFlags(TAG, "gif_obj(at-start)", ctx->gif_obj);
    EmoGif_LogFlags(TAG, "text_box(at-start)", ctx->text_box);
#endif
}

static inline void EmoGif_StopRotation(EmotionGifCtx *ctx)
{
    if (!ctx)
        return;
    const char *TAG = EmoGif_Tag(ctx);

    if (ctx->gif_timer)
    {
        lv_timer_del(ctx->gif_timer);
        ctx->gif_timer = NULL;
    }
    if (ctx->gif_obj)
    {
        lv_obj_add_flag(ctx->gif_obj, LV_OBJ_FLAG_HIDDEN);
    }

    ESP_LOGI(TAG, "Stop GIF rotation");
}

// ================= Example usage (caller owns list) =================
//
// // 1) Prepare your list somewhere in a .cpp:
// extern const lv_image_dsc_t greeting, happy, like, loving,
//                              piece, sad, shy, sleep,
//                              support, weird, idol;
// static const lv_image_dsc_t *kGifList[] = {
//     &greeting, &happy, &like, &loving, &piece,
//     &sad, &shy, &sleep, &support, &weird, &idol,
// };
// static const int kGifCount = sizeof(kGifList)/sizeof(kGifList[0]);
//
// // 2) In your class/file:
// EmotionGifCtx gifctx;
// EmoGif_Init(&gifctx, content_obj, (const lv_image_dsc_t**)kGifList, kGifCount, "LcdGIF");
// EmoGif_StartRotation(&gifctx);
// // To show current immediately:
// EmoGif_ShowCurrent(&gifctx);
// // To show text box:
// EmoGif_ShowTextBox(&gifctx);
// // To hide text box:
// EmoGif_HideTextBox(&gifctx);
// // To stop:
// EmoGif_StopRotation(&gifctx);

#endif // EMOTION_GIF_H_
