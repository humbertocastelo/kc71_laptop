#ifndef KC71_LAPTOP_FAN_H
#define KC71_LAPTOP_FAN_H

#include <linux/types.h>

/* ========================================================================== */

#define FAN_MAX_PWM        200
#define FAN_CTRL_MAX_LEVEL   7
#define FAN_CTRL_LEVEL(level) (128 + (level))

/* ========================================================================== */

int kc71_fan_get_rpm(uint8_t fan_index);
int kc71_fan_query_abnorm(void);
int kc71_fan_get_pwm(uint8_t fan_index);
int kc71_fan_set_pwm(uint8_t fan_index, uint8_t pwm);
int kc71_fan_get_temp(uint8_t fan_index);
int kc71_fan_get_mode(void);
int kc71_fan_set_mode(uint8_t mode);

#endif /* KC71_LAPTOP_FAN_H */
