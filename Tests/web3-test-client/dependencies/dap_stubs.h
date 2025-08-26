#ifndef DAP_STUBS_H
#define DAP_STUBS_H

// Stub definitions for Cellframe DAP SDK
// This allows compilation without full SDK installation

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// Basic types
typedef struct dap_enc_key dap_enc_key_t;
typedef struct dap_sign dap_sign_t;
typedef struct dap_pkey dap_pkey_t;
typedef struct dap_sign_hdr dap_sign_hdr_t;

// Stub structures
struct dap_enc_key {
    void* data;
    size_t size;
};

struct dap_sign {
    void* header;
    void* sign;
    size_t size;
};

struct dap_pkey {
    void* data;
    size_t size;
};

struct dap_sign_hdr {
    uint32_t type;
    uint32_t sign_size;
};

// Stub function declarations (implementations in dap_stubs.cpp)
dap_sign_t* dap_sign_create(dap_enc_key_t* key, const void* data, size_t data_size);
int dap_sign_verify(dap_sign_t* sign, const void* data, size_t data_size);
int dap_pkey_compare_with_sign(dap_pkey_t* pkey, dap_sign_t* sign);
dap_pkey_t* dap_pkey_get_from_str(const char* key_str);
size_t dap_sign_get_size(dap_sign_t* sign);
void dap_sign_delete(dap_sign_t* sign);
void dap_pkey_delete(dap_pkey_t* pkey);

// Memory management functions
void* dap_malloc(size_t size);
void dap_free(void* ptr);

// DAP specific memory macros (implemented as functions)
void* DAP_NEW_SIZE(size_t element_size, size_t count);
void DAP_DELETE(void* ptr);

// Additional signature functions
int dap_sign_verify_size(dap_sign_t* sign, size_t data_size);

// Log functions
void dap_log_info(const char* fmt, ...);
void dap_log_warning(const char* fmt, ...);
void dap_log_error(const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif // DAP_STUBS_H
