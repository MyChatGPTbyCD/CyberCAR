# CyberCAR · 赛博宽体卡丁车

> 从一台两轮小车开始，造一辆属于自己的赛博宽体卡丁车。

## 终极目标

最终形态和开发路线分别见：

- [终极形态设想](<Doc/终极形态设想.md>)
- [V模型开发计划](<Doc/V模型开发计划.md>)

当前目标基线（2027-01-01 重定）：双人敞篷、纯后驱、后轴双电机、96V 平台的大号玩具；外观造型暂缓，后续再单独设计。

> 旧版“四电机四驱、后轮转向、原地掉头、真实冷焰、固定 2.7 m”等终极目标已作废，以新文档为准。现有 TT 小车的最小验证记录保留在下面。

## 现在：最小验证

> **2026-12-29 复测：换用第二块 F103，USB 给逻辑供电 + 18650 直接给 TB6612 VM，只正转和只反转分别通过。**
> 板里目前是临时反转循环诊断固件（`APP_CAR_DEMO_DIRECTION = -1`），不是最终演示。
> MT3068 给开发板的供电路径尚未验证；收尾时 18650 意外短路报废，实验暂停。
> **2026-12-27 第一次上电时反转阶段烧晶振的原因仍未查清。**

- 实验记录：[2026-12-29 复测](<Doc/实验记录/2026-12-29.md>) · [2026-12-27 第一次实验](<Problems/Experimental phenomena/README.txt>)
- 照片：[12-29 重新接线与放大图](<Problems/Reattempt_20261229/>) · [12-27 1.jpg](<Problems/Experimental phenomena/1.jpg>) · [2.jpg](<Problems/Experimental phenomena/2.jpg>)

### 当前硬件

| 部件 | 型号 / 数量 |
|---|---|
| 主控 | STM32F103C8T6 最小系统板（当前使用 12-29 新换的第二块；第一块已报废） |
| 驱动 | TB6612FNG 双路 H 桥 ×1 |
| 电机 | TT 减速电机 ×2 |
| 电源 | 12-29 复测：USB 给 F103 逻辑供电 + 单节 18650 直接给 TB6612 VM；MT3068 升压 5.0 V 给开发板的路径待重新验证 |
| 调试 | ST-Link（SWD） |

接线表、上电步骤和排查顺序：[Doc/接线与首次上电.md](<Doc/接线与首次上电.md>)。

### 进度

- [x] STM32F103C8T6 CubeMX 工程：72 MHz；TIM2 CH1 / CH2，20 kHz PWM
- [x] BSP 电机驱动：`bsp_motor_set(左/右, -1000..1000)`，限幅、方向、滑行停止
- [x] 应用层上电状态机：`app_car.c`
- [x] Keil MDK 编译通过：`0 Error(s), 0 Warning(s)`（12-29 的 `build_reverse_only.log`、`build_reverse_repeat_diag.log` 同样通过）
- [x] 12-29 第二块 F103 只正转、只反转分别复测通过（USB 供逻辑 + 18650 直接供 VM；轮子架空）
- [ ] 短路影响范围复查，以及 MT3068 给开发板 5V 供电的路径验证
- [ ] 找出第一次实验烧板的原因（12-29 只查明“反转没动作”是 VM 未真正供电，不是烧板原因）
- [ ] 恢复干净的最终演示固件（当前为临时反转循环诊断版）
- [ ] FreeRTOS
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
├── Doc/                   设计文档、接线文档、CubeMX 操作截图、器件清单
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
