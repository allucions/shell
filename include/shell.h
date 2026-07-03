// Shell default configs
#define MAX_INPUT_BUFFER 256
#define MAX_INPUT_ARGS 16

#ifdef DEBUG
    #define DEBUG_PRINT(fmt, ...) printf("[DEBUG] %s:%d: " fmt, __FILE__, __LINE__, ##__VA_ARGS__)
#else
    #define DEBUG_PRINT(fmt, ...) do {} while (0)
#endif
