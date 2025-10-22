# OneNet连接问题修复总结

## 🔴 核心问题
**OneNet初始化时机太早！** ESP8266还没连上WiFi就尝试MQTT连接，导致TCP连接超时。

## ✅ 已修复的问题

### 1. OneNet鉴权配置
- **修改前**: AUTH为空字符串 `""`
- **修改后**: AUTH使用设备密钥 `"YkIwZHV3Rlk0Y25ZejFoNlV2Y3c2Zmh1bDZuZ1BsYkE="`

修改的文件：
- `.config` (第398行)
- `rtconfig.h` (第209行)

### 2. OneNet初始化时机 ⭐ **关键修复**
- **修改前**: 系统启动时立即初始化OneNet (WiFi还未连接)
- **修改后**: 延迟15秒后初始化OneNet (确保WiFi已连接)

修改的文件：
- `applications/sensor_app.c`

新增功能：
```c
/* OneNet初始化线程 - 等待WiFi连接成功后初始化 */
static void onenet_init_thread_entry(void *parameter)
{
    rt_kprintf("等待WiFi连接...\n");
    rt_thread_delay(rt_tick_from_millisecond(15000)); //等待15秒
    rt_kprintf("开始初始化OneNet MQTT连接...\n");
    onenet_mqtt_init();
}
```

### 3. 新增调试工具

#### 文件: `applications/onenet_debug.c`
提供以下命令：
- `onenet_info_print` - 查看OneNet配置信息
- `onenet_reinit` - 重新初始化OneNet连接

#### 文件: `applications/network_test.c` ⭐ **重要诊断工具**
提供以下命令：
- `test_at` - 测试ESP8266 AT指令响应
- `ping_onenet` - Ping OneNet服务器
- `test_tcp_onenet` - 测试TCP连接到OneNet
- `net_diag` - 完整网络诊断

## 📝 操作步骤

### 步骤1: 重新编译项目
在RT-Thread Studio中：
```
Project → Build All (Ctrl+B)
```

### 步骤2: 下载程序到开发板
点击 `Download` 按钮

### 步骤3: 观察串口日志
启动后应该看到：
```
等待WiFi连接...
[I/at.clnt] AT cli uart3 initialize success
... (15秒后) ...
开始初始化OneNet MQTT连接...
[I/mqtt] MQTT server connect success
OneNet MQTT初始化成功！
```

### 步骤4: 如果还是失败，执行诊断
在串口终端输入：
```bash
net_diag
```

这会完整测试：
1. AT指令是否正常
2. WiFi是否已连接
3. 能否Ping通OneNet服务器
4. 能否建立TCP连接

## 🎯 预期效果

### 正常情况下的日志：
```
[I/sal.skt] Socket Abstraction Layer initialize success.
[I/at.clnt] AT cli uart3 initialize success
等待WiFi连接...
[D/onenet.mqtt] Enter mqtt_connect_callback
(15秒等待)
开始初始化OneNet MQTT连接...
[I/mqtt] MQTT server connect success
[D/onenet.mqtt] Enter mqtt_online_callback
OneNet MQTT初始化成功！
Temperature: 26, Humidity: 60
```

### OneNet平台显示：
- 设备状态：**在线** ✅
- 数据流：CurrentTemperature、RelativeHumidity 实时更新

## 🔍 故障排查

### 如果还是显示离线：

1. **执行完整诊断**
```bash
net_diag
```

2. **检查WiFi连接**
```bash
test_at
```
如果看到 `[×] WiFi未连接`，说明WiFi配置有问题。

3. **测试网络连通性**
```bash
ping_onenet
```
如果无法Ping通，可能是：
- 路由器限制外网访问
- OneNet服务器变更（不太可能）

4. **测试TCP连接**
```bash
test_tcp_onenet
```
如果TCP连接失败，说明网络层面有问题。

5. **查看OneNet配置**
```bash
onenet_info_print
```
确认设备ID、产品ID、密钥是否正确。

### 如果15秒不够：

修改 `sensor_app.c` 第111行的延时：
```c
rt_thread_delay(rt_tick_from_millisecond(20000)); //改为20秒
```

## 📊 配置信息

当前OneNet配置：
- **设备ID**: RTThread
- **产品ID**: W1HP6VzQwt
- **设备密钥**: YkIwZHV3Rlk0Y25ZejFoNlV2Y3c2Zmh1bDZuZ1BsYkE=
- **MQTT服务器**: tcp://183.230.40.96:1883
- **WiFi SSID**: iPhone 14 Pro
- **WiFi密码**: 12345678

## ⚠️ 注意事项

1. **设备密钥保密**：不要将设备密钥上传到公开仓库
2. **WiFi信号**：确保ESP8266在WiFi信号覆盖范围内
3. **电源稳定**：ESP8266工作时电流较大，确保供电稳定
4. **串口波特率**：确认串口工具设置为115200

## 📚 参考文档

- OneNet平台文档: https://open.iot.10086.cn/doc/v5/develop/index.html
- RT-Thread文档: https://www.rt-thread.org/document/site/
- ESP8266 AT指令集: https://docs.espressif.com/projects/esp-at/en/latest/

---

## 🚀 快速测试

编译下载后，依次执行：
```bash
# 1. 查看配置
onenet_info_print

# 2. 完整诊断
net_diag

# 3. 如果诊断通过但还是离线，重新初始化
onenet_reinit
```

祝你成功连接OneNet！💪

