//
//  TPMLib.cpp
//  TPMFwdLib
//
//  Created by Yoricya on 02.07.2026.
//

#include "TPMLib.h"
#include <iostream>

TPM2::TPM2() : connection(0), connected(false) {
    // Search driver
    io_service_t service = IOServiceGetMatchingService(
        kIOMainPortDefault,
        IOServiceMatching("TPMFwd")
    );
    
    if (!service) {
        std::cerr << "TPM2: Driver not found." << std::endl;
        return;
    }
    
    // Оpen IO conn
    kern_return_t kr = IOServiceOpen(service, mach_task_self(), 0, &connection);
    IOObjectRelease(service);
    
    if (kr != KERN_SUCCESS) {
        std::cerr << "TPM2: Failed while open io connection: " << kr << std::endl;
        return;
    }
    
    connected = true;
}

TPM2::~TPM2() {
    if (connected) {
        IOServiceClose(connection);
    }
}

bool TPM2::sendCommand(const std::vector<uint8_t> &cmd,
                       std::vector<uint8_t> &response,
                       uint32_t &returnCode,
                       size_t maxResponseSize) {
    // Check connection
    if (!connected) {
        std::cerr << "TPM2: No connection." << std::endl;
        return false;
    }
    
    // Prepare variables
    response.assign(maxResponseSize, 0);
    size_t respSize = response.size();
    uint64_t scalarOutput[1] = {0};
    uint32_t scalarOutputCount = 1;
    
    // IO Call
    kern_return_t kr = IOConnectCallMethod(
        connection,
        kTPMSendCmd,
        nullptr, 0,
        cmd.data(), cmd.size(),
        scalarOutput, &scalarOutputCount,
        response.data(), &respSize
    );
    
    // Check kern state
    if (kr != KERN_SUCCESS) {
        std::cerr << "TPM2: Kernel command failed: " << kr << std::endl;
        return false;
    }
    
    // Return results
    returnCode = (uint32_t) scalarOutput[0];
    response.resize(respSize);
    
    return true;
}
