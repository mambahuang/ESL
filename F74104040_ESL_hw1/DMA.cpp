#include "DMA.h"
#define DEBUGMODE 1
using namespace sc_core;
using namespace sc_dt;
using namespace std;

// Reset all registers and internal states
void DMA::reset_registers() {
    R_SOURCE = 0;
    R_TARGET = 0;
    R_SIZE = 0;
    R_START = 0;
    addr_offset = 0;
    data_buffer = 0;
    rw_flag = false;
    interrupt.write(false);
    master.data = 0;
    slave.data = 0;
    cout << "[DMA] Registers reset." << endl;
}

// TLM-2.0 Blocking Transport Interface
void DMA::b_transport(tlm::tlm_generic_payload &trans, sc_time &delay) {
    tlm::tlm_command cmd = trans.get_command();
    sc_dt::uint64 addr = trans.get_address();
    unsigned char *data_ptr = trans.get_data_ptr();

    if (cmd == tlm::TLM_WRITE_COMMAND) {
        addr_offset = addr - DMA_baseaddr.read();
        slave.data = *reinterpret_cast<uint32_t *>(data_ptr);
        rw_flag = true;
        cout << "[DMA] Write received at address: " << hex << addr_offset
             << " Data: " << hex << slave.data << endl;
    } else if (cmd == tlm::TLM_READ_COMMAND) {
        rw_flag = false;
        cout << "[DMA] Read request at address: " << hex << addr_offset << endl;
    }
    wait(delay);

    trans.set_response_status(tlm::TLM_OK_RESPONSE);
}

// DMA Data Transfer Process
void DMA::dma_process() {
    while (true) {
        if (reset.read() == 0) {
            reset_registers();
        } else if (rw_flag && R_START == 0) {
            switch (addr_offset) {
            case 0x0:
                R_SOURCE = slave.data;
                break;
            case 0x4:
                R_TARGET = slave.data;
                break;
            case 0x8:
                R_SIZE = slave.data;
                break;
            case 0xC:
                R_START = slave.data;
                break;
            }
            cout << "[DMA] Register updated - Source: " << hex << R_SOURCE
                 << " Target: " << R_TARGET << " Size: " << R_SIZE
                 << " Start: " << R_START << endl;
        }

        if (R_START == 1 && R_SIZE != 0) {
            sc_uint<32> temp_source = R_SOURCE;
            sc_uint<32> temp_target = R_TARGET;
            int i, count;

            cout << "\n[DMA] Start memory transfer" << endl;
            cout << "R_SIZE: " << R_SIZE << " Source: " << hex << temp_source
                 << " Target: " << temp_target << endl;

            for (i = R_SIZE; i > 0; i -= 4) {
                count = 0;
                while (count < 2) {
                    tlm::tlm_generic_payload trans_m;
                    sc_time delay = sc_time(10, SC_NS);

                    if (count == 0) {
                        cout << "[DMA] Read from source memory" << endl;
                        trans_m.set_command(tlm::TLM_READ_COMMAND);
                        trans_m.set_address(temp_source);
                        trans_m.set_data_ptr(
                            reinterpret_cast<unsigned char *>(&data_buffer));
                        trans_m.set_data_length(4);
                        socket_m->b_transport(trans_m, delay);
                    } else if (count == 1) {
                        cout << "[DMA] Write to target memory" << endl;
                        trans_m.set_command(tlm::TLM_WRITE_COMMAND);
                        trans_m.set_address(temp_target);
                        trans_m.set_data_ptr(
                            reinterpret_cast<unsigned char *>(&data_buffer));
                        trans_m.set_data_length(4);
                        socket_m->b_transport(trans_m, delay);
                    }
                    count++;
                    if (i == 4 && count == 1)
                        interrupt.write(1);
                    wait();
                }
                temp_source += 4;
                temp_target += 4;
            }
        }
        wait();
    }
}
