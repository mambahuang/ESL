// CPU.h - Header for CPU module
#ifndef CPU_H
#define CPU_H

#include "systemc.h"
#include "tlm.h"
#include "tlm_utils/simple_initiator_socket.h"
using namespace sc_core;
using namespace sc_dt;
using namespace std;

SC_MODULE(CPU) {
    sc_in<bool> clock;
    sc_in<bool> reset;
    sc_in<bool> interrupt;
    sc_out<bool> clear;

    int state;
    sc_uint<32> baseAddr_of_DMA;
    tlm_utils::simple_initiator_socket<CPU> socket_m;

    void cpu_process();

    SC_CTOR(CPU) : socket_m("socket_m") {
        SC_CTHREAD(cpu_process, clock.pos());
        reset_signal_is(reset, false);
    }
};

#endif
