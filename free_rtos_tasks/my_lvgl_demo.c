#include "my_lvgl_demo.h"

#include "lvgl.h"

void my_lvgl_demo(void)
{
    lv_obj_t* login_window_o = lv_obj_create(lv_scr_act());
    lv_obj_set_size(login_window_o, 200, 200);


    // 加载屏幕
    // lv_scr_load_anim(login_window_o, LV_SCR_LOAD_ANIM_OVER_LEFT, 1000, 0, true);

    lv_obj_t* logup_bt = lv_btn_create(login_window_o);
    lv_obj_set_size(logup_bt, 80, 40);
    lv_obj_align(logup_bt, LV_ALIGN_TOP_MID, 0, 0);
}



