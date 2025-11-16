# 表情 GIF 资源映射表

本文档详细说明了小智 ESP32 项目中表情 GIF 资源的索引编号和业务逻辑映射关系。

## 📋 GIF 资源索引表 (kGifList)

位置：`main/display/lcd_display.cc`

| 索引 | 变量名 | 文件名 | 描述 |
|------|--------|--------|------|
| 0 | greeting | greeting.c | 问候/打招呼 |
| 1 | happy | happy.c | 开心 |
| 2 | like | like.c | 喜欢/点赞 |
| 3 | loving | loving.c | 爱心/喜爱 |
| 4 | piece | piece.c | 和平/胜利 |
| 5 | sad | sad.c | 伤心 |
| 6 | shy | shy.c | 害羞 |
| 7 | sleep_gif | sleep.c | 睡觉 |
| 8 | support | support.c | 支持/加油 |
| 9 | weird | weird.c | 奇怪/困惑 |
| 10 | idol | idol.c | 偶像/中性 |
| 11 | connecting | connecting.c | 连接中 |
| 12 | loading | loading.c | 加载中 |
| 13 | listening | listening.c | 聆听中 |
| 14 | thinking | thinking.c | 思考中 |
| 15 | relaxed | relaxed.c | 放松/悠闲 |
| 16 | angry | angry.c | 生气 |
| 17 | astonished | astonished.c | 震惊/惊讶 |
| 18 | broken | broken.c | 崩溃/破碎 |
| 19 | embarrassed | embarrassed.c | 尴尬 |
| 20 | good | good.c | 很好/棒 |
| 21 | grieved | grieved.c | 悲伤/哀悼 |
| 22 | happy2 | happy2.c | 开心2 |
| 23 | impressed | impressed.c | 印象深刻 |
| 24 | loving2 | loving2.c | 爱心2 |
| 25 | loving3 | loving3.c | 爱心3 |
| 26 | sad2 | sad2.c | 伤心2 |
| 27 | support2 | support2.c | 支持2 |
| 28 | thankful | thankful.c | 感谢 |
| 29 | tired | tired.c | 疲惫 |
| 30 | touched | touched.c | 感动 |
| 31 | winking | winking.c | 眨眼/俏皮 |

**总计：32 个表情 GIF 资源**

---

## 🎭 情绪到 GIF 的映射关系 (emotion_mappings)

位置：`main/display/lcd_display.cc` - `SetEmotion()` 函数

系统支持字符串形式的情绪名称，每个情绪可以映射到一个或多个 GIF 索引（多个时随机选择）。

| 情绪名称 | GIF 索引 | 对应资源 | 说明 |
|----------|----------|----------|------|
| **neutral** | 10 | idol | 中性/默认表情 |
| **happy** | 1, 22, 20 | happy, happy2, good | 开心表情组（随机） |
| **laughing** | 1, 3, 9 | happy, loving, weird | 大笑表情组 |
| **funny** | 6, 9, 2 | shy, weird, like | 有趣/搞笑 |
| **sad** | 5, 26 | sad, sad2 | 伤心表情组 |
| **angry** | 16 | angry | 生气 |
| **crying** | 5, 21 | sad, grieved | 哭泣/悲伤 |
| **loving** | 3, 24, 25 | loving, loving2, loving3 | 爱心表情组 |
| **embarrassed** | 19 | embarrassed | 尴尬 |
| **surprised** | 17 | astonished | 惊讶 |
| **shocked** | 17, 4 | astonished, piece | 震惊 |
| **thinking** | 14 | thinking | 思考中 |
| **winking** | 31 | winking | 眨眼/调皮 |
| **cool** | 8, 4 | support, piece | 酷/厉害 |
| **relaxed** | 15 | relaxed | 放松 |
| **delicious** | 2, 1, 20 | like, happy, good | 美味/好吃 |
| **kissy** | 3, 24 | loving, loving2 | 亲亲 |
| **confident** | 8, 10, 23 | support, idol, impressed | 自信 |
| **sleepy** | 7, 29 | sleep_gif, tired | 困/疲惫 |
| **silly** | 3, 9 | loving, weird | 傻傻的 |
| **confused** | 2, 9 | like, weird | 困惑 |
| **connecting** | 11 | connecting | 连接中（系统状态） |
| **loading** | 12 | loading | 加载中（系统状态） |
| **listening** | 13 | listening | 聆听中（系统状态） |
| **broken** | 18 | broken | 崩溃 |
| **grieved** | 21 | grieved | 悲伤/哀悼 |
| **impressed** | 23 | impressed | 印象深刻 |
| **support** | 8, 27 | support, support2 | 支持/加油 |
| **thankful** | 28 | thankful | 感谢 |
| **tired** | 29 | tired | 疲惫 |
| **touched** | 30 | touched | 感动 |

**总计：31 个情绪映射**

---

## 📝 使用说明

### 代码调用方式

```cpp
// 在代码中设置表情
display->SetEmotion("happy");      // 显示开心表情
display->SetEmotion("thinking");   // 显示思考表情
display->SetEmotion("listening");  // 显示聆听表情
```

### 特性说明

1. **随机选择**：当一个情绪映射到多个 GIF 时，系统会随机选择一个显示，增加表现力
2. **无限循环**：表情 GIF 默认无限循环播放
3. **队列系统**：支持表情切换队列，平滑切换不同表情
4. **频率限制**：内置频率限制机制，避免表情切换过快

### 添加新表情的步骤

1. 生成新的 `.c` 文件并放入 `main/assets/emotion_gif/` 目录
2. 在 `emotion_gif_assets.h` 中添加 `extern` 声明
3. 在 `main/CMakeLists.txt` 中添加源文件路径
4. 在 `lcd_display.cc` 的 `kGifList[]` 数组中添加资源指针
5. 在 `emotion_mappings` 中添加情绪名称到索引的映射

---

## 🔧 相关文件

- **资源定义**：`main/assets/emotion_gif/emotion_gif_assets.h`
- **资源文件**：`main/assets/emotion_gif/*.c`
- **构建配置**：`main/CMakeLists.txt`
- **业务逻辑**：`main/display/lcd_display.cc`
- **显示接口**：`main/display/lcd_display.h`

---

## 📊 统计信息

- GIF 资源总数：**32 个**
- 情绪映射总数：**31 个**
- 支持多 GIF 的情绪：**18 个**
- 单 GIF 的情绪：**13 个**
- 最后更新：2025-11-05

---

## 💡 最佳实践

1. **系统状态表情**：`connecting`, `loading`, `listening`, `thinking` 用于显示系统工作状态
2. **交互反馈**：使用 `happy`, `support`, `thankful` 等正面情绪给用户正向反馈
3. **情感表达**：根据对话内容选择合适的表情，增强人机交互体验
4. **默认表情**：在不确定时使用 `neutral` 作为默认表情

---

*此文档由 GitHub Copilot 自动生成并维护*
