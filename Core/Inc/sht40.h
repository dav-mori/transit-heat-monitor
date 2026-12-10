#ifndef INC_SHT40_H_
#define INC_SHT40_H_

#include <stdint.h>
#include <stdbool.h>

#define SHT40_ADDRESS 0x44

bool sht40_init(void);
bool sht40_read(int32_t *temperature, uint32_t *humidity);

#endif /* INC_SHT40_H_ */
