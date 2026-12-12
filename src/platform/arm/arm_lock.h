#ifndef arm_lock_H_
#define arm_lock_H_

unsigned int primask;

void LTr_lock(void) {
  __asm volatile("mrs %0, primask\n"
                 "cpsid i\n"
                 : "=r"(primask)
                 :
                 : "memory");
}

void LTr_unlock(void) {
  __asm volatile("mrs primask, %0\n" : : "r"(primask) : "memory");
}

#endif // arm_lock_H_
