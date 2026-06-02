#ifndef MEMORY_TRACKER_HPP
#define MEMORY_TRACKER_HPP

#include <iostream>
#include <string>

class MemoryTracker {
private:
    long long dram_reads = 0;
    long long dram_writes = 0;
    long long sram_reads = 0;
    long long sram_writes = 0;

    // 硬件参数设定
    int dram_bandwidth; // 每次时钟周期能从DRAM读写多少个数据 (Word/Cycle)
    int sram_bandwidth; // SRAM的带宽通常远大于DRAM

public:
    MemoryTracker(int dram_bw = 16, int sram_bw = 128) 
        : dram_bandwidth(dram_bw), sram_bandwidth(sram_bw) {}

    // 模拟从 DRAM 加载数据到 SRAM，返回需要消耗的时钟周期数
    int load_dram_to_sram(const std::string& data_name, int data_size) {
        dram_reads += data_size;
        sram_writes += data_size;
        
        // 向上取整计算需要的周期数：数据量 / 带宽
        int cycles_needed = (data_size + dram_bandwidth - 1) / dram_bandwidth;
        std::cout << "[Memory] Load " << data_name << " (Size: " << data_size 
                  << ") - Time Consumed: " << cycles_needed << " cycles.\n";
        return cycles_needed;
    }

    // 模拟 SRAM 内部读写，返回消耗周期数
    int access_sram(int read_size, int write_size = 0) {
        sram_reads += read_size;
        sram_writes += write_size;
        return (read_size + write_size + sram_bandwidth - 1) / sram_bandwidth;
    }

    // 性能报表输出
    void print_report() {
        std::cout << "\n========================================" << std::endl;
        std::cout << "Memory Access Report" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "DRAM Reads  (Words): " << dram_reads << std::endl;
        std::cout << "DRAM Writes (Words): " << dram_writes << std::endl;
        std::cout << "SRAM Reads  (Words): " << sram_reads << std::endl;
        std::cout << "SRAM Writes (Words): " << sram_writes << std::endl;
        std::cout << "========================================" << std::endl;
    }
}; 

#endif // MEMORY_TRACKER_HPP