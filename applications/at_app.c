/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-14     13615       the first version
 */

#include <at_app.h>

#include <at.h>

#define AT_UART "uart3"
#define AT_BUFF_SIZE 2048
#define WIFI_SSID "iPhone 14 Pro"
#define WIFI_PASSWORD "12345678"
int scan_wifi(void)
{
    at_client_t client = RT_NULL;
    at_response_t resp = RT_NULL;
    rt_err_t result;
//    rt_kprintf("Starting WiFi scan...\r\n");

    /*初始化串口3的AT Client*/
    result = at_client_init(AT_UART, AT_BUFF_SIZE);//初始化客户端
    if(result != RT_EOK)
    {
        rt_kprintf("Init Error\r\n");
        return -1;
    }
//        rt_kprintf("AT Client Init Success\r\n");

    /*获取AT Client对象*/
    client = at_client_get(AT_UART);
    if(client == RT_NULL)
    {
        rt_kprintf("Client Error\r\n");
        return -1;
    }
//    rt_kprintf("Got AT Client\r\n");

    /*创建一个响应对象，用于接收ESP8266接收到的数据*/
    resp = at_create_resp(AT_BUFF_SIZE, 0, rt_tick_from_millisecond(10000));
    if(resp == RT_NULL)
    {
        rt_kprintf("Resp Error\r\n");
        return -1;
    }
//    rt_kprintf("Response Created\r\n");

    /*发送"AT+CWLAP"指令，用于扫描周围的WIFI信息*/
    rt_kprintf("Sending AT test command...\r\n");
    if (at_obj_exec_cmd(client, resp, "AT+CWLAP") != RT_EOK)  // 注意这里是 CWLAP 不是 CMLAP
    {
        rt_kprintf("Scan Error\r\n");
        return -1;
    }
//    rt_kprintf("AT Test Command Success\r\n");

//    rt_kprintf("Sending WiFi scan command...\r\n");

    /*按行获取并打印WIFI信息*/
    for(int i = 1;i <= 15;i++ )
    {
        const char *line = at_resp_get_line(resp, i);
        if(line != RT_NULL)
        {
          rt_kprintf("WiFi Data:%s\r\n",line);
        }else {break;}
    }
//    rt_kprintf("WiFi Scan Command Success\r\n");
    rt_kprintf("WiFi scan completed\r\n");

    /*  发送AT指令“AT+CWJAP="SSID","PASSWORD"”，连接到WiFi网络*/
    if(at_obj_exec_cmd(client, resp, "AT+CWJAP=\"%s\",\"%s\"",WIFI_SSID,WIFI_PASSWORD) != RT_EOK)
    {
        rt_kprintf("Failed to execute command AT+CWJAP\n");
        at_delete_resp(resp);
        return -1;
    }


    // 获取WiFi连接后的响应信息
    const char *line;
    for (int i = 1; i <= 15; i++)  // 读取最多15行
    {
        line = at_resp_get_line(resp, i);
        if (line != RT_NULL)
        {
            rt_kprintf("WiFi Connection Response: %s\r\n", line);
            if (strstr(line, "OK") != RT_NULL)  // 如果返回OK，则连接成功
            {
                rt_kprintf("Successfully connected to WiFi: %s\r\n", WIFI_SSID);
                at_delete_resp(resp);
                return 0;
            }
            if (strstr(line, "FAIL") != RT_NULL)  // 如果返回FAIL，则连接失败
            {
                rt_kprintf("Failed to connect to WiFi: %s\r\n", WIFI_SSID);
                at_delete_resp(resp);
                return -1;
            }
        }
        else
        {
            break;
        }
    }

    // 如果没有找到“OK”或“FAIL”响应
    rt_kprintf("WiFi connection status unknown.\r\n");
    at_delete_resp(resp);
//    return -1;

    return 0;

}


//int scan_wifi_debug(void)
//{
//    at_client_t client = RT_NULL;
//    at_response_t resp = RT_NULL;
//
//    rt_kprintf("=== WiFi Scan Debug ===\r\n");
//
//    client = at_client_get(AT_UART);
//    if (client == RT_NULL)
//    {
//        rt_kprintf("AT Client not found, try initializing...\r\n");
//        if (at_client_init(AT_UART, 512) != RT_EOK)
//        {
//            rt_kprintf("Init AT Client failed!\r\n");
//            return -1;
//        }
//        client = at_client_get(AT_UART);
//        if (client == RT_NULL)
//        {
//            rt_kprintf("Get AT Client failed!\r\n");
//            return -1;
//        }
//    }
//
//    // 1. 测试AT命令
//    resp = at_create_resp(128, 0, rt_tick_from_millisecond(5000));
//    if (resp == RT_NULL)
//    {
//        rt_kprintf("No response object!\r\n");
//        return -1;
//    }
//
//    rt_kprintf("Send AT...\r\n");
//    if (at_obj_exec_cmd(client, resp, "AT") == RT_EOK)
//    {
//        rt_kprintf("AT OK\r\n");
//    }
//    else
//    {
//        rt_kprintf("AT FAIL\r\n");
//        at_delete_resp(resp);
//        return -1;
//    }
//    at_delete_resp(resp);
//
//    // 2. 设置模式
//    resp = at_create_resp(128, 0, rt_tick_from_millisecond(5000));
//    if (resp == RT_NULL)
//    {
//        rt_kprintf("No response object for mode set!\r\n");
//        return -1;
//    }
//
//    rt_kprintf("Set mode...\r\n");
//    if (at_obj_exec_cmd(client, resp, "AT+CWMODE=1") == RT_EOK)
//    {
//        rt_kprintf("Set mode OK\r\n");
//    }
//    else
//    {
//        rt_kprintf("Set mode FAIL\r\n");
//        at_delete_resp(resp);
//        return -1;
//    }
//    at_delete_resp(resp);
//
//    // 3. 扫描
//    resp = at_create_resp(1048, 0, rt_tick_from_millisecond(30000)); // 30秒超时
//    if (resp == RT_NULL)
//    {
//        rt_kprintf("No response object for scan!\r\n");
//        return -1;
//    }
//
//    rt_kprintf("Scanning...\r\n");
//    if (at_obj_exec_cmd(client, resp, "AT+CWLAP") == RT_EOK)
//    {
//        rt_kprintf("Scan OK\r\n");
//        // 打印扫描结果
//        for (int i = 1; i <= 10; i++)
//        {
//            const char *line = at_resp_get_line(resp, i);
//            if (line == RT_NULL) break;
//            rt_kprintf("%s\r\n", line);
//        }
//    }
//    else
//    {
//        rt_kprintf("Scan FAIL\r\n");
//        at_delete_resp(resp);
//        return -1;
//    }
//
//    at_delete_resp(resp);
//    return 0;
//}
//MSH_CMD_EXPORT(scan_wifi_debug, Debug WiFi scan);
