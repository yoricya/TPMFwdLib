//
//  TPMLib.h
//  TPMFwdLib
//
//  Created by Yoricya on 02.07.2026.
//

#ifndef TPMLib_h
#define TPMLib_h
#include <IOKit/IOKitLib.h>
#include <vector>

class TPM2 {
private:
    io_connect_t connection;
    bool connected;
    
    static constexpr uint32_t kTPMSendCmd = 0;
public:
    TPM2();
    ~TPM2();
    
    bool isConnected() const { return connected; }

    bool sendCommand(const std::vector<uint8_t> &cmd,
                     std::vector<uint8_t> &response,
                     uint32_t &returnCode,
                     size_t maxResponseSize = 4096);
    
    std::vector<uint8_t> getRandom(size_t size = 32);
};

#endif
