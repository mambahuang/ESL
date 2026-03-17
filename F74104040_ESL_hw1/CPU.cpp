// CPU.cpp - Implementation for CPU module
#include "CPU.h"
#define DEBUGMODE 1
using namespace sc_core;
using namespace sc_dt;
using namespace std;

void CPU::cpu_process() {
    int addrBias;
    while (true) {
        if (reset.read() == 0) {
            baseAddr_of_DMA = 0xa0000000;
            addrBias = 0;
            state = 0;
        } else {
            tlm::tlm_generic_payload trans;
            sc_time delay = sc_time(10, SC_NS);
            unsigned int source = 0xaa000000;
            unsigned int target = 0xbb000000;
            unsigned int size = 0x00000020;
            unsigned int start = 0x00000001;

            while (state < 4) {
                if (state == 0) {
                    cout << "[CPU] Writing source to DMA" << endl;
                    trans.set_command(tlm::TLM_WRITE_COMMAND);
                    trans.set_address(baseAddr_of_DMA + addrBias);
                    trans.set_data_ptr(
                        reinterpret_cast<unsigned char *>(&source));
                } else if (state == 1) {
                    cout << "[CPU] Writing target to DMA" << endl;
                    trans.set_command(tlm::TLM_WRITE_COMMAND);
                    trans.set_address(baseAddr_of_DMA + addrBias);
                    trans.set_data_ptr(
                        reinterpret_cast<unsigned char *>(&target));
                } else if (state == 2) {
                    cout << "[CPU] Writing size to DMA" << endl;
                    trans.set_command(tlm::TLM_WRITE_COMMAND);
                    trans.set_address(baseAddr_of_DMA + addrBias);
                    trans.set_data_ptr(
                        reinterpret_cast<unsigned char *>(&size));
                } else if (state == 3) {
                    cout << "[CPU] Writing start signal to DMA" << endl;
                    trans.set_command(tlm::TLM_WRITE_COMMAND);
                    trans.set_address(baseAddr_of_DMA + addrBias);
                    trans.set_data_ptr(
                        reinterpret_cast<unsigned char *>(&start));
                }

                trans.set_data_length(4);
                trans.set_streaming_width(4);
                trans.set_byte_enable_ptr(0);
                trans.set_dmi_allowed(false);
                trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);
                socket_m->b_transport(trans, delay);

                addrBias += 4;
                state++;
            }
        }
        if (interrupt.read() == 1) {
            clear.write(1);
        }
        wait();
    }
}
