# 基于Linux的语音问答机器人
本项目是一个基于Linux系统开发的语音问答机器人，运行在gec6818开发板上。它通过科大讯飞语音识别API将用户语音转换为文字，然后调用ChatGLM模型进行智能问答，最终将答案显示在LCD屏幕上。项目采用C语言编写，结合了Linux网络编程、LCD设备驱动、触摸屏输入、音频采集（ALSA库）等技术，实现了一个完整的客户端-服务器交互系统。

功能特点
语音输入：通过开发板麦克风录制用户语音（arecord命令采集），保存为WAV文件。

语音识别：将录制的语音文件发送至服务器，服务器使用科大讯飞API转换为文字。

智能问答：将识别出的文字作为问题，通过Python脚本调用ChatGLM4模型获取答案。

LCD显示：在开发板屏幕上分区域显示识别出的问题文本和模型返回的答案。

触摸交互：通过触摸屏点击按钮（语音输入、语义理解、历史记录）控制流程。

历史记录界面：预留历史记录界面（可扩展）。

硬件要求
gec6818开发板（ARM架构，LCD屏幕，触摸屏，音频输入输出）

网线（用于与服务器通信）

麦克风（开发板自带或外接）

串口线（初次配置时需要）

软件依赖
开发环境
Linux主机（用于交叉编译）或直接在开发板上编译（需安装GCC等工具）

交叉编译工具链（如arm-linux-gcc）

Windows Subsystem for Linux (WSL) 可选，用于开发调试

运行时库
科大讯飞语音听写SDK（需申请appid）

ALSA库（音频采集与播放）

FreeType字库（用于LCD显示，通常位于/usr/share/fonts/）

Python 3（运行use_glm4.py脚本）

ChatGLM4 API调用依赖（需在use_glm4.py中配置正确的API密钥或本地模型）

安装与编译
1. 获取源代码
bash
git clone https://github.com/yourusername/linux-voice-robot.git
cd linux-voice-robot
2. 配置科大讯飞SDK
从讯飞开放平台注册并创建应用，获取appid。

下载Linux版本的语音听写SDK，将libmsc.so、include/下的头文件等放置在合适位置（本项目假定SDK头文件为msp_cmn.h、msp_errors.h、qisr.h，库文件已链接）。

修改server/server.c中的登录参数：

const char *login_params = "appid = YOUR_APPID, work_dir = .";
如需调整音频路径，修改file_path宏定义（默认/mnt/c/mycode/project5/linux讯飞语音识别/bin/wav/test.wav，可根据实际环境修改）。

3. 编译客户端（运行在开发板上）
客户端代码位于client/目录，主要文件为gec6818客户端.c和font.h，以及静态库libfont.a。

确保交叉编译工具链已安装，并设置好环境变量。

在client/目录下执行编译（示例使用arm-linux-gcc）：

arm-linux-gcc gec6818客户端.c -o client -L. -lfont -lm
将生成的client可执行文件通过scp或tftp传输到开发板上。

4. 编译服务器（运行在Linux主机或开发板上）
服务器代码位于server/server.c，需链接讯飞SDK库。

将讯飞SDK的libmsc.so复制到/usr/lib或指定库路径。

编译命令示例（假设SDK头文件在./include，库文件在./lib）：

gcc server.c -o server -I./include -L./lib -lmsc -lpthread -ldl
将生成的server可执行文件放置在主机上（如果主机与开发板网络互通，可直接运行）。

5. Python脚本配置
scripts/use_glm4.py是调用ChatGLM4的脚本。根据你的实际部署方式修改：

如果使用API，需配置API密钥和URL。

如果使用本地模型，需确保模型已部署并修改调用方式。
脚本接受一个命令行参数作为问题，输出模型的回答（需提取content字段）。

使用说明
网络配置
确保开发板与服务器在同一个局域网内。

修改客户端源代码中的服务器IP地址（server_addr.sin_addr.s_addr = inet_addr("192.168.46.39");）为你的服务器实际IP。

修改服务器源代码中的绑定IP（addr.sin_addr.s_addr = inet_addr("192.168.46.39");）为本机IP，或使用INADDR_ANY。

运行服务器
在服务器主机上运行：


服务器会监听1414端口，等待客户端连接。

运行客户端
在开发板上运行客户端（需确保LCD设备/dev/fb0和触摸屏设备/dev/input/event0存在）：


LCD屏幕将显示三个按钮：语音输入、语义理解、历史记录。

操作流程
点击 语音输入：开发板录制3秒语音，发送至服务器进行语音识别，识别出的文字显示在屏幕顶部区域。

点击 语义理解：将顶部显示的文字作为问题，发送至服务器调用ChatGLM模型，返回的答案显示在屏幕中部区域。

点击 历史记录：进入预留的历史记录界面（当前仅显示“返回”按钮），点击返回可回到主界面。

文件结构
text
linux-voice-robot/
├── client/                    # 客户端源码
│   ├── gec6818客户端.c         # 主程序，包含LCD显示、触摸、网络通信
│   ├── font.h                  # 字库操作头文件
│   └── libfont.a               # 字库静态库（可选）
├── server/                     # 服务器源码
│   └── server.c                # 服务器程序，集成讯飞语音识别和GLM4调用
├── scripts/
│   └── use_glm4.py             # Python脚本调用ChatGLM4模型
├── docs/
│   └── 实习报告.docx            # 项目详细文档（可选）
├── .gitignore                  # Git忽略文件配置
└── README.md                   # 本文件
注意事项
API密钥安全：请勿将appid和GLM4的API密钥直接提交到公开仓库。建议使用环境变量或配置文件，并在.gitignore中忽略。

音频文件路径：服务器代码中硬编码了音频文件路径/mnt/c/mycode/project5/linux讯飞语音识别/bin/wav/test.wav，请根据实际环境修改。

编译依赖：确保开发板上已安装libasound2（ALSA库）和FreeType字库文件（通常路径/usr/share/fonts/DroidSansFallback.ttf）。

触摸屏校准：代码中触摸坐标转换基于1024x600的原始值映射到800x480，如果开发板触摸屏参数不同，需调整get_touch函数中的转换公式。

历史记录界面：当前仅作为示例，未实现实际记录功能，可根据需要扩展。


致谢
广州粤嵌通信科技股份有限公司

科大讯飞股份有限公司（语音识别SDK）

ChatGLM模型团队

许可证
本项目仅供学习交流使用，请遵守相关API服务条款及开源协议。
