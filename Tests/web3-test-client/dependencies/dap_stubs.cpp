#include "dap_stubs.h"
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <cstdarg>

extern "C" {

// Memory management
void* dap_malloc(size_t size) {
    return malloc(size);
}

void dap_free(void* ptr) {
    free(ptr);
}

// DAP memory management functions
void* DAP_NEW_SIZE(size_t element_size, size_t count) {
    return malloc(element_size * count);
}

void DAP_DELETE(void* ptr) {
    free(ptr);
}

// Signature operations (stub implementations)
dap_sign_t* dap_sign_create(dap_enc_key_t* key, const void* data, size_t data_size) {
    if (!key || !data || data_size == 0) {
        return nullptr;
    }
    
    // Create a dummy signature for testing
    dap_sign_t* sign = (dap_sign_t*)dap_malloc(sizeof(dap_sign_t));
    if (sign) {
        sign->size = 64; // Dummy signature size
        sign->header = dap_malloc(32);
        sign->sign = dap_malloc(32);
        
        if (sign->header && sign->sign) {
            // Fill with dummy data
            memset(sign->header, 0xAA, 32);
            memset(sign->sign, 0xBB, 32);
        } else {
            dap_sign_delete(sign);
            return nullptr;
        }
    }
    
    std::cout << "[DAP_STUB] Created dummy signature of size " << data_size << " bytes\n";
    return sign;
}

int dap_sign_verify(dap_sign_t* sign, const void* data, size_t data_size) {
    if (!sign || !data || data_size == 0) {
        std::cout << "[DAP_STUB] Sign verification failed: invalid parameters\n";
        return -1;
    }
    
    // Stub: always return success for testing
    std::cout << "[DAP_STUB] Sign verification: SUCCESS (stub)\n";
    return 0;
}

int dap_pkey_compare_with_sign(dap_pkey_t* pkey, dap_sign_t* sign) {
    if (!pkey || !sign) {
        std::cout << "[DAP_STUB] Key comparison failed: invalid parameters\n";
        return -1;
    }
    
    // Stub: always return match for testing
    std::cout << "[DAP_STUB] Key comparison: MATCH (stub)\n";
    return 0;
}

dap_pkey_t* dap_pkey_get_from_str(const char* key_str) {
    if (!key_str || strlen(key_str) == 0) {
        std::cout << "[DAP_STUB] Key parsing failed: invalid key string\n";
        return nullptr;
    }
    
    // Create dummy public key
    dap_pkey_t* pkey = (dap_pkey_t*)dap_malloc(sizeof(dap_pkey_t));
    if (pkey) {
        pkey->size = 32; // Dummy key size
        pkey->data = dap_malloc(32);
        
        if (pkey->data) {
            memset(pkey->data, 0xCC, 32);
            std::cout << "[DAP_STUB] Created dummy public key from string: " 
                      << std::string(key_str).substr(0, 32) << "...\n";
        } else {
            dap_pkey_delete(pkey);
            return nullptr;
        }
    }
    
    return pkey;
}

size_t dap_sign_get_size(dap_sign_t* sign) {
    if (!sign) {
        return 0;
    }
    return sign->size;
}

int dap_sign_verify_size(dap_sign_t* sign, size_t data_size) {
    if (!sign || data_size == 0) {
        std::cout << "[DAP_STUB] Sign size verification failed: invalid parameters\n";
        return 0;
    }
    
    // Stub: always return success for testing
    std::cout << "[DAP_STUB] Sign size verification: SUCCESS (stub)\n";
    return 1;
}

void dap_sign_delete(dap_sign_t* sign) {
    if (sign) {
        if (sign->header) {
            dap_free(sign->header);
        }
        if (sign->sign) {
            dap_free(sign->sign);
        }
        dap_free(sign);
        std::cout << "[DAP_STUB] Deleted signature\n";
    }
}

void dap_pkey_delete(dap_pkey_t* pkey) {
    if (pkey) {
        if (pkey->data) {
            dap_free(pkey->data);
        }
        dap_free(pkey);
        std::cout << "[DAP_STUB] Deleted public key\n";
    }
}

// Logging functions
void dap_log_info(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[DAP_INFO] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void dap_log_warning(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[DAP_WARNING] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

void dap_log_error(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("[DAP_ERROR] ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

} // extern "C"
