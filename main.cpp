#include <iostream>
#include "MemoryTracker.hpp"
#include "PEArrayFSM.hpp"

int main() {
    // 【强制刷新打印：确认程序成功启动】
    std::cout << "DEBUG: Simulator started!" << std::endl;

    // 1. 初始化访存账本（DRAM/SRAM）
    MemoryTracker memory(32, 256); 
    
    // 2. 初始化脉动阵列控制器
    PEArrayController pe_array(&memory, 256);

    std::cout << "DEBUG: Hardware modules instantiated successfully!" << std::endl;

    // 3. 下发 Sanger 算子融合计算任务
    pe_array.issue_fusion_task(64, 128);

    std::cout << "DEBUG: Task issued. Entering simulation loop..." << std::endl;

    // 4. 全局时钟推进（用 while 循环模拟硬件时钟节拍）
    while (pe_array.is_busy()) {
        pe_array.tick();
    }

    // 5. 仿真结束，打印最终的性能指标报告
    std::cout << "\n----------------------------------------" << std::endl;
    std::cout << "[Success] Simulation finished!" << std::endl;
    std::cout << "Total Execution Time: " << pe_array.get_total_cycles() << " cycles" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    // 6. 打印详细的访存账本报告（DRAM/SRAM 读写次数）
    memory.print_report();

    return 0;
}