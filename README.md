# CyberCAR · 赛博宽体卡丁车

> 从一台两轮小车开始，造一辆属于自己的赛博宽体卡丁车。

## 终极目标

一辆 **2.7 m × 1.6 m × 0.85 m** 的赛博宽体卡丁车：

- 四电机独立驱动、后轮转向、原地掉头、四轮独立悬挂
- DSP 声浪、OTA 声浪包
- 指纹 / 掌纹 / NFC 启动，蝴蝶门、翻眼大灯、底盘 RGB
- 真实冷焰、10 秒漂移自动录像并推送到手机

## 现在：最小验证

> **2026-12-27，第一次上电实验失败：反转阶段 F103 晶振被击穿。**
> 当前固件已把反转关掉，只跑「等 1 s → 两轮正转 60% 1.5 s → 停」。

实验记录：[Problems/Experimental phenomena/README.txt](<Problems/Experimental phenomena/README.txt>)  
现场照片：[1.jpg](<Problems/Experimental phenomena/1.jpg>) · [2.jpg](<Problems/Experimental phenomena/2.jpg>)

### 当前硬件

| 部件 | 型号 / 数量 |
|---|---|
| 主控 | STM32F103C8T6 最小系统板 ×1 |
| 驱动 | TB6612FNG 双路 H 桥 ×1 |
| 电机 | TT 减速电机 ×2 |
| 电源 | 单节 18650；电机走 VM，MT3068 升压 5.0 V 给开发板 |
| 调试 | ST-Link（SWD） |

接线表、上电步骤和排查顺序：[Doc/接线与首次上电.md](<Doc/接线与首次上电.md>)。

### 进度

- [x] STM32F103C8T6 CubeMX 工程：72 MHz；TIM2 CH1 / CH2，20 kHz PWM
- [x] BSP 电机驱动：`bsp_motor_set(左/右, -1000..1000)`，限幅、方向、滑行停止
- [x] 应用层上电状态机：`app_car.c`
- [x] Keil MDK 编译通过：`0 Error(s), 0 Warning(s)`（`ARM/CyberCAR/MDK-ARM/build_forward_only.log`）
- [ ] 关闭反转后的正转复测
- [ ] 找出第一次实验烧板的原因
- [ ] 遥控 / 通信 / 闭环
- [ ] 声浪、灯光、漂移录像
- [ ] 赛博宽体卡丁车

## 仓库结构

```
CyberCAR/
├── ARM/CyberCAR/          STM32F103 固件（CubeMX + Keil MDK-ARM）
│   ├── Core/Src/bsp/      硬件驱动：bsp_motor.c / bsp_time.c
│   ├── Core/Src/app/      应用逻辑：app_car.c
│   └── CyberCAR.ioc
├── Doc/                   接线文档、CubeMX 操作截图、器件清单
├── Problems/              实验现象、踩坑记录
├── PCB/ SW/ REF/ ...      预留目录
└── README.md
```

## 编译 / 下载

用 Keil MDK 打开 `ARM/CyberCAR/MDK-ARM/CyberCAR.uvprojx`，编译后通过 ST-Link 下载。

- CubeMX 重新生成后要补回的文件、Include Path：[`_重新生成后要加回的文件清单.md`](<ARM/CyberCAR/MDK-ARM/_重新生成后要加回的文件清单.md>)
- 本版没有用 `printf`，暂时不需要勾 Use MicroLIB。
- 第一次上电：**先把车轮架空**。`app_car.c` 顶部 `APP_CAR_DEMO_ENABLE` 改 0 可关闭自动演示。

最初的立项语：[README.txt](README.txt)

## License

MIT · 见 [LICENSE](LICENSE)
