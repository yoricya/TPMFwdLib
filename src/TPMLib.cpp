//
//  TPMLib.cpp
//  TPMFwdLib
//
//  Created by Yoricya on 02.07.2026.
//

#include "TPMLib.h"
#include "TPMTypes.h"
#include "Buffer.h"
#include <iostream>
#include <iomanip>

std::vector<uint8_t> TPM2::getRandom(size_t size) {
    // Check conn
    if (!connected) {
        std::cerr << "TPM2: No connection." << std::endl;
        return {};
    }
    
    // Prepare cmd to send
    CmdBuffer cmdBuf;
    cmdBuf.writeBE16(TPMTag::NO_SESSIONS);
    cmdBuf.writeBE32(0); // cmd len, compute later
    cmdBuf.writeBE32(TPMCommand::GET_RANDOM);
    cmdBuf.writeBE16((uint16_t) size);
    
    std::vector<uint8_t> finalCmd = cmdBuf.finishCommand();
    
    // Prepare response variables
    std::vector<uint8_t> response;
    uint32_t tpmReturnCode = 0;
    
    // Send command
    if (!sendCommand(finalCmd, response, tpmReturnCode, 12 + size)) {
        return {};
    }
    
    // Check TPM return code
    if (tpmReturnCode != TPMReturnCode::SUCCESS) {
        std::cerr << "TPM2: TPM error: 0x" << std::hex << tpmReturnCode << std::dec << std::endl;
        return {};
    }
    
    // Check resp length
    if (response.size() < 12) {
        std::cerr << "TPM2: Response too short: " << response.size() << " bytes" << std::endl;
        return {};
    }
    
    // Get random size
    uint16_t randomSize = (response[10] << 8) | response[11];
    
    // Check random size
    if (response.size() < 12 + randomSize) {
        std::cerr << "TPM2: Incomplete response: expected " << (12 + randomSize)
                    << " bytes, got " << response.size() << std::endl;
        return {};
    }
    
    // Slice buffer of random data
    std::vector<uint8_t> result(response.begin() + 12, response.begin() + 12 + randomSize);
    return result;
}
