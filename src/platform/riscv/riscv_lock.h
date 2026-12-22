#ifndef riscv_lock_H_
#define riscv_lock_H_

static unsigned long mstatus;

static inline void ltr_lock(void) {
  __asm volatile("csrrci %0, mstatus, 8" : "=r"(mstatus) : : "memory");
}

static inline void ltr_unlock(void) {
  __asm volatile("csrs mstatus, %0" : : "r"(mstatus & 8UL) : "memory");
}

#endif // riscv_lock_H_
