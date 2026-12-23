#ifndef lock_H_
#define lock_H_

#include <stdint.h>

#if defined(__ARM_ARCH_PROFILE) && (__ARM_ARCH_PROFILE == 'M')

#include "arm/arm_lock.h"

#elif defined(__riscv)

#include "riscv/riscv_lock.h"

#else

/*default interface so it can be tested*/
static inline void ltr_lock(void) {}

static inline void ltr_unlock(void) {}
// #error "Unsupported architecture"

#endif

#endif // lock_H_
