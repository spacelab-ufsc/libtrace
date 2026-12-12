#ifndef riscv_lock_H_
#define riscv_lock_H_

unsigned int mstatus;

void LTr_lock(void) {
  __asm volatile("csrrci %0, mstatus, 8" : "=r"(mstatus) : : "memory");
}

void LTr_unlock(void) {
  __asm volatile("csrs mstatus, %0" : : "r"(mstatus & 8U) : "memory");
}

#endif // riscv_lock_H_
