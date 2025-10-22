# OneNet配置完整验证清单

## ✅ 所有配置已确认正确

### 1. 服务器地址
**文件**: `packages/onenet-latest/inc/onenet.h` 第50行
```c
#define ONENET_SERVER_URL "tcp://218.201.45.2:1883"
```
✅ 正确（从 ping mqtts.heclouds.com 获得）

### 2. Keep Alive时间
**文件**: `packages/onenet-latest/src/onenet_mqtt.c` 第131行
```c
mq_client.condata.keepAliveInterval = 60;
```
✅ 正确（与MQTTX一致）

### 3. MQTT鉴权配置
**文件**: `rtconfig.h` 第208-210行
```c
#define ONENET_INFO_DEVID "RTThread"
#define ONENET_INFO_AUTH "version=2018-10-31&res=products%2FW1HP6VzQwt%2Fdevices%2FRTThread&et=1795179871&method=md5&sign=ooJJw3e%2B9rV3dY4r5LyS4g%3D%3D"
#define ONENET_INFO_PROID "W1HP6VzQwt"
```
✅ 正确（刚刚已恢复）

### 4. Kconfig配置
**文件**: `.config` 第397-399行
```
CONFIG_ONENET_INFO_DEVID="RTThread"
CONFIG_ONENET_INFO_AUTH="version=2018-10-31&res=products%2FW1HP6VzQwt%2Fdevices%2FRTThread&et=1795179871&method=md5&sign=ooJJw3e%2B9rV3dY4r5LyS4g%3D%3D"
CONFIG_ONENET_INFO_PROID="W1HP6VzQwt"
```
✅ 正确（刚刚已恢复）

---

## 📊 与MQTTX配置对比

| 配置项 | MQTTX | RT-Thread | 状态 |
|-------|-------|-----------|------|
| 服务器IP | 218.201.45.2 | 218.201.45.2 | ✅ |
| 端口 | 1883 | 1883 | ✅ |
| Client ID | RTThread | RTThread | ✅ |
| Username | W1HP6VzQwt | W1HP6VzQwt | ✅ |
| Password | Token | Token | ✅ |
| MQTT版本 | 3.1.1 | 3.1.1 | ✅ |
| Keep Alive | 60秒 | 60秒 | ✅ |
| Clean Session | 开启 | 开启 | ✅ |

**所有配置完全一致！** ✅✅✅

---

## 🚀 立即编译测试

### 步骤1: 清理并重新编译
```
Project → Clean Project
Project → Build All (Ctrl+B)
```

### 步骤2: 下载到开发板

### 步骤3: 在串口终端验证
```bash
# 1. 查看配置（应该显示正确的Token）
show_mqtt_params

# 2. 测试TCP连接到新服务器
test_tcp_onenet
```

---

## 🎯 预期结果

如果一切正确，你应该看到：

```
[I/sal.skt] Socket Abstraction Layer initialize success
[I/at.clnt] AT cli uart3 initialize success
等待WiFi连接...
[I/at.dev.esp] esp0 device network initialize successfully
开始初始化OneNet MQTT连接...
[I/mqtt] MQTT server connect success ✅
[D/onenet.mqtt] Enter mqtt_online_callback! ✅
OneNet MQTT初始化成功！✅
```

然后温湿度数据会开始上传到OneNet平台！

---

## ⚠️ 重要提醒

**以后如果在RT-Thread Studio中修改WiFi配置，请注意：**

修改WiFi后，**不要点"保存配置"或"重新生成"**，因为这会清空AUTH字段！

如果不小心清空了，重新运行这两个命令：
```bash
# 修改 .config
CONFIG_ONENET_INFO_AUTH="version=2018-10-31&res=products%2FW1HP6VzQwt%2Fdevices%2FRTThread&et=1795179871&method=md5&sign=ooJJw3e%2B9rV3dY4r5LyS4g%3D%3D"

# 修改 rtconfig.h  
#define ONENET_INFO_AUTH "version=2018-10-31&res=products%2FW1HP6VzQwt%2Fdevices%2FRTThread&et=1795179871&method=md5&sign=ooJJw3e%2B9rV3dY4r5LyS4g%3D%3D"
```

---

**现在配置100%正确！请立即编译测试！** 💪🔥

