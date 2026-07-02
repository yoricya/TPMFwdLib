//
//  Buffer.cpp
//  TPMFwdLib
//
//  Created by Yoricya on 02.07.2026.
//

#include "Buffer.h"

CmdBuffer::CmdBuffer() {}

CmdBuffer::CmdBuffer(std::vector<uint8_t> _buffer) {
    buffer = _buffer;
}

void CmdBuffer::writeBE16(uint16_t value) {
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

void CmdBuffer::writeBE32(uint32_t value) {
    buffer.push_back((value >> 24) & 0xFF);
    buffer.push_back((value >> 16) & 0xFF);
    buffer.push_back((value >> 8) & 0xFF);
    buffer.push_back(value & 0xFF);
}

uint16_t CmdBuffer::readBE16(size_t offset) {
    return (buffer[offset] << 8) | buffer[offset + 1];
}

uint32_t CmdBuffer::readBE32(size_t offset) {
    return (buffer[offset] << 24) | (buffer[offset + 1] << 16) |
           (buffer[offset + 2] << 8) | buffer[offset + 3];
}

std::vector<uint8_t> CmdBuffer::finishCommand() {
    uint32_t size = (uint32_t) buffer.size();
    buffer[2] = (size >> 24) & 0xFF;
    buffer[3] = (size >> 16) & 0xFF;
    buffer[4] = (size >> 8) & 0xFF;
    buffer[5] = size & 0xFF;
    return buffer;
}
