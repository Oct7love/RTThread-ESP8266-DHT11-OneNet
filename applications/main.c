/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-13     RT-Thread    first version
 */

#include <bsp_system.h>

int main(void)
{
//    scan_wifi_debug();
//    scan_wifi();
    led_init();
    key_init();
//    oled_init();
    return 0;
}
