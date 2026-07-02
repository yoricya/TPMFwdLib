//
//  Buffer.h
//  TPMFwdLib
//
//  Created by Yoricya on 02.07.2026.
//

#ifndef Buffer_h
#define Buffer_h
#include <iostream>

class CmdBuffer {
private:
    std::vector<uint8_t> buffer;
public:
    CmdBuffer();
    CmdBuffer(std::vector<uint8_t> _buffer);
    
    void writeBE16(uint16_t value);
    void writeBE32(uint32_t value);
    
    uint16_t readBE16(size_t offset);
    uint32_t readBE32(size_t offset);
    
    void writeSizedBuffer(const std::vector<uint8_t> &data);
    std::vector<uint8_t> finishCommand();
};
#endif
