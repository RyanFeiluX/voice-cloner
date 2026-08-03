# VoiceCloner

**基于云端 API 的桌面声音克隆客户端，支持 Qwen (DashScope) 和 Coze 平台。**

[English](README_en.md) | 中文版

## 功能特性

- 上传音频样本（建议 10–60 秒），通过云端平台创建 AI 克隆声音
- 支持视频文件导入，自动提取音频进行克隆
- 音频时长自动校验与截断，超过服务商限制时自动截取
- 支持三个声音克隆平台：**Qwen (阿里 DashScope)**、**Coze (字节跳动火山引擎)** 和 **CosyVoice**
- 通过 TTS 合成预览克隆声音
- 本地声音记录管理（保存、加载、JSON 导入/导出）
- 在线声音管理（列出/删除云端服务器上的声音）
- 完整的英文和中文界面本地化

## 截图

> TODO: 添加截图。

## 支持的平台

| 平台 | 语言 | 目标模型 | 最大音频时长 |
|---|---|---|---|
| **Qwen (DashScope)** | zh, en, de, it, pt, es, ja, ko, fr, ru | qwen3-tts-vc-2026-01-22, qwen3-tts-vc-realtime-2026-01-15, qwen3-tts-vc-realtime-2025-11-27, qwen3.5-omni-plus-realtime, qwen3.5-omni-flash-realtime | 60 秒 |
| **Coze (火山引擎)** | zh, en, ja, es, id, pt | 无（不支持目标模型选择） | 30 秒 |
| **CosyVoice** | zh, en | 无（不支持目标模型选择） | 60 秒 |

## 前置条件

- **Qt 6.5+**，包含模块：Core, Quick, Qml, Network, Multimedia, LinguistTools
- **CMake 3.16+**
- **MinGW** (x64) 或 **MSVC** 编译器
- **FFmpeg** (ffmpeg.exe, ffprobe.exe) 用于视频音频提取和时长检测
- **Inno Setup 6**（构建安装包，可选）

## 构建

```bash
# 配置（首次）
cmake -B build_release -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

# 编译
cmake --build build_release --config Release

# 打包 Qt 动态库
windeployqt --qmldir build_release/VoiceCloner/qml build_release/bin/VoiceCloner.exe
```

构建输出位于 `build_release/bin/VoiceCloner.exe`。

### 构建安装包（可选）

```powershell
& "D:\ProgramData\Inno Setup 6\ISCC.exe" "installer\VoiceCloner.iss"
```

## 使用说明

1. **设置**: 打开设置对话框（齿轮图标），输入 API 密钥：
   - Qwen/DashScope: `sk-...` 密钥
   - Coze: `pat_...` 个人访问令牌

2. **选择平台**: 从平台下拉菜单中选择 "Qwen (DashScope)"、"Volcengine (Coze)" 或 "CosyVoice"。

3. **选择模型与语言**: 选择目标模型（仅 Qwen）和语言。

4. **上传音频/视频**: 点击"浏览..."选择音频文件（WAV、MP3、M4A、OGG、AAC、PCM；最大 10 MB）或视频文件（MP4、MKV、AVI、MOV 等）。视频文件将自动提取音频；超过时长限制的音频将自动截断。

5. **克隆**: 输入首选名称、显示名称、性别和可选转录文本（Coze），然后点击"克隆声音"。

6. **管理声音**: 在右侧面板查看克隆的声音；右键复制 Voice ID 或删除。点击"管理声音"列出/删除云端服务器上的声音（仅 Qwen）。

7. **导入导出**: 将声音记录导入/导出为 JSON 文件。

8. **预览**: 点击克隆声音的"预览"按钮，收听 TTS 合成样本。

## 项目结构

```
voice-cloner/
├── CMakeLists.txt              # 构建配置
├── VERSION.txt                 # 版本号
├── LICENSE.LGPLv3              # LGPLv3 许可证
├── docs/                       # 项目文档
├── include/
│   └── Types.h                 # 共享类型定义
├── src/
│   ├── main.cpp                # 程序入口
│   ├── app/                    # 应用控制器与配置
│   ├── core/                   # 声音克隆核心逻辑
│   │   ├── VoiceCloner.h       # 平台抽象接口
│   │   ├── QwenVoiceCloner.*   # Qwen/DashScope 实现
│   │   ├── CozeVoiceCloner.*   # Coze 实现
│   │   ├── CosyVoiceVoiceCloner.* # CosyVoice 实现
│   │   ├── MediaExtractor.*    # 媒体提取（视频音频提取、时长检测、截断）
│   │   ├── VoiceRecord.*       # 声音数据模型
│   │   └── AudioEncoder.*      # 音频编码
│   ├── network/
│   │   └── HttpClient.*        # HTTP 封装
│   └── ui/
│       ├── qml/                # QML UI 文件
│       └── resources/          # Qt 资源文件
├── translations/               # 国际化翻译文件
├── installer/                  # Inno Setup 安装包脚本
└── tests/                      # 预留测试目录
```

## 架构

- **平台抽象**: `VoiceCloner` 抽象类定义了统一接口（`createVoice`、`listVoices`、`deleteVoice`、`previewVoice`）。具体实现类（`QwenVoiceCloner`、`CozeVoiceCloner`、`CosyVoiceVoiceCloner`）处理各平台的 API 细节。

- **媒体处理**: `MediaExtractor` 类处理视频音频提取（使用 FFmpeg）和音频时长检测/截断（使用 ffprobe 和 ffmpeg）。

- **时长限制**: 各服务商通过 `maxAudioDurationSec()` 定义最大音频时长：Qwen (60s)、Coze (30s)、CosyVoice (60s)。超长音频会自动截断到允许范围。

- **数据流**: QML UI → `Application` (C++) → `MediaExtractor`（视频提取/音频截断）→ `VoiceCloner` 子类 → HTTP API → JSON 响应 → `CloneResult` 结构体 → `VoiceRecord`（持久化到 `voices.json`）。

- **配置持久化**: API 密钥和设置通过 `QSettings` 存储在 `config.ini` 中。声音记录保存在 `voices.json`。

## 文档

| 文件 | 描述 |
|---|---|
| `docs/01-feasibility-analysis.md` | 可行性分析 |
| `docs/02-license-compliance-analysis.md` | Qt LGPLv3 许可证合规分析 |
| `docs/03-coze-voice-cloning-spec.md` | Coze 平台设计规格 |

## 许可证

本项目采用 [GNU 宽松通用公共许可证 v3.0 (LGPLv3)](LICENSE.LGPLv3) 发布。

本项目动态链接 Qt 6，Qt 同样采用 LGPLv3 许可证。详见 `LICENSE.LGPLv3` 和 `installer/QtSourceOffer.txt`。
