//
//  TPMTypes.h
//  TPMFwdLib
//
//  Created by Yoricya on 02.07.2026.
//

namespace TPMTag {
    constexpr uint16_t NO_SESSIONS = 0x8001;
    constexpr uint16_t SESSIONS = 0x8002;
}

namespace TPMCommand {
    constexpr uint32_t CREATE_PRIMARY = 0x00000131;
    constexpr uint32_t CREATE = 0x00000153;
    constexpr uint32_t LOAD = 0x00000157;
    constexpr uint32_t UNSEAL = 0x0000015E;
    constexpr uint32_t FLUSH_CONTEXT = 0x00000165;
    constexpr uint32_t GET_RANDOM = 0x0000017B;
}

namespace TPMHandle {
    constexpr uint32_t OWNER = 0x40000001;
    constexpr uint32_t PASSWORD_SESSION = 0x40000009;
}

namespace TPMAlg {
    constexpr uint16_t RSA = 0x0001;
    constexpr uint16_t SHA256 = 0x000B;
    constexpr uint16_t NULL_ALG = 0x0010;
    constexpr uint16_t KEYED_HASH = 0x0008;
    constexpr uint16_t AES = 0x0006;
    constexpr uint16_t CFB = 0x0043;
}

namespace TPMObject {
    constexpr uint32_t FIXED_TPM = 0x00000002;
    constexpr uint32_t FIXED_PARENT = 0x00000010;
    constexpr uint32_t SENSITIVE_DATA_ORIGIN = 0x00000020;
    constexpr uint32_t USER_WITH_AUTH = 0x00000040;
    constexpr uint32_t NO_DA = 0x00000400;
    constexpr uint32_t RESTRICTED = 0x00010000;
    constexpr uint32_t DECRYPT = 0x00020000;
}

namespace TPMReturnCode {
    constexpr uint32_t SUCCESS = 0x000;
    constexpr uint32_t INITIALIZE = 0x100;
    constexpr uint32_t FAILURE = 0x101;
    constexpr uint32_t SIZE = 0x095;
    constexpr uint32_t POLICY_FAIL = 0x12F;
    constexpr uint32_t UNKNOWN_CMD = 0x143;
}
