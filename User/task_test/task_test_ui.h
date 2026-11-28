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