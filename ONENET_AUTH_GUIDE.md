# OneNet MQTT 鉴权信息获取指南

## 当前问题
MQTT连接错误：`MQTT_BAD_USERNAME_OR_PASSWORD (错误码4)`

说明OneNet服务器拒绝了您的鉴权信息。

---

## 如何获取正确的鉴权信息

### 方法1: 旧版OneNet平台

#### 步骤1: 登录平台
访问：https://open.iot.10086.cn

#### 步骤2: 进入产品详情
1. 点击 `产品管理`
2. 找到产品ID: `W1HP6VzQwt`
3. 点击进入产品详情

#### 步骤3: 查看设备信息
1. 点击 `设备列表`
2. 找到设备: `RTThread`
3. 查看以下信息：
   - **设备ID**: _________
   - **产品ID**: _________
   - **鉴权信息/设备密钥**: _________
   - **Master-Key/产品密钥**: _________

#### 步骤4: 确认MQTT接入协议
在产品详情中，确认：
- 接入协议: `MQTT`
- 鉴权方式: `密钥` 或 `Token`

---

### 方法2: 新版OneNet Studio平台

#### 步骤1: 登录平台
访问：https://studio.iot.10086.cn

#### 步骤2: 进入项目
1. 找到对应的项目
2. 进入 `设备管理`

#### 步骤3: 查看设备凭证
1. 找到设备 `RTThread`
2. 点击 `查看凭证` 或 `设备详情`
3. 记录：
   - **ProductID (产品ID)**
   - **DeviceName (设备名称)**
   - **DeviceKey (设备密钥)**
   - **ProductSecret (产品密钥)**

---

## OneNet MQTT 不同接入方式

### 方式1: 设备级密钥（推荐）

**连接参数**:
- ClientID: `设备名称`
- Username: `产品ID`
- Password: `设备密钥`

**示例**:
```c
ClientID: "RTThread"
Username: "W1HP6VzQwt"
Password: "YkIwZHV3Rlk0Y25ZejFoNlV2Y3c2Zmh1bDZuZ1BsYkE="
```

### 方式2: 产品级密钥

**连接参数**:
- ClientID: `设备名称`
- Username: `产品ID`
- Password: `产品密钥`

### 方式3: Token认证（MQTT物联网套件）

**连接参数**:
- ClientID: `设备名称`
- Username: `产品ID`
- Password: `Token字符串`

Token格式示例：
```
version=2018-10-31&res=products%2FW1HP6VzQwt%2Fdevices%2FRTThread&et=1795179871&method=md5&sign=xxxxx
```

---

## 如何判断使用哪种方式？

### 检查点1: 密钥长度
- **设备密钥**: 通常是Base64编码，如 `YkIwZHV3Rlk0Y25ZejFoNlV2Y3c2Zmh1bDZuZ1BsYkE=`
- **产品密钥**: 较短的字符串
- **Token**: 很长的URL编码字符串，包含`version=`、`res=`等参数

### 检查点2: OneNet平台类型
- **旧版平台**: 通常使用设备密钥或产品密钥
- **新版Studio**: 可能需要Token认证

---

## 常见问题排查

### Q1: 密钥是否过期？
某些OneNet产品的密钥有有效期，检查密钥是否仍然有效。

### Q2: 设备是否被禁用？
在OneNet平台检查设备状态是否为"在线"或"离线"，而非"禁用"或"删除"。

### Q3: 产品协议是否为MQTT？
确认产品接入协议选择的是`MQTT`，而不是`HTTP`或其他协议。

### Q4: 设备是否已注册？
如果使用自动注册功能，确保设备已在平台上注册成功。

---

## 测试建议

### 步骤1: 使用MQTTX工具测试
下载MQTTX客户端（https://mqttx.app），使用相同的参数测试连接：

```
服务器: mqtt.heclouds.com
端口: 1883
ClientID: RTThread
Username: W1HP6VzQwt
Password: (你的设备密钥)
```

如果MQTTX可以连接，说明参数正确；否则说明OneNet平台配置有误。

### 步骤2: 查看OneNet平台日志
在OneNet平台的设备详情中，通常有"连接日志"或"操作日志"，查看连接失败的详细原因。

---

## 需要提供的信息

请从OneNet平台获取以下信息并告诉我：

1. **OneNet平台类型**: 旧版 还是 Studio？
2. **产品ID**: _________
3. **设备名称**: _________
4. **设备密钥**: _________ (注意保密)
5. **产品密钥（如果有）**: _________
6. **鉴权方式**: 密钥认证 还是 Token认证？
7. **设备状态**: 在线/离线/禁用/其他

---

## 快速验证命令

编译下载后，在串口终端执行：

```bash
# 查看当前配置
onenet_info_print

# 如果修改了配置，重新初始化
onenet_reinit
```

---

**获取以上信息后，我将帮你修改正确的鉴权配置！**

