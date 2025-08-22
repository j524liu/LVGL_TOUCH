#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <lvgl.h>
#include <Wire.h>
#include "bsp_cst816.h"

#define TP_SDA 48
#define TP_SCL 47
// #define TP_RST PA15
#define TP_IRQ 46


/*Set to your screen resolution and rotation*/
#define TFT_HOR_RES   240
#define TFT_VER_RES   320
#define TFT_ROTATION  LV_DISPLAY_ROTATION_90

/*LVGL draw into this buffer, 1/10 screen size usually works well. The size is in bytes*/
#define DRAW_BUF_SIZE (TFT_HOR_RES * TFT_VER_RES / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

/* LVGL calls it when a rendered image needs to copied to the display*/
void my_disp_flush( lv_display_t *disp, const lv_area_t *area, uint8_t * px_map)
{
  /*Call it to tell LVGL you are ready*/
  lv_display_flush_ready(disp);
}

/*use Arduinos millis() as tick source*/
static uint32_t my_tick(void)
{
  return millis();
}

lv_obj_t * scr0 = nullptr;
lv_obj_t * scr1 = nullptr;

lv_obj_t * mLabel = nullptr;

lv_obj_t * mLabel_1 = nullptr;

lv_obj_t * btn = nullptr;
lv_obj_t * btn_label = nullptr;

lv_obj_t * btn_1 = nullptr;
lv_obj_t * btn_label_1 = nullptr;

bool isPage2 = false;

/* lvgl button callback */
static void btn_event_cb(lv_event_t * event) {
  Serial.println("BTN PRESSED");
  if(isPage2)
  {
    isPage2 = false;
    lv_scr_load(scr0);
  }
  else
  {
    isPage2 = true;
    lv_scr_load(scr1);
  }
}

static void scr_event_cb(lv_event_t * event)
{
  uint8_t dir = lv_indev_get_gesture_dir(lv_indev_active());
  Serial.println(dir);
  if(LV_DIR_TOP == dir)
  {
    isPage2 = true;
    // lv_scr_load(scr1);
    lv_scr_load_anim(scr1, LV_SCR_LOAD_ANIM_MOVE_LEFT, 1000, 0, false);
  }
}

void init_scr0()
{
  scr0 = lv_obj_create(nullptr);

  lv_obj_add_event_cb(scr0, scr_event_cb, LV_EVENT_GESTURE, nullptr);

  mLabel = lv_label_create(scr0);
  lv_obj_align(mLabel, LV_ALIGN_CENTER, 0, 0);
  lv_label_set_text(mLabel, "Hello World!");

  btn = lv_button_create(scr0);
  lv_obj_set_size(btn, 120, 50);
  lv_obj_align(btn, LV_ALIGN_CENTER, 0, 50);
  lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, NULL);

  btn_label = lv_label_create(btn);
  lv_label_set_text(btn_label, "BUTTON");
  lv_obj_align(btn_label, LV_ALIGN_CENTER, 0, 0);
}

void init_scr1()
{
  scr1 = lv_obj_create(nullptr);
  mLabel_1 = lv_label_create(scr1);
  lv_obj_align(mLabel_1, LV_ALIGN_CENTER, 0, 0);
  lv_label_set_text(mLabel_1, "Page 2");

  btn_1 = lv_button_create(scr1);
  lv_obj_set_size(btn_1, 120, 50);
  lv_obj_align(btn_1, LV_ALIGN_CENTER, 0, 50);
  lv_obj_add_event_cb(btn_1, btn_event_cb, LV_EVENT_CLICKED, NULL);

  btn_label_1 = lv_label_create(btn_1);
  lv_label_set_text(btn_label_1, "BUTTON");
  lv_obj_align(btn_label_1, LV_ALIGN_CENTER, 0, 0);
}

static void my_touchpad_read(lv_indev_t * indev, lv_indev_data_t* data) {
  uint16_t touchpad_x;
  uint16_t touchpad_y;
  bsp_touch_read();
  if (bsp_touch_get_coordinates(&touchpad_x, &touchpad_y)) {
    data->point.x = touchpad_x;
    data->point.y = touchpad_y;
    data->state = LV_INDEV_STATE_PRESSED;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}

void init_lvgl()
{
  lv_init();

  /*Set a tick source so that LVGL will know how much time elapsed. */
  lv_tick_set_cb(my_tick);

  lv_display_t * disp;

  /*TFT_eSPI can be enabled lv_conf.h to initialize the display in a simple way*/
  disp = lv_tft_espi_create(TFT_HOR_RES, TFT_VER_RES, draw_buf, sizeof(draw_buf));
  lv_display_set_rotation(disp, TFT_ROTATION);
  
  /*Initialize the (dummy) input device driver*/
  lv_indev_t * indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER); /*Touchpad should have POINTER type*/
  lv_indev_set_read_cb(indev, my_touchpad_read);
  lv_indev_enable(indev, true);
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  
  Wire.begin(TP_SDA, TP_SCL);
  // decode everything: single click, double click, long press, swipe up, swipe down, swipe left, swipe right
  bsp_touch_init(&Wire,TFT_ROTATION, 320, 240);

  init_lvgl();
  init_scr0();
  init_scr1();

  lv_scr_load(scr0);
}

void loop() {
  // put your main code here, to run repeatedly:
  lv_timer_handler();
  // delay(50);
}