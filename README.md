# 魔方智能复原竞速机器人

## 本项目包含魔方机器人机械结构、手机 app、下位机和 ROS 工作空间，能够实现语音指令控制下的魔方自动复原

## 系统要求

- **操作系统**：Ubuntu 20.04
- **ROS 版本**：ROS Noetic 1.17.0
- **Python 版本**：Python 3.8.10
- **QT 版本**：QT 6.4.2
- **JDK 版本**：jdk-17.0.11
- **Solidworks 版本**：Solidworks 2020

## 迁移使用

### 语音识别和语音助手

注册百度智能云和零一万物账号，并按照开发文档创建应用，可以先自己跑一下官方例程试一试再进行迁移。  
不需要充钱，官方会给你免费使用次数，根本用不完。

### ROS 迁移

1. 安装 rosbridge

   ```bash
   sudo apt-get install ros-noetic-rosbridge-suite

2. 将 ROS 工作空间里功能包复制到个人工作空间编译

### QT 迁移

1. 配置 Qt For Android，根据自己手机选择安卓架构
2. 更改 `cube_solver.pro` 中安卓架构和 OpenSSL 地址

### 下位机迁移

下位机芯片采用 `stm32f103zet6`。

1. 安装并配置 keil5
2. 打开 `下位机/Cube_Restoration_Robot/MDK-ARM/Cube_Restoration_Robot.uvprojx`，将代码烧录到自己的主控板

### 机械部分

机械结构使用 wenext 未来工场未来 R4600 树脂光固化 3D 打印，固定魔方中心块的夹爪使用新上下夹爪和新四周夹爪，在总装配体中没有修改，使用时请注意。

## 项目运行

1. 打开 `ros工作空间/cube_ws/src/cube_solver/scripts/solve_cube.py`，将第 179 行更改为自己手机的 IP 地址

2. 运行 rosbridge

   ```bash
   roslaunch rosbridge_server rosbridge_websocket.launch
   ```

   此时终端界面上会显示“Rosbridge WebSocket server started at ws://0.0.0.0:9090”

3. 运行 ROS 节点

   ```bash
   rosrun cube_solver solve_cube.py
   ```

   此时终端界面上会显示“正在等待客户端连接”

4. 在手机 app 上 Connect 界面输入运行 ROS 节点的计算机的 IP 地址并点击 Connect 按钮，此时终端会分别显示“连接成功”和“Client connected. 1 clients total”，软件界面会跳转到初始界面

5. 单击开始，ROS 会运行颜色识别和复原算法并将结果显示到手机 app 上

6. 此时单击 Run 按钮，ROS 会将复原命令通过串口下发到下位机

## 项目学习

1. ROS 学习建议听赵虚左老师的课：
   【【Autolabor初级教程】ROS机器人入门】
   [https://www.bilibili.com/video/BV1Ci4y1L7ZZ/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a](https://www.bilibili.com/video/BV1Ci4y1L7ZZ/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a)

   其中 ROS 的安装可以使用小鱼一键安装：

   ```bash
   wget http://fishros.com/install -O fishros && . fishros
   ```

   选择桌面版。

2. Qt 学习可以看苏丙榅老师的课详细学习：
   【Qt开发编程-入门基础教程Qt5】
   [https://www.bilibili.com/video/BV1Jp4y167R9/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a](https://www.bilibili.com/video/BV1Jp4y167R9/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a)

   也可以看黑马程序员的课速通（能快速写一个自己的项目很有成就感）：
   【最新QT从入门到实战完整版|传智教育】
   [https://www.bilibili.com/video/BV1g4411H78N/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a](https://www.bilibili.com/video/BV1g4411H78N/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a)

3. stm32 建议看江协科技的课：
   【STM32入门教程-2023版 细致讲解 中文字幕】
   [https://www.bilibili.com/video/BV1th411z7sn/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a](https://www.bilibili.com/video/BV1th411z7sn/?share_source=copy_web&vd_source=60e3902ce8631628cb53ed2a4bc02f9a)

4. Qt For Android 的配置很头疼，报错很复杂，最好多找几个教程融合着看，有时可能要科学上网

5. 代码都写了很详细的注释，可以对照着学习

```

我也可以顺手给你再整理成一版 **更适合放到 GitHub README 的美化版**。
```
