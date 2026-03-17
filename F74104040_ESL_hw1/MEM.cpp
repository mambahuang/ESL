// MEM.cpp - Implementation for Memory module
#include "MEM.h"

using namespace sc_core;
using namespace sc_dt;
using namespace std;

void Memory::b_transport(tlm::tlm_generic_payload &trans, sc_time &delay) {
    tlm::tlm_command cmd = trans.get_command();
    sc_dt::uint64 adr = trans.get_address();
    unsigned char *ptr = trans.get_data_ptr();
    unsigned int len = trans.get_data_length();

    if ((adr & 0xff000000) == 0xaa000000) {
        if (cmd == tlm::TLM_READ_COMMAND) {
            memcpy(ptr, &memsource[(adr - 0xaa000000) / 4], len);
            cout << "[Memory] Read from Source[" << (adr - 0xaa000000) / 4
                 << "] = " << hex << memsource[(adr - 0xaa000000) / 4] << endl;
        } else if (cmd == tlm::TLM_WRITE_COMMAND) {
            memcpy(&memsource[(adr - 0xaa000000) / 4], ptr, len);
            cout << "[Memory] Write to Source[" << (adr - 0xaa000000) / 4
                 << "] = " << hex << *reinterpret_cast<int *>(ptr) << endl;
        }
    } else if ((adr & 0xff000000) == 0xbb000000) {
        if (cmd == tlm::TLM_READ_COMMAND) {
            memcpy(ptr, &memtarget[(adr - 0xbb000000) / 4], len);
            cout << "[Memory] Read from Target[" << (adr - 0xbb000000) / 4
                 << "] = " << hex << memtarget[(adr - 0xbb000000) / 4] << endl;
        } else if (cmd == tlm::TLM_WRITE_COMMAND) {
            memcpy(&memtarget[(adr - 0xbb000000) / 4], ptr, len);
            cout << "[Memory] Write to Target[" << (adr - 0xbb000000) / 4
                 << "] = " << hex << *reinterpret_cast<int *>(ptr) << endl;
        }
    }
    trans.set_response_status(tlm::TLM_OK_RESPONSE);
}
