/* ============================================================
 * 文件名   : task_test_ui.c
 * 说明     : 由 LVGL 可视化设计器生成（基于 APP/LVGL_DEMO/LVGL_Demo.h）
 * 版式     : 竖屏 320×480
 * ============================================================ */

/* 单独用头文件时打开下一行：#include "task_test_ui.h" */
#include "theme.h"
#include "LVGL_DEMO/LVGL_Demo.h"
#include "lvgl/lvgl.h"

#include <stdio.h>                      /* 绑定形参转文字用 snprintf */

/* ---------------- 控件句柄（render 里更新这些） ---------------- */
static lv_obj_t *s_page = NULL;

/* ====================== Screen1 ====================== */
static lv_obj_t *w1 = NULL;   /* chart1 (图表)  ← render 里更新 */
static lv_chart_series_t *s_ser_w1[2] = {0};
static lv_obj_t *w2 = NULL;   /* label2 (文字)  ← render 里更新 */

/* ---------------- 建页 ---------------- */
static void build_0(void)
{
    s_page = ui_page_new();                        /* 建整屏 */
    #if LV_USE_CHART
    w1 = ui_chart_new(s_page, 20, 24, 280, 130, 1000);
    lv_chart_set_point_count(w1, 64);
    lv_chart_set_div_line_count(w1, 4, 6);
    s_ser_w1[0] = lv_chart_get_series_next(w1, NULL);
    lv_chart_set_series_color(w1, s_ser_w1[0], lv_color_hex(0x1E88E5));
    s_ser_w1[1] = lv_chart_add_series(w1, lv_color_hex(0x43A047), LV_CHART_AXIS_PRIMARY_Y);
    #endif
    w2 = ui_label_at(s_page, UI_C_TEXT, "TEXT", 120, 272, UI_FONT_NORMAL);
}

/* ================= 图表数据入口（任务里只调这两个） ================= */
/**
 * @brief  往 chart1 推一个点（0~1000）
 * @param  ser  第几根线，0..1
 * @note   虚线那几根每推一个点会补一个空点，看上去是断开的
 */
void task_test_ui_chart1_push(uint8_t ser, int32_t v)
{
    if((w1 == NULL) || (ser >= 2) || (s_ser_w1[ser] == NULL))
    {
        return;
    }

    lv_chart_set_next_value(w1, s_ser_w1[ser], (lv_coord_t)v);

    if((ser == 1))
    {   /* 这根线设的是虚线：补一个空点把线断开一格 */
        lv_chart_set_next_value(w1, s_ser_w1[ser], LV_CHART_POINT_NONE);
    }
}

/**
 * @brief  整帧替换：把一个数组一次塞进 chart1
 * @note   例如：task_test_ui_chart1_set(buf, 64);   buf 是 int32_t 数组
 */
void task_test_ui_chart1_set(const int32_t *buf, uint16_t cnt)
{
    uint16_t i;

    if((w1 == NULL) || (s_ser_w1[0] == NULL) || (buf == NULL))
    {
        return;
    }

    for(i = 0; i < cnt; i++)
    {
        lv_chart_set_next_value(w1, s_ser_w1[0], (lv_coord_t)buf[i]);
    }
}

void task_test_ui_render(int32_t mic)
{
    if(s_page == NULL)                      /* 首次进来：建页 */
    {
        build_0();
    }

    if(lv_scr_act() != s_page)              /* 切回本页：load 上去 */
    {
        lv_scr_load(s_page);
    }

    char buf[24];

    snprintf(buf, sizeof(buf), "%d", (int)(mic));
    ui_label_set(w2, buf);

    /* TODO: 在这里用上面的句柄更新数据，例如
     *       ui_label_set(w2, buf);
     */
}

void task_test_ui_destroy(void)
{
    if(s_page != NULL)
    {
        lv_obj_del(s_page);
        s_page = NULL;
    }

    w1 = NULL;
    w2 = NULL;
    s_ser_w1[0] = NULL;
}

/* ============ task_test_ui.h（要单独头文件：把下面整段复制出去，
 *              删掉首尾的 #if 0 / #endif 两行即可） ============ */
#if 0
/* ============================================================
 * 文件名   : task_test_ui.h
 * 说明     : 由 LVGL 可视化设计器生成（基于 APP/LVGL_DEMO/LVGL_Demo.h）
 * 屏幕     : 竖屏 320×480
 * 修改方式 : 重新在设计器里改，别手改这个文件
 * ============================================================ */

#ifndef __TASK_TEST_UI_H
#define __TASK_TEST_UI_H

#include <stdint.h>

/* 这个界面用到的控件宏（lv_conf.h 里要打开） */
/*   LV_USE_CHART = 1 */

/**
 * @brief  渲染页面（首次调用会建页，之后只 load + 更新数据）
 * @param  mic  绑定给控件的实时数据（int32_t）
 */
void task_test_ui_render(int32_t mic);

/**
 * @brief  销毁所有页面，把对象还给 LVGL 堆（关页时调用）
 */
void task_test_ui_destroy(void);

/* ---- 图表 chart1（0~1000）的数据入口 ---- */
/* 推一个点：ser = 第几根线 0..1，例如 task_test_ui_chart1_push(0, 100); */
void task_test_ui_chart1_push(uint8_t ser, int32_t v);
/* 整帧替换：把一个 int32_t 数组塞进去，例如 task_test_ui_chart1_set(buf, 64); */
void task_test_ui_chart1_set(const int32_t *buf, uint16_t cnt);

#endif
#endif  /* task_test_ui.h end */
