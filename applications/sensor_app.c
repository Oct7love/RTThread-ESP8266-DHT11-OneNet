/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-16     13615       the first version
 */
#include <sensor_app.h>
#include <rtthread.h>
#include <rtdevice.h>
#include "sensor.h"
#include "sensor_dallas_dht11.h"
#include "bsp_system.h"
#include "onenet.h"
/* Modify this pin according to the actual wiring situation */
#define DHT11_DATA_PIN    GET_PIN(A, 7)

static void read_temp_entry(void *parameter)
{
    rt_device_t dev = RT_NULL;              //设备句柄，初始化为空
    struct rt_sensor_data sensor_data;      //传感器数据的结构体
    rt_size_t res;                          //读取结果返回值
    rt_uint8_t get_data_freq = 1;           /* 设置数据读取频率为 1Hz */

    /* 查找已注册的 DHT11 设备 */
    dev = rt_device_find("temp_dht");
    if (dev == RT_NULL)
    {
        rt_kprintf("Device not found!\n");
        return;                             //查找失败，线程直接退出
    }

    /* 以读写模式打开设备 */
    if (rt_device_open(dev, RT_DEVICE_FLAG_RDWR) != RT_EOK)//打开设备 准备进行IO口操作
    {
        rt_kprintf("Open device failed!\n");
        return;
    }

    /* 设置 DHT11 的数据输出速率为 1Hz */
    //设备控制函数--rt_device_control()
    //RT_SENSOR_CTRL_SET_ODR--设置输出数据速率
    //参数(void *)(&get_data_freq)--指向get_data_freq的指针，
    rt_device_control(dev, RT_SENSOR_CTRL_SET_ODR, (void *)(&get_data_freq));

    /* 进入循环，读取并输出传感器数据 */
    while (1)
    {
        /* 从传感器读取温湿度数据 */
        //1.设备句柄 2.设备偏移量（对于传感器通常为0）
        //3.&sensor_data数据存储缓存区 4.读取数据个数
        res = rt_device_read(dev, 0, &sensor_data, 1);

        if (res != 1)//检查设备读取是否成功，res=1则成功 表示成功读取一个数据
        {
            rt_kprintf("Read data failed! result is %d\n", res);
            rt_device_close(dev);
            return;
        }
        else
        {
            //数据解析
            //DHT11的数据格式 32位整数，低16位是温度 高16位是湿度
            //sensor_data.data.temp & 0xffff取低16位数据
            //(sensor_data.data.temp & 0xffff0000) >> 16 取高16位得到湿度
            if (sensor_data.data.temp >= 0)
            {
                uint8_t temp = (sensor_data.data.temp & 0xffff);           // 提取温度数据
                uint8_t humi = (sensor_data.data.temp & 0xffff0000) >> 16; // 提取湿度数据
                rt_kprintf("Temperature: %d, Humidity: %d\n", temp, humi);
                onenet_mqtt_upload_digit("CurrentTemperature", temp);
                onenet_mqtt_upload_digit("RelativeHumidity", humi);
            }
        }

        rt_thread_delay(1000); // 延迟 1 秒
    }
}

/* 传感器示例启动函数 */
//static--限制函数只在当前文件中可见
//static int dht11_read_temp_sample(void)
//{
//    rt_thread_t dht11_thread;
//
//    /* 创建温湿度数据读取线程 */
//    dht11_thread = rt_thread_create("dht_tem",
//                                     read_temp_entry,
//                                     RT_NULL,
//                                     2048,
//                                     RT_THREAD_PRIORITY_MAX / 2,
//                                     20);
//    if (dht11_thread != RT_NULL)
//    {
//        rt_thread_startup(dht11_thread);
//    }
//
//    return RT_EOK;
//}
//INIT_APP_EXPORT(dht11_read_temp_sample);

/* DHT11 硬件初始化和设备注册函数 */
/* OneNet初始化线程 - 等待WiFi连接成功后初始化 */
static void onenet_init_thread_entry(void *parameter)
{
    rt_kprintf("等待WiFi连接...\n");
    
    /* 等待15秒让ESP8266完成WiFi连接 */
    rt_thread_delay(rt_tick_from_millisecond(15000)); //增加到15秒，确保WiFi连接完成
    
    rt_kprintf("开始初始化OneNet MQTT连接...\n");
    if(onenet_mqtt_init() == 0)
    {
        rt_kprintf("OneNet MQTT初始化成功！\n");
    }
    else
    {
        rt_kprintf("OneNet MQTT初始化失败！请检查网络连接\n");
    }
}

static int rt_hw_dht11_port(void)
{
    struct rt_sensor_config cfg;                    //DHT11硬件端口初始化函数
    cfg.intf.user_data = (void *)DHT11_DATA_PIN;    //传感器接口配置
    rt_hw_dht11_init("dht", &cfg);                  //初始化dht11并注册设备

    /* 创建OneNet初始化线程 - 延迟启动 */
    rt_thread_t onenet_thread = rt_thread_create("onenet_init",
                                                  onenet_init_thread_entry,
                                                  RT_NULL,
                                                  2048,
                                                  RT_THREAD_PRIORITY_MAX / 2 - 1,
                                                  20);
    if (onenet_thread != RT_NULL)
    {
        rt_thread_startup(onenet_thread);
    }

    /* 创建温湿度数据读取线程 */
    rt_thread_t dht11_thread = rt_thread_create("dht_tem",
                                                 read_temp_entry,
                                                 RT_NULL,
                                                 2048,
                                                 RT_THREAD_PRIORITY_MAX / 2,
                                                 20);
    if (dht11_thread != RT_NULL)
    {
        rt_thread_startup(dht11_thread);
    }
//    struct rt_object_information *info;             //对象信息指针，用于获取设备链表信息
//    struct rt_list_node *node;                      //链表节点指针，用于遍历设备链表
//    struct rt_device *dev;                          //设备指针，指向遍历到的每个设备
//
//    /* 获取设备对象的信息 */
//    info = rt_object_get_information(RT_Object_Class_Device);
//
//    if (info == RT_NULL)
//    {
//        rt_kprintf("No device information available.\n");
//        return 0;
//    }
//
//    /* 遍历设备链表 */
//    for (node = info->object_list.next; node != &(info->object_list); node = node->next)
//    {
//        dev = rt_list_entry(node, struct rt_device, parent.list);
//        rt_kprintf("Device Name: %s\n", dev->parent.name);
//    }
//
//    return RT_EOK;
}
INIT_COMPONENT_EXPORT(rt_hw_dht11_port);//系统启动前自动调用该函数，在main执行前注册设备


