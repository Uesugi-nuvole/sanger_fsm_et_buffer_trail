# Sanger Accelerator Simulator
该项目旨在复现 Sanger 加速器的数据流行为，用于评估算子融合对 DRAM 访存的优化效果。

## 如何运行
1. 编译: `g++ main.cpp -o simulator.exe`
2. 运行: `./simulator.exe`

## 开发记录
- 采用 FSM 状态机模拟硬件周期。
- 采用 MemoryTracker 追踪 DRAM/SRAM 访存开销。
  
