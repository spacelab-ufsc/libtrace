#ifndef arm_lock_H_
#define arm_lock_H_

static unsigned int primask;

static inline void ltr_lock(void) {
  __asm volatile("mrs %0, primask\n"
                 "cpsid i\n"
                 : "=r"(primask)
                 :
                 : "memory");
}

static inline void ltr_unlock(void) {
  __asm volatile("msr primask, %0\n" : : "r"(primask) : "memory");
}

#endif // arm_lock_H_
