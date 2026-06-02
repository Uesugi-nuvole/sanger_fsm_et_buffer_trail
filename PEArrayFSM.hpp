#ifndef PE_ARRAY_FSM_HPP
#define PE_ARRAY_FSM_HPP

#include "MemoryTracker.hpp"

enum class PEState {
    IDLE,
    MEM_LOAD,
    COMPUTE
};

class PEArrayController {
private:
    PEState current_state;
    int cycles_remaining;
    int total_cycles;
    int pe_mac_per_cycle;
    int pending_compute_cycles; 
    MemoryTracker* mem_tracker;

public:
    // 构造函数
    PEArrayController(MemoryTracker* tracker, int macs = 256) {
        current_state = PEState::IDLE;
        cycles_remaining = 0;
        total_cycles = 0;
        pe_mac_per_cycle = macs;
        mem_tracker = tracker;
        pending_compute_cycles = 0;
    }

    void issue_fusion_task(int b_size, int d_dim) {
        if (current_state != PEState::IDLE) return;

        int data_size = b_size * d_dim * 3;
        int load_cycles = mem_tracker->load_dram_to_sram("Q_K_V_Blocks", data_size);
        
        current_state = PEState::MEM_LOAD;
        cycles_remaining = load_cycles;
        
        long long total_macs = 2LL * b_size * b_size * d_dim;
        pending_compute_cycles = (total_macs + pe_mac_per_cycle - 1) / pe_mac_per_cycle;
    }

void tick() {
    total_cycles++;
    // 看看程序是不是一直在运行
    if (total_cycles % 1000 == 0) {
        std::cout << "[Debug] Heartbeat: Current Cycle " << total_cycles << std::endl;
    }

    if (current_state == PEState::IDLE) return;

    if (cycles_remaining > 0) {
        cycles_remaining--;
    }

    if (cycles_remaining == 0) {
        if (current_state == PEState::MEM_LOAD) {
            std::cout << "[Controller] Load completed, entering COMPUTE state." << std::endl; // 强制刷新
            current_state = PEState::COMPUTE;
            cycles_remaining = pending_compute_cycles;
        } else if (current_state == PEState::COMPUTE) {
            std::cout << "[Controller] Computation finished, returning to IDLE." << std::endl; // 强制刷新
            current_state = PEState::IDLE;
        }
    }
}
    bool is_busy() const { return current_state != PEState::IDLE; }
    int get_total_cycles() const { return total_cycles; }
};

#endif